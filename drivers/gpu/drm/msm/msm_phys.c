// SPDX-License-Identifier: GPL-2.0-only
/* Devices whose MDP and GPU have no usable IOMMU (msm8974): contiguous buffers from one reserved block,
 * seen by the hardware at their physical address.
 */
#include <linux/highmem.h>
#include <asm/cacheflush.h>
#include <linux/dma-mapping.h>

#include "msm_drv.h"
#include "msm_gem.h"
#include "msm_mmu.h"

static char *vram = "16m";
MODULE_PARM_DESC(vram, "Configure VRAM size (for devices without IOMMU/GPUMMU)");
module_param(vram, charp, 0);

static void phys_detach(struct msm_mmu *mmu) {}
static void phys_set_stall(struct msm_mmu *mmu, bool enable) {}
static void phys_destroy(struct msm_mmu *mmu) { kfree(mmu); }
static int phys_unmap(struct msm_mmu *mmu, uint64_t iova, size_t len) { return 0; }

static int phys_map(struct msm_mmu *mmu, uint64_t iova, struct sg_table *sgt,
		    size_t off, size_t len, int prot)
{
	if (WARN_ON_ONCE(!sgt || sg_phys(sgt->sgl) + off != iova))
		return -EINVAL;
	return 0;
}

static const struct msm_mmu_funcs phys_funcs = {
	.detach = phys_detach,
	.map = phys_map,
	.unmap = phys_unmap,
	.destroy = phys_destroy,
	.set_stall = phys_set_stall,
};

struct drm_gpuvm *msm_phys_vm_create(struct drm_device *dev, const char *name)
{
	struct msm_mmu *mmu = kzalloc(sizeof(*mmu), GFP_KERNEL);
	struct drm_gpuvm *vm;

	if (!mmu)
		return ERR_PTR(-ENOMEM);
	msm_mmu_init(mmu, dev->dev, &phys_funcs, MSM_MMU_GPUMMU);
	vm = msm_gem_vm_create(dev, mmu, name, 0x1000, 0x100000000ULL - 0x1000, true);
	if (IS_ERR(vm))
		kfree(mmu);
	return vm;
}

int msm_init_vram(struct drm_device *dev)
{
	struct msm_drm_private *priv = dev->dev_private;
	unsigned long size;

	if (!priv->kms_init || priv->is_a2xx || device_iommu_mapped(dev->dev) ||
	    (dev->dev->parent && device_iommu_mapped(dev->dev->parent)))
		return 0;

	size = PAGE_ALIGN(memparse(vram, NULL));
	if (!size)
		return 0;
	/* the pointer is only a cookie without a kernel mapping */
	priv->vram.cookie = dma_alloc_attrs(dev->dev, size, &priv->vram.paddr, GFP_KERNEL,
					    DMA_ATTR_NO_KERNEL_MAPPING | DMA_ATTR_WRITE_COMBINE);
	if (!priv->vram.cookie) {
		DRM_DEV_ERROR(dev->dev, "failed to allocate VRAM\n");
		return -ENOMEM;
	}
	drm_mm_init(&priv->vram.mm, 0, size >> PAGE_SHIFT);
	spin_lock_init(&priv->vram.lock);
	priv->vram.size = size;
	DRM_DEV_INFO(dev->dev, "VRAM: %pad, %lu MB\n", &priv->vram.paddr, size >> 20);
	return 0;
}

void msm_deinit_vram(struct drm_device *dev)
{
	struct msm_drm_private *priv = dev->dev_private;

	if (!priv->vram.size)
		return;
	drm_mm_takedown(&priv->vram.mm);
	dma_free_attrs(dev->dev, priv->vram.size, priv->vram.cookie, priv->vram.paddr,
		       DMA_ATTR_NO_KERNEL_MAPPING | DMA_ATTR_WRITE_COMBINE);
	priv->vram.size = 0;
}

struct page **msm_vram_get_pages(struct drm_gem_object *obj)
{
	struct msm_gem_object *msm_obj = to_msm_bo(obj);
	struct msm_drm_private *priv = obj->dev->dev_private;
	size_t i, npages = obj->size >> PAGE_SHIFT;
	struct page **p = kvmalloc_array(npages, sizeof(*p), GFP_KERNEL);
	unsigned long pfn;
	int ret;

	if (!p)
		return ERR_PTR(-ENOMEM);
	spin_lock(&priv->vram.lock);
	ret = drm_mm_insert_node(&priv->vram.mm, &msm_obj->vram_node, npages);
	spin_unlock(&priv->vram.lock);
	if (ret) {
		kvfree(p);
		return ERR_PTR(ret);
	}
	pfn = PHYS_PFN(msm_vram_addr(obj));
	for (i = 0; i < npages; i++) {
		void *v;

		p[i] = pfn_to_page(pfn + i);
		v = kmap_local_page(p[i]);	/* old pictures and data must not show: clear, and out of the CPU cache */
		clear_page(v);
		__cpuc_flush_dcache_area(v, PAGE_SIZE);
		kunmap_local(v);
		if (!(i & 255))
			cond_resched();
	}
	return p;
}

void msm_vram_put_pages(struct drm_gem_object *obj, struct page **pages)
{
	struct msm_drm_private *priv = obj->dev->dev_private;

	spin_lock(&priv->vram.lock);
	drm_mm_remove_node(&to_msm_bo(obj)->vram_node);
	spin_unlock(&priv->vram.lock);
	kvfree(pages);
}

u64 msm_vram_addr(struct drm_gem_object *obj)
{
	struct msm_drm_private *priv = obj->dev->dev_private;

	return priv->vram.paddr + ((u64)to_msm_bo(obj)->vram_node.start << PAGE_SHIFT);
}

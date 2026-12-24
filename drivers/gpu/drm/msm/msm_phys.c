// SPDX-License-Identifier: GPL-2.0-only
/* Devices whose MDP and GPU have no usable IOMMU (msm8974): contiguous buffers from one reserved block,
 * seen by the hardware at their physical address.
 */
#include <linux/highmem.h>
#include <linux/of.h>
#include <asm/cacheflush.h>
#include <linux/dma-mapping.h>
#include <linux/dma-map-ops.h>

#include "msm_drv.h"
#include "msm_gem.h"
#include "msm_mmu.h"

static char *vram = "16m";
MODULE_PARM_DESC(vram, "Configure VRAM size (for devices without IOMMU/GPUMMU)");
module_param(vram, charp, 0);

/* With the display behind an IOMMU: MSM_BO_SCANOUT buffers still get contiguous pages (for the camera circuit). */
bool msm_n5_contig = true;
module_param_named(contig, msm_n5_contig, bool, 0644);

/* The block full: take contiguous pages from the CMA area instead of failing. */
static bool vram_more = true;
module_param(vram_more, bool, 0644);
/* pages in use and their highest count: in the block, outside it; requests outside that failed; slowest in ms */
static atomic_long_t vram_used, vram_peak, more_used, more_peak, more_failed, more_slowest, more_count, more_ms, more_slow;
static int vram_stat_get(char *buf, const struct kernel_param *kp)
{
	return sysfs_emit(buf, "block %ld MB, peak %ld; outside %ld MB, peak %ld, failed %ld, slowest %ld ms, %ld requests in %ld ms, %ld over 16 ms\n",
			  atomic_long_read(&vram_used) >> (20 - PAGE_SHIFT), atomic_long_read(&vram_peak) >> (20 - PAGE_SHIFT),
			  atomic_long_read(&more_used) >> (20 - PAGE_SHIFT), atomic_long_read(&more_peak) >> (20 - PAGE_SHIFT),
			  atomic_long_read(&more_failed), atomic_long_read(&more_slowest), atomic_long_read(&more_count),
			  atomic_long_read(&more_ms), atomic_long_read(&more_slow));
}
static const struct kernel_param_ops vram_stat_ops = { .get = vram_stat_get };
module_param_cb(vram_stat, &vram_stat_ops, NULL, 0444);
static void count(atomic_long_t *used, atomic_long_t *peak, long n)
{
	long u = atomic_long_add_return(n, used);

	if (u > atomic_long_read(peak))
		atomic_long_set(peak, u);
}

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

/* The MDP is a child of the device that owns the DRM device, and probes later: look at the device tree. */
static bool msm_kms_dt_has_iommu(struct device *dev)
{
	struct device_node *np;

	if (!dev->of_node)
		return false;
	if (of_property_present(dev->of_node, "iommus"))
		return true;
	for_each_available_child_of_node(dev->of_node, np)
		if (of_property_present(np, "iommus")) {
			of_node_put(np);
			return true;
		}
	return false;
}

int msm_init_vram(struct drm_device *dev)
{
	struct msm_drm_private *priv = dev->dev_private;
	unsigned long size;

	if (!priv->kms_init || priv->is_a2xx || device_iommu_mapped(dev->dev) ||
	    (dev->dev->parent && device_iommu_mapped(dev->dev->parent)))
		return 0;
	if (msm_kms_dt_has_iommu(dev->dev)) {
		DRM_DEV_INFO(dev->dev, "display behind an IOMMU: no VRAM block\n");
		return 0;
	}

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
	if (priv->vram.size) {
		spin_lock(&priv->vram.lock);
		ret = drm_mm_insert_node(&priv->vram.mm, &msm_obj->vram_node, npages);
		spin_unlock(&priv->vram.lock);
	} else {
		ret = -ENOSPC;	/* no block: the display has an IOMMU, only this buffer must be contiguous */
	}
	if (ret && (vram_more || !priv->vram.size)) {
		ktime_t t0 = ktime_get();
		long ms;

		msm_obj->vram_more = dma_alloc_from_contiguous(obj->dev->dev, npages, 0, true);
		ms = ktime_ms_delta(ktime_get(), t0);
		atomic_long_inc(&more_count);
		atomic_long_add(ms, &more_ms);
		if (ms > 16)
			atomic_long_inc(&more_slow);
		if (ms > atomic_long_read(&more_slowest))
			atomic_long_set(&more_slowest, ms);
		if (msm_obj->vram_more) {
			ret = 0;
			count(&more_used, &more_peak, npages);
		} else {
			atomic_long_inc(&more_failed);
		}
	} else if (!ret) {
		count(&vram_used, &vram_peak, npages);
	}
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

	struct msm_gem_object *msm_obj = to_msm_bo(obj);
	long npages = obj->size >> PAGE_SHIFT;

	if (msm_obj->vram_more) {
		dma_release_from_contiguous(obj->dev->dev, msm_obj->vram_more, npages);
		msm_obj->vram_more = NULL;
		atomic_long_sub(npages, &more_used);
	} else {
		spin_lock(&priv->vram.lock);
		drm_mm_remove_node(&msm_obj->vram_node);
		spin_unlock(&priv->vram.lock);
		atomic_long_sub(npages, &vram_used);
	}
	kvfree(pages);
}

u64 msm_vram_addr(struct drm_gem_object *obj)
{
	struct msm_drm_private *priv = obj->dev->dev_private;

	if (to_msm_bo(obj)->vram_more)
		return page_to_phys(to_msm_bo(obj)->vram_more);
	return priv->vram.paddr + ((u64)to_msm_bo(obj)->vram_node.start << PAGE_SHIFT);
}

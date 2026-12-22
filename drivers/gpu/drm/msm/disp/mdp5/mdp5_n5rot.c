// SPDX-License-Identifier: GPL-2.0-only
/*
 * The rotator of the Nexus 5 (MDP5 of msm8974 v2, MDSS 1.2): the DMA0 pipe fetches the picture in
 * block mode, writeback block 3 on CTL3 turns it and writes it to memory. One picture at a time,
 * the caller waits. Register meaning taken from the msm-3.4 mdss driver (GPL-2.0, hammerhead kernel):
 * mdss_mdp_intf_writeback.c, mdss_mdp_rotator.c, mdss_mdp_ctl.c, mdss_mdp_hwio.h; offsets here are
 * 0x100 lower because the mainline register space starts at mdp_phys.
 */
#include <linux/completion.h>
#include <linux/module.h>
#include <linux/pm_runtime.h>
#include <drm/drm_framebuffer.h>
#include <drm/drm_file.h>
#include <drm/msm_drm.h>

#include "msm_drv.h"
#include "mdp5_kms.h"

static bool n5rot = true;
module_param(n5rot, bool, 0444);
MODULE_PARM_DESC(n5rot, "keep DMA0, CTL3 and one SMP block for the rotator (msm8974 only)");

#define N5_CTL		3		/* CTL3, ROT0 mode */
#define N5_WB		0x11c00		/* writeback block of CTL3 */
#define WB_DST_FORMAT	0x000
#define WB_DST_OP_MODE	0x004
#define WB_DST_PACK	0x008
#define WB_DST0_ADDR	0x00c
#define WB_DST1_ADDR	0x010
#define WB_DST_YSTRIDE0	0x01c
#define WB_DST_YSTRIDE1	0x020
#define WB_WRITE_CONFIG	0x048
#define WB_OUT_SIZE	0x074
#define WB_ALPHA_X	0x078
#define WB_SW_STATUS	0x2b0
#define WB_OP_BLOCK128	BIT(4)
#define WB_OP_ROT90	BIT(5)
#define WB_OP_ROT_EN	BIT(6)
#define CTL_OP_ROT0	0x1

static int block = 128;
module_param(block, int, 0644);
MODULE_PARM_DESC(block, "block size of the rotator: 128 or 64");

bool mdp5_n5rot_cfg(const struct mdp5_cfg_hw *c)
{
	return n5rot && c && !strcmp(c->name, "msm8x74");
}

bool mdp5_n5rot_there(struct mdp5_kms *mdp5_kms)
{
	return mdp5_n5rot_cfg(mdp5_cfg_get_hw_config(mdp5_kms->cfg));
}

static DEFINE_MUTEX(n5_lock);
static DECLARE_COMPLETION(n5_done);

static void n5_irq(struct mdp_irq *irq, uint32_t status)
{
	complete(&n5_done);
}

/* a picture on its way (N5_ROT_ASYNC): the buffers stay pinned and the clocks on until it is finished */
static struct {
	struct mdp5_kms *k;
	struct drm_framebuffer *src, *dst;
	struct mdp_irq irq;
	bool busy;
} n5_now;

static int n5_finish(struct drm_device *dev)	/* n5_lock held */
{
	long left;

	if (!n5_now.busy)
		return 0;
	left = wait_for_completion_timeout(&n5_done, msecs_to_jiffies(100));
	mdp_irq_unregister(&n5_now.k->base, &n5_now.irq);
	pm_runtime_put_sync(&n5_now.k->pdev->dev);
	msm_framebuffer_cleanup(n5_now.dst, false);
	msm_framebuffer_cleanup(n5_now.src, false);
	drm_framebuffer_put(n5_now.dst);
	drm_framebuffer_put(n5_now.src);
	n5_now.busy = false;
	if (!left) {
		DRM_DEV_ERROR(dev->dev, "n5rot: no end of writeback\n");
		return -ETIMEDOUT;
	}
	return 0;
}

static u32 n5_format(const struct msm_format *f, bool dst)
{
	u32 v = MDP5_PIPE_SRC_FORMAT_A_BPC(f->bpc_a) | MDP5_PIPE_SRC_FORMAT_R_BPC(f->bpc_r_cr) |
		MDP5_PIPE_SRC_FORMAT_G_BPC(f->bpc_g_y) | MDP5_PIPE_SRC_FORMAT_B_BPC(f->bpc_b_cb) |
		MDP5_PIPE_SRC_FORMAT_CPP(f->bpp - 1) | MDP5_PIPE_SRC_FORMAT_UNPACK_COUNT(f->unpack_count - 1) |
		COND(f->flags & MSM_FORMAT_FLAG_UNPACK_TIGHT, MDP5_PIPE_SRC_FORMAT_UNPACK_TIGHT) |
		MDP5_PIPE_SRC_FORMAT_FETCH_TYPE(f->fetch_type) |
		MDP5_PIPE_SRC_FORMAT_CHROMA_SAMP(f->chroma_sample);

	if (!dst)
		return v | COND(f->alpha_enable, MDP5_PIPE_SRC_FORMAT_ALPHA_ENABLE);
	if (f->bpc_a || f->alpha_enable) {
		v |= BIT(8);			/* DSTC3_EN */
		if (!f->alpha_enable)
			v |= BIT(14);		/* DST_ALPHA_X */
	}
	return v;
}

static u32 n5_pattern(const struct msm_format *f)
{
	return f->element[3] << 24 | f->element[2] << 16 | f->element[1] << 8 | f->element[0];
}

int mdp5_n5rot_ioctl(struct drm_device *dev, void *data, struct drm_file *file)
{
	struct drm_msm_n5_rot *a = data;
	struct msm_drm_private *priv = dev->dev_private;
	struct mdp5_kms *k;
	struct drm_framebuffer *src, *dst;
	const struct msm_format *sf, *df;
	bool r90 = a->flags & N5_ROT_90, yuv;
	u32 ow, oh, op;
	int ret;

	if (!priv->kms || !priv->kms->funcs)
		return -ENODEV;
	k = to_mdp5_kms(to_mdp_kms(priv->kms));
	if (!mdp5_n5rot_there(k) || (a->flags & ~(7u | N5_ROT_ASYNC | N5_ROT_WAIT)))
		return -EINVAL;
	if (a->flags & N5_ROT_WAIT) {	/* only wait for the picture on its way */
		mutex_lock(&n5_lock);
		ret = n5_finish(dev);
		mutex_unlock(&n5_lock);
		return ret;
	}

	src = drm_framebuffer_lookup(dev, file, a->src_fb);
	dst = drm_framebuffer_lookup(dev, file, a->dst_fb);
	ret = -ENOENT;
	if (!src || !dst)
		goto put;
	sf = msm_framebuffer_format(src);
	df = msm_framebuffer_format(dst);
	ow = r90 ? a->sh : a->sw;
	oh = r90 ? a->sw : a->sh;
	ret = -EINVAL;
	if (!a->sw || !a->sh || a->sx + a->sw > src->width || a->sy + a->sh > src->height ||
	    ow > dst->width || oh > dst->height || a->sw > 2048 || a->sh > 2048)
		goto put;
	/* video: two planes in, the same two planes out (NV12/NV21, 4:2:0), even numbers only */
	yuv = sf->fetch_type == MDP_PLANE_PSEUDO_PLANAR;
	if (yuv) {
		if (sf != df || sf->chroma_sample != CHROMA_420 || sf->fetch_mode != MDP_FETCH_LINEAR ||
		    ((a->sx | a->sy | a->sw | a->sh) & 1))
			goto put;
	} else if (sf->fetch_type != MDP_PLANE_INTERLEAVED || df->fetch_type != MDP_PLANE_INTERLEAVED ||
		   sf->bpp != df->bpp) {
		goto put;
	}

	mutex_lock(&n5_lock);
	n5_finish(dev);
	ret = msm_framebuffer_prepare(src, false);
	if (ret)
		goto unlock;
	ret = msm_framebuffer_prepare(dst, false);
	if (ret)
		goto unprep_src;
	ret = pm_runtime_resume_and_get(&k->pdev->dev);
	if (ret)
		goto unprep;

	mdp5_smp_n5rot(k->smp);

	/* the pipe: the part of the source, at 0,0 */
	mdp5_write(k, REG_MDP5_PIPE_SRC_IMG_SIZE(SSPP_DMA0),
		   MDP5_PIPE_SRC_IMG_SIZE_WIDTH(src->width) | MDP5_PIPE_SRC_IMG_SIZE_HEIGHT(src->height));
	mdp5_write(k, REG_MDP5_PIPE_SRC_SIZE(SSPP_DMA0),
		   MDP5_PIPE_SRC_SIZE_WIDTH(a->sw) | MDP5_PIPE_SRC_SIZE_HEIGHT(a->sh));
	mdp5_write(k, REG_MDP5_PIPE_SRC_XY(SSPP_DMA0), MDP5_PIPE_SRC_XY_X(a->sx) | MDP5_PIPE_SRC_XY_Y(a->sy));
	mdp5_write(k, REG_MDP5_PIPE_OUT_SIZE(SSPP_DMA0),
		   MDP5_PIPE_OUT_SIZE_WIDTH(a->sw) | MDP5_PIPE_OUT_SIZE_HEIGHT(a->sh));
	mdp5_write(k, REG_MDP5_PIPE_OUT_XY(SSPP_DMA0), 0);
	mdp5_write(k, REG_MDP5_PIPE_SRC_FORMAT(SSPP_DMA0), n5_format(sf, false) | COND(r90, MDP5_PIPE_SRC_FORMAT_ROT90));
	mdp5_write(k, REG_MDP5_PIPE_SRC_UNPACK(SSPP_DMA0),
		   MDP5_PIPE_SRC_UNPACK_ELEM0(sf->element[0]) | MDP5_PIPE_SRC_UNPACK_ELEM1(sf->element[1]) |
		   MDP5_PIPE_SRC_UNPACK_ELEM2(sf->element[2]) | MDP5_PIPE_SRC_UNPACK_ELEM3(sf->element[3]));
	mdp5_write(k, REG_MDP5_PIPE_SRC_OP_MODE(SSPP_DMA0),
		   COND(a->flags & N5_ROT_FLIP_LR, MDP5_PIPE_SRC_OP_MODE_FLIP_LR) |
		   COND(a->flags & N5_ROT_FLIP_UD, MDP5_PIPE_SRC_OP_MODE_FLIP_UD));
	mdp5_write(k, REG_MDP5_PIPE_SRC_ADDR_SW_STATUS(SSPP_DMA0), 0);
	mdp5_write(k, REG_MDP5_PIPE_DECIMATION(SSPP_DMA0), 0);
	mdp5_write(k, REG_MDP5_PIPE_SRC_STRIDE_A(SSPP_DMA0), MDP5_PIPE_SRC_STRIDE_A_P0(src->pitches[0]) |
		   COND(yuv, MDP5_PIPE_SRC_STRIDE_A_P1(src->pitches[1])));
	mdp5_write(k, REG_MDP5_PIPE_SRC_STRIDE_B(SSPP_DMA0), 0);
	mdp5_write(k, REG_MDP5_PIPE_SRC0_ADDR(SSPP_DMA0), msm_framebuffer_iova(src, 0));
	mdp5_write(k, REG_MDP5_PIPE_SRC1_ADDR(SSPP_DMA0), yuv ? msm_framebuffer_iova(src, 1) : 0);

	/* the CTL: rotator mode, no layer mixer */
	mdp5_write(k, REG_MDP5_CTL_LAYER_REG(N5_CTL, 3), 0);
	mdp5_write(k, REG_MDP5_CTL_OP(N5_CTL), CTL_OP_ROT0);

	/* the writeback: turned, into the destination at 0,0 */
	op = WB_OP_ROT_EN | COND(block == 128, WB_OP_BLOCK128) | COND(r90, WB_OP_ROT90);
	mdp5_write(k, N5_WB + WB_ALPHA_X, 0xff);
	mdp5_write(k, N5_WB + WB_DST_FORMAT, n5_format(df, true));
	mdp5_write(k, N5_WB + WB_DST_OP_MODE, op);
	mdp5_write(k, N5_WB + WB_DST_PACK, n5_pattern(df));
	mdp5_write(k, N5_WB + WB_DST_YSTRIDE0, dst->pitches[0] | (yuv ? dst->pitches[1] << 16 : 0));
	mdp5_write(k, N5_WB + WB_DST_YSTRIDE1, 0);
	mdp5_write(k, N5_WB + WB_OUT_SIZE, oh << 16 | ow);
	mdp5_write(k, N5_WB + WB_WRITE_CONFIG, 0x58);
	mdp5_write(k, N5_WB + WB_DST0_ADDR, msm_framebuffer_iova(dst, 0));
	mdp5_write(k, N5_WB + WB_DST1_ADDR, yuv ? msm_framebuffer_iova(dst, 1) : 0);
	mdp5_write(k, N5_WB + WB_SW_STATUS, 0);

	reinit_completion(&n5_done);
	n5_now.k = k;
	n5_now.src = src;
	n5_now.dst = dst;
	n5_now.irq = (struct mdp_irq){ .irqmask = MDP5_IRQ_WB_0_DONE, .irq = n5_irq };
	n5_now.busy = true;
	mdp_irq_register(&k->base, &n5_now.irq);
	mdp5_write(k, REG_MDP5_CTL_FLUSH(N5_CTL), MDP5_CTL_FLUSH_DMA0 | MDP5_CTL_FLUSH_CTL | MDP5_CTL_FLUSH_WB);
	wmb();
	mdp5_write(k, REG_MDP5_CTL_START(N5_CTL), 1);
	ret = a->flags & N5_ROT_ASYNC ? 0 : n5_finish(dev);	/* n5_finish lets the buffers go */
	mutex_unlock(&n5_lock);
	return ret;
unprep:
	msm_framebuffer_cleanup(dst, false);
unprep_src:
	msm_framebuffer_cleanup(src, false);
unlock:
	mutex_unlock(&n5_lock);
put:
	if (src)
		drm_framebuffer_put(src);
	if (dst)
		drm_framebuffer_put(dst);
	return ret;
}

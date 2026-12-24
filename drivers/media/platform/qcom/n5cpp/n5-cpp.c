// SPDX-License-Identifier: GPL-2.0-only
/*
 * n5-cpp: Qualcomm camera post processor (CPP) of MSM8974.
 * A V4L2 mem2mem device: a picture (NV12/NV21) goes in, the denoised and sharpened picture of the same size comes out.
 * Powers the block, loads the firmware into its microcontroller and gives a
 * debugfs bench (n5cpp/): power, info, msg (words to the micro), rx (its
 * answers), in and out (two image buffers behind the IOMMU). Register offsets and the boot handshake
 * follow the vendor kernel's msm_cpp.c (GPL).
 */
#include <linux/clk.h>
#include <linux/debugfs.h>
#include <linux/delay.h>
#include <linux/dma-mapping.h>
#include <linux/firmware.h>
#include <linux/interconnect.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/pm_runtime.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/workqueue.h>
#include <media/v4l2-ctrls.h>
#include <media/v4l2-device.h>
#include <media/v4l2-ioctl.h>
#include <media/v4l2-mem2mem.h>
#include <media/videobuf2-dma-contig.h>

#include "n5-cpp-hdr.h"

#define MICRO_HW_VERSION	0x00
#define MICRO_IRQGEN_STAT	0x04
#define MICRO_IRQGEN_CLR	0x08
#define MICRO_IRQGEN_MASK	0x0c
#define MICRO_FIFO_TX_DATA	0x10
#define MICRO_FIFO_TX_STAT	0x14
#define MICRO_FIFO_RX_DATA	0x18
#define MICRO_FIFO_RX_STAT	0x1c
#define MICRO_BOOT_START	0x20
#define MICRO_CLKEN_CTL		0x30

#define CMD_GET_BOOTLOADER_VER	0x1
#define CMD_FW_LOAD		0x2
#define CMD_EXEC_JUMP		0x3
#define CMD_GET_FW_VER		0xb
#define MSG_ID_CMD		0x3e646d63
#define MSG_ID_OK		0x0a0a4b4f
#define MSG_ID_TRAILER		0xabcdefaa
#define MSG_ID_JUMP_ACK		0x1
#define MSG_ID_FW_VER		0xc
#define JUMP_ADDRESS		0x20
#define NO_DATA			0xdeadbeef

static char *fw_name = "cpp_firmware_v1_2_0.fw";
module_param(fw_name, charp, 0644);
static unsigned int buf_mb;
/*
 * The multimedia bus idles at 19.2 MHz and the CPP is three times slower then. The interconnect vote decides its
 * clock: 4000000 kbit/s gives 291.75 MHz, what the bus has while the camera runs.
 */
static unsigned int bus_kbps = 4000000;
module_param(bus_kbps, uint, 0644);
module_param(buf_mb, uint, 0644);

#define RXLOG 1024

#define CMD_PROCESS_FRAME	0x6
#define MSG_ID_FRAME_ACK	0x2
#define HDR_WORDS		130
#define STRIPE_WORDS		27
#define MAX_STRIPES		24
#define STRIPE_MAX_UNITS	428	/* widest stripe the stock library makes */
#define MIN_W	64
#define MIN_H	64
#define MAX_W	3280
#define MAX_H	2464

struct n5cpp;
struct n5cpp_ctx {
	struct v4l2_fh fh;
	struct n5cpp *c;
	u32 width, height, fourcc, in_stride, out_stride;	/* width, height: the part that is processed */
	u32 in_w, in_h, left, top;	/* the picture that comes in, and where the processed part starts in it */
	u32 out_rows;			/* lines of the outgoing buffer before its CbCr plane (>= height) */
	u32 colorspace, xfer_func, ycbcr_enc, quantization;
	struct v4l2_ctrl_handler ctrls;
	u32 denoise, sharpen;	/* percent of the recorded stock setting */
};

#define N5CPP_CID_DENOISE	(V4L2_CID_USER_BASE + 0x10f0)
#define N5CPP_CID_SHARPEN	(V4L2_CID_USER_BASE + 0x10f1)

struct n5cpp {
	struct device *dev;
	void __iomem *base, *vbif, *hw;
	struct clk_bulk_data *clks;
	struct icc_path *icc;
	int nclks, irq;
	bool on;
	u32 fw_version;
	struct mutex lock;
	spinlock_t rxlock;
	u32 rx[RXLOG];
	unsigned int rxn, irqs;
	u64 t_msg, t_ack;
	void *in, *out;
	dma_addr_t in_iova, out_iova;
	size_t size;
	struct dentry *dbg;
	/* the video device */
	struct v4l2_device v4l2;
	struct video_device vdev;
	struct v4l2_m2m_dev *m2m;
	struct mutex vlock;
	struct n5cpp_ctx *cur;		/* job the micro works on; under rxlock */
	struct delayed_work timeout;
	unsigned int users, frames, timeouts;
	u32 win[6], seq;
	u32 hdr[HDR_WORDS];
	u32 msg[1 + HDR_WORDS + MAX_STRIPES * STRIPE_WORDS + 1];
};

static u32 cpp_read(struct n5cpp *c)
{
	int retry;

	for (retry = 0; retry < 10; retry++)
		if (readl(c->base + MICRO_FIFO_TX_STAT) & 0x2)
			return readl(c->base + MICRO_FIFO_TX_DATA);
	return NO_DATA;
}

static void cpp_write(struct n5cpp *c, u32 v)
{
	writel_relaxed(v, c->base + MICRO_FIFO_RX_DATA);
}

/* reads until the wanted word comes; logs every other word that came first */
static int cpp_poll(struct n5cpp *c, u32 want, const char *what)
{
	int retry;
	u32 v;

	for (retry = 0; retry < 40; retry++) {
		usleep_range(1000, 2000);
		v = cpp_read(c);
		if (v == want)
			return 0;
		if (v != NO_DATA)
			dev_info(c->dev, "%s: got %08x, want %08x\n", what, v, want);
	}
	dev_err(c->dev, "%s: %08x did not come (irq stat %08x, tx stat %08x, rx stat %08x)\n", what, want,
		readl(c->base + MICRO_IRQGEN_STAT), readl(c->base + MICRO_FIFO_TX_STAT),
		readl(c->base + MICRO_FIFO_RX_STAT));
	return -ETIMEDOUT;
}

static int cpp_boot(struct n5cpp *c)
{
	const struct firmware *fw = NULL;
	const u32 *p;
	int ret, i;
	u32 v;

	dev_info(c->dev, "hw version %08x caps %08x, micro hw version %08x\n",
		 readl(c->hw), readl(c->hw + 4), readl(c->base + MICRO_HW_VERSION));
	writel(0x1, c->vbif + 0x4);

	writel(0x1, c->base + MICRO_CLKEN_CTL);
	writel(0x1, c->base + MICRO_BOOT_START);
	ret = cpp_poll(c, MSG_ID_CMD, "boot rom prompt");
	if (ret)
		return ret;

	cpp_write(c, CMD_GET_BOOTLOADER_VER);
	usleep_range(1000, 2000);
	dev_info(c->dev, "boot rom version %08x\n", cpp_read(c));

	ret = request_firmware(&fw, fw_name, c->dev);
	if (ret) {
		dev_err(c->dev, "no firmware %s: %d\n", fw_name, ret);
		return ret;
	}
	writel(0x1, c->base + MICRO_BOOT_START);
	ret = cpp_poll(c, MSG_ID_CMD, "prompt before load");
	writel(0xffffffff, c->base + MICRO_IRQGEN_CLR);
	cpp_write(c, CMD_FW_LOAD);
	cpp_write(c, fw->size);
	cpp_write(c, 0);
	p = (const u32 *)fw->data;
	for (i = 0; i < fw->size / 4; i++)
		cpp_write(c, p[i]);
	dev_info(c->dev, "firmware %s: %zu bytes sent\n", fw_name, fw->size);
	release_firmware(fw);
	ret = cpp_poll(c, MSG_ID_OK, "load ok");
	if (!ret)
		ret = cpp_poll(c, MSG_ID_CMD, "prompt after load");
	if (ret)
		return ret;

	cpp_write(c, CMD_EXEC_JUMP);
	cpp_write(c, JUMP_ADDRESS);
	ret = cpp_poll(c, MSG_ID_CMD, "jump: header");
	if (!ret)
		ret = cpp_poll(c, 0x1, "jump: length");
	if (!ret)
		ret = cpp_poll(c, MSG_ID_JUMP_ACK, "jump: ack");
	if (!ret)
		ret = cpp_poll(c, MSG_ID_TRAILER, "jump: trailer");
	if (ret)
		return ret;

	cpp_write(c, CMD_GET_FW_VER);
	cpp_write(c, MSG_ID_CMD);
	cpp_write(c, 0x1);
	cpp_write(c, CMD_GET_FW_VER);
	cpp_write(c, MSG_ID_TRAILER);
	ret = cpp_poll(c, MSG_ID_CMD, "version: header");
	if (!ret)
		ret = cpp_poll(c, 0x2, "version: length");
	if (!ret)
		ret = cpp_poll(c, MSG_ID_FW_VER, "version: id");
	if (ret)
		return ret;
	usleep_range(1000, 2000);
	v = cpp_read(c);
	c->fw_version = v;
	dev_info(c->dev, "FIRMWARE RUNS, version %08x\n", v);
	return cpp_poll(c, MSG_ID_TRAILER, "version: trailer");
}

static void n5cpp_job_done(struct n5cpp *c, struct n5cpp_ctx *ctx, enum vb2_buffer_state state);

static irqreturn_t n5cpp_irq(int irq, void *data)
{
	struct n5cpp *c = data;
	u32 st = readl(c->base + MICRO_IRQGEN_STAT), n, i;
	unsigned long flags;
	struct n5cpp_ctx *done = NULL;

	spin_lock_irqsave(&c->rxlock, flags);
	c->irqs++;
	if (st & 0x8) {
		c->t_ack = ktime_get_ns();
		n = readl(c->base + MICRO_FIFO_TX_STAT) >> 2;
		for (i = 0; i < n && i < 64; i++) {
			u32 v = readl(c->base + MICRO_FIFO_TX_DATA);

			if (c->rxn < RXLOG)
				c->rx[c->rxn++] = v;
			memmove(c->win, c->win + 1, sizeof(c->win) - 4);
			c->win[5] = v;
			if (v == MSG_ID_TRAILER && c->win[0] == MSG_ID_CMD && c->win[1] == 3 &&
			    c->win[2] == MSG_ID_FRAME_ACK && c->cur) {
				done = c->cur;
				c->cur = NULL;
			}
		}
	}
	if ((st & 0x7c0) && c->rxn + 2 <= RXLOG) {
		c->rx[c->rxn++] = 0xfa7a1000;	/* marker: fatal, next word is the status */
		c->rx[c->rxn++] = st;
	}
	spin_unlock_irqrestore(&c->rxlock, flags);
	writel(st, c->base + MICRO_IRQGEN_CLR);
	if (done) {
		cancel_delayed_work(&c->timeout);
		n5cpp_job_done(c, done, VB2_BUF_STATE_DONE);
	}
	return IRQ_HANDLED;
}

static int n5cpp_power(struct n5cpp *c, bool on)
{
	int ret = 0;

	if (on == c->on)
		return 0;
	if (on) {
		ret = pm_runtime_resume_and_get(c->dev);
		if (ret)
			return ret;
		icc_set_bw(c->icc, 0, bus_kbps);
		ret = clk_bulk_prepare_enable(c->nclks, c->clks);
		if (ret) {
			pm_runtime_put_sync(c->dev);
			return ret;
		}
		disable_irq(c->irq);
		ret = cpp_boot(c);
		writel(0x7c8, c->base + MICRO_IRQGEN_MASK);
		writel(0xffff, c->base + MICRO_IRQGEN_CLR);
		c->rxn = 0;
		enable_irq(c->irq);
		dev_info(c->dev, "power on: %d\n", ret);
		c->on = true;
		return ret;
	}
	writel(0x0, c->base + MICRO_IRQGEN_MASK);
	writel(0x0, c->base + MICRO_CLKEN_CTL);
	clk_bulk_disable_unprepare(c->nclks, c->clks);
	icc_set_bw(c->icc, 0, 0);
	pm_runtime_put_sync(c->dev);
	c->on = false;
	return 0;
}

static ssize_t power_write(struct file *f, const char __user *u, size_t n, loff_t *o)
{
	struct n5cpp *c = f->private_data;
	bool on;
	int ret = kstrtobool_from_user(u, n, &on);

	if (ret)
		return ret;
	mutex_lock(&c->lock);
	ret = n5cpp_power(c, on);
	mutex_unlock(&c->lock);
	return ret ? ret : n;
}

/* binary: little endian words, all of them go to the micro as they are */
static ssize_t msg_write(struct file *f, const char __user *u, size_t n, loff_t *o)
{
	struct n5cpp *c = f->private_data;
	u32 *w;
	size_t i;

	if (!n || n % 4 || n > 4 * 4096)
		return -EINVAL;
	w = memdup_user(u, n);
	if (IS_ERR(w))
		return PTR_ERR(w);
	mutex_lock(&c->lock);
	if (c->on) {
		c->t_msg = ktime_get_ns();
		for (i = 0; i < n / 4; i++)
			cpp_write(c, w[i]);
	}
	mutex_unlock(&c->lock);
	kfree(w);
	return c->on ? n : -ENODEV;
}

static int rx_show(struct seq_file *s, void *d)
{
	struct n5cpp *c = s->private;
	unsigned long flags;
	unsigned int i, n;
	u32 *copy = kmalloc(sizeof(c->rx), GFP_KERNEL);

	if (!copy)
		return -ENOMEM;
	spin_lock_irqsave(&c->rxlock, flags);
	n = c->rxn;
	memcpy(copy, c->rx, n * 4);
	c->rxn = 0;
	spin_unlock_irqrestore(&c->rxlock, flags);
	for (i = 0; i < n; i++)
		seq_printf(s, "%08x\n", copy[i]);
	kfree(copy);
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(rx);

static int info_show(struct seq_file *s, void *d)
{
	struct n5cpp *c = s->private;

	seq_printf(s, "users %u frames %u timeouts %u\n", c->users, c->frames, c->timeouts);
	seq_printf(s, "on %d fw %08x irqs %u last_us %u size %zu in %pad out %pad\n", c->on, c->fw_version, c->irqs,
		   (u32)(c->t_ack - c->t_msg) / 1000,
		   c->size, &c->in_iova, &c->out_iova);
	if (c->on)
		seq_printf(s, "irq stat %08x mask %08x tx stat %08x rx stat %08x\n",
			   readl(c->base + MICRO_IRQGEN_STAT), readl(c->base + MICRO_IRQGEN_MASK),
			   readl(c->base + MICRO_FIFO_TX_STAT), readl(c->base + MICRO_FIFO_RX_STAT));
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(info);

static ssize_t buf_read(struct file *f, char __user *u, size_t n, loff_t *o)
{
	struct n5cpp *c = f->f_inode->i_private;
	void *p = strcmp(f->f_path.dentry->d_name.name, "in") ? c->out : c->in;

	return simple_read_from_buffer(u, n, o, p, c->size);
}

static ssize_t buf_write(struct file *f, const char __user *u, size_t n, loff_t *o)
{
	struct n5cpp *c = f->f_inode->i_private;
	void *p = strcmp(f->f_path.dentry->d_name.name, "in") ? c->out : c->in;

	return simple_write_to_buffer(p, c->size, o, u, n);
}

/*
 * The frame message. A plane is cut into vertical stripes of at most STRIPE_MAX_UNITS output units (Y: pixels,
 * CbCr: pairs). A stripe also reads "ovl" units of its neighbours so that the filters have context; the first crop
 * (after denoise) keeps "margin" of that, the second crop (after sharpening) leaves exactly the stripe.
 * The word layout was read out of messages recorded from the stock camera; for 1280x960 this gives the same words.
 */
static unsigned int n5cpp_plane(u32 *m, unsigned int units, unsigned int bpu, unsigned int hp, u32 in, u32 in_stride,
				u32 out, u32 out_stride, unsigned int ovl, unsigned int margin)
{
	unsigned int ns = DIV_ROUND_UP(units, STRIPE_MAX_UNITS), i, xs = 0;

	for (i = 0; i < ns; i++, m += STRIPE_WORDS) {
		unsigned int ow = DIV_ROUND_UP(units - xs, ns - i);
		unsigned int l = i ? ovl : 0, r = i < ns - 1 ? ovl : 0;
		unsigned int ml = l ? margin : 0, mr = r ? margin : 0;
		unsigned int c0 = l - ml, iw = ml + ow + mr;

		memset(m, 0, STRIPE_WORDS * sizeof(*m));
		m[0] = 2 * ow - 1;
		m[1] = 0x10000 | (ow - 1);
		m[2] = 1;
		m[3] = 1;
		m[4] = (2 * ow + 1) << 16;
		m[5] = in + (xs - l) * bpu;
		m[6] = m[8] = (hp - 1) << 16 | (l + ow + r - 1);
		m[7] = in_stride;
		m[11] = m[12] = m[13] = m[14] = out + xs * bpu;
		m[15] = hp << 16 | (ow * bpu);
		m[16] = out_stride;
		m[17] = hp / 2 - 1;
		m[18] = ow * bpu;
		m[19] = 2;
		m[21] = (c0 + iw - 1) << 16 | c0;
		m[22] = (hp - 1) << 16;
		m[23] = (hp - 1) << 16 | (iw - 1);
		m[25] = (ml + ow - 1) << 16 | ml;
		m[26] = (hp - 1) << 16;
		xs += ow;
	}
	return ns;
}

static unsigned int n5cpp_build_msg(struct n5cpp *c, struct n5cpp_ctx *ctx, u32 in, u32 out)
{
	u32 *w = c->msg, *m = w + 1, in_c;
	unsigned int ny, nc, n;

	w[0] = CMD_PROCESS_FRAME;
	memcpy(m, c->hdr, sizeof(c->hdr));
	/*
	 * Words 43..66: per plane four levels of (inverse threshold) and four of (threshold << 8 | weight). A larger
	 * threshold removes stronger noise; all zero switches the denoiser off.
	 */
	if (ctx->denoise != 100) {
		for (n = 43; n < 67; n++) {
			u32 v = m[n];

			if (!ctx->denoise)
				v = 0;
			else if ((n - 43) % 8 < 4)
				v = max(1U, v * 100 / ctx->denoise);
			else
				v = min(0xffffffU, (v >> 8) * ctx->denoise / 100) << 8 | (v & 0xff);
			m[n] = v;
		}
	}
	/* words 73..104: sharpening kernels, a signed 16 bit and a signed 12 bit coefficient each; zero = no sharpening */
	if (ctx->sharpen != 100) {
		for (n = 73; n < 105; n++) {
			int hi = (s16)(m[n] >> 16), lo = sign_extend32(m[n], 11);

			hi = hi * (int)ctx->sharpen / 100;
			lo = lo * (int)ctx->sharpen / 100;
			m[n] = (u32)(hi & 0xffff) << 16 | (lo & 0xfff);
		}
	}
	in_c = in + ctx->in_stride * (ctx->in_h + ctx->top / 2) + ctx->left;
	in += ctx->in_stride * ctx->top + ctx->left;
	ny = n5cpp_plane(m + HDR_WORDS, ctx->width, 1, ctx->height, in, ctx->in_stride, out, ctx->out_stride, 26, 4);
	nc = n5cpp_plane(m + HDR_WORDS + ny * STRIPE_WORDS, ctx->width / 2, 2, ctx->height / 2,
			 in_c, ctx->in_stride, out + ctx->out_stride * ctx->out_rows, ctx->out_stride, 22, 0);
	n = HDR_WORDS + (ny + nc) * STRIPE_WORDS;
	m[n++] = MSG_ID_TRAILER;
	m[0] = MSG_ID_CMD;
	m[1] = n - 3;
	m[2] = CMD_PROCESS_FRAME;
	m[3] = ++c->seq;
	m[4] = 0;
	m[12] = ny | nc << 10;
	return n + 1;
}

static u32 n5cpp_size(struct n5cpp_ctx *ctx, bool in)
{
	return in ? ctx->in_stride * ctx->in_h * 3 / 2 : ctx->out_stride * (ctx->out_rows + ctx->height / 2);
}

static inline struct n5cpp_ctx *n5cpp_file2ctx(struct file *file)
{
	return container_of(file_to_v4l2_fh(file), struct n5cpp_ctx, fh);
}

static void n5cpp_job_done(struct n5cpp *c, struct n5cpp_ctx *ctx, enum vb2_buffer_state state)
{
	struct vb2_v4l2_buffer *src = v4l2_m2m_src_buf_remove(ctx->fh.m2m_ctx);
	struct vb2_v4l2_buffer *dst = v4l2_m2m_dst_buf_remove(ctx->fh.m2m_ctx);

	if (src && dst) {
		v4l2_m2m_buf_copy_metadata(src, dst);
		vb2_set_plane_payload(&dst->vb2_buf, 0, n5cpp_size(ctx, false));
	}
	if (src)
		v4l2_m2m_buf_done(src, state);
	if (dst)
		v4l2_m2m_buf_done(dst, state);
	c->frames++;
	v4l2_m2m_job_finish(c->m2m, ctx->fh.m2m_ctx);
}

/* the micro did not answer: restart it, then give the buffers back as failed */
static void n5cpp_timeout(struct work_struct *work)
{
	struct n5cpp *c = container_of(to_delayed_work(work), struct n5cpp, timeout);
	struct n5cpp_ctx *ctx;
	unsigned long flags;

	spin_lock_irqsave(&c->rxlock, flags);
	ctx = c->cur;
	c->cur = NULL;
	spin_unlock_irqrestore(&c->rxlock, flags);
	if (!ctx)
		return;
	c->timeouts++;
	dev_err(c->dev, "no answer to frame %u, restarting the micro\n", c->seq);
	mutex_lock(&c->lock);
	n5cpp_power(c, false);
	n5cpp_power(c, true);
	mutex_unlock(&c->lock);
	n5cpp_job_done(c, ctx, VB2_BUF_STATE_ERROR);
}

static void n5cpp_device_run(void *priv)
{
	struct n5cpp_ctx *ctx = priv;
	struct n5cpp *c = ctx->c;
	struct vb2_v4l2_buffer *src = v4l2_m2m_next_src_buf(ctx->fh.m2m_ctx);
	struct vb2_v4l2_buffer *dst = v4l2_m2m_next_dst_buf(ctx->fh.m2m_ctx);
	unsigned int n, i;
	unsigned long flags;

	n = n5cpp_build_msg(c, ctx, vb2_dma_contig_plane_dma_addr(&src->vb2_buf, 0),
			    vb2_dma_contig_plane_dma_addr(&dst->vb2_buf, 0));
	spin_lock_irqsave(&c->rxlock, flags);
	c->cur = ctx;
	spin_unlock_irqrestore(&c->rxlock, flags);
	schedule_delayed_work(&c->timeout, msecs_to_jiffies(1000));
	c->t_msg = ktime_get_ns();
	for (i = 0; i < n; i++)
		cpp_write(c, c->msg[i]);
}

static const struct v4l2_m2m_ops n5cpp_m2m_ops = {
	.device_run = n5cpp_device_run,
};

static void n5cpp_fill_fmt(struct n5cpp_ctx *ctx, struct v4l2_format *f)
{
	struct v4l2_pix_format *p = &f->fmt.pix;
	bool out = V4L2_TYPE_IS_OUTPUT(f->type);

	p->width = out ? ctx->in_w : ctx->width;
	p->height = out ? ctx->in_h : ctx->out_rows;
	p->pixelformat = ctx->fourcc;
	p->field = V4L2_FIELD_NONE;
	p->bytesperline = out ? ctx->in_stride : ctx->out_stride;
	p->sizeimage = n5cpp_size(ctx, out);
	p->colorspace = ctx->colorspace;
	p->xfer_func = ctx->xfer_func;
	p->ycbcr_enc = ctx->ycbcr_enc;
	p->quantization = ctx->quantization;
}

static u32 n5cpp_stride(u32 want, u32 width)
{
	return (want >= width && want <= 4096 && !(want & 1)) ? want : width;
}

static int n5cpp_g_fmt(struct file *file, void *priv, struct v4l2_format *f)
{
	n5cpp_fill_fmt(n5cpp_file2ctx(file), f);
	return 0;
}

/* the picture that goes in decides size and layout; the picture that comes out may only choose its line length */
static int n5cpp_try_fmt_out(struct file *file, void *priv, struct v4l2_format *f)
{
	struct v4l2_pix_format *p = &f->fmt.pix;

	if (p->pixelformat != V4L2_PIX_FMT_NV12 && p->pixelformat != V4L2_PIX_FMT_NV21)
		p->pixelformat = V4L2_PIX_FMT_NV12;
	p->width = clamp_t(u32, round_down(p->width, 2), MIN_W, MAX_W);
	p->height = clamp_t(u32, round_down(p->height, 4), MIN_H, MAX_H);
	p->field = V4L2_FIELD_NONE;
	p->bytesperline = n5cpp_stride(p->bytesperline, p->width);
	p->sizeimage = p->bytesperline * p->height * 3 / 2;
	if (p->colorspace == V4L2_COLORSPACE_DEFAULT)
		p->colorspace = V4L2_COLORSPACE_JPEG;
	return 0;
}

static int n5cpp_s_fmt_out(struct file *file, void *priv, struct v4l2_format *f)
{
	struct n5cpp_ctx *ctx = n5cpp_file2ctx(file);
	struct v4l2_pix_format *p = &f->fmt.pix;

	if (vb2_is_busy(v4l2_m2m_get_vq(ctx->fh.m2m_ctx, V4L2_BUF_TYPE_VIDEO_OUTPUT)) ||
	    vb2_is_busy(v4l2_m2m_get_vq(ctx->fh.m2m_ctx, V4L2_BUF_TYPE_VIDEO_CAPTURE)))
		return -EBUSY;
	n5cpp_try_fmt_out(file, priv, f);
	if (ctx->width != p->width)
		ctx->out_stride = p->width;
	ctx->width = ctx->in_w = p->width;
	ctx->height = ctx->in_h = ctx->out_rows = p->height;
	ctx->left = ctx->top = 0;
	ctx->fourcc = p->pixelformat;
	ctx->in_stride = p->bytesperline;
	ctx->colorspace = p->colorspace;
	ctx->xfer_func = p->xfer_func;
	ctx->ycbcr_enc = p->ycbcr_enc;
	ctx->quantization = p->quantization;
	return 0;
}

static int n5cpp_try_fmt_cap(struct file *file, void *priv, struct v4l2_format *f)
{
	struct n5cpp_ctx *ctx = n5cpp_file2ctx(file);
	u32 stride = n5cpp_stride(f->fmt.pix.bytesperline, ctx->width), rows = f->fmt.pix.height;

	/* a buffer may have spare lines between the two planes (a height rounded up to 16 or 32) */
	if (rows < ctx->height || rows > ctx->height + 64)
		rows = ctx->height;
	n5cpp_fill_fmt(ctx, f);
	f->fmt.pix.bytesperline = stride;
	f->fmt.pix.height = rows;
	f->fmt.pix.sizeimage = stride * (rows + ctx->height / 2);
	return 0;
}

static int n5cpp_s_fmt_cap(struct file *file, void *priv, struct v4l2_format *f)
{
	struct n5cpp_ctx *ctx = n5cpp_file2ctx(file);

	if (vb2_is_busy(v4l2_m2m_get_vq(ctx->fh.m2m_ctx, V4L2_BUF_TYPE_VIDEO_CAPTURE)))
		return -EBUSY;
	n5cpp_try_fmt_cap(file, priv, f);
	ctx->out_stride = f->fmt.pix.bytesperline;
	ctx->out_rows = f->fmt.pix.height;
	return 0;
}

/* crop on the incoming picture: the part that is processed; the outgoing picture has its size */
static int n5cpp_g_selection(struct file *file, void *priv, struct v4l2_selection *s)
{
	struct n5cpp_ctx *ctx = n5cpp_file2ctx(file);

	if (s->type != V4L2_BUF_TYPE_VIDEO_OUTPUT)
		return -EINVAL;
	switch (s->target) {
	case V4L2_SEL_TGT_CROP:
		s->r = (struct v4l2_rect){ ctx->left, ctx->top, ctx->width, ctx->height };
		return 0;
	case V4L2_SEL_TGT_CROP_DEFAULT:
	case V4L2_SEL_TGT_CROP_BOUNDS:
		s->r = (struct v4l2_rect){ 0, 0, ctx->in_w, ctx->in_h };
		return 0;
	}
	return -EINVAL;
}

static int n5cpp_s_selection(struct file *file, void *priv, struct v4l2_selection *s)
{
	struct n5cpp_ctx *ctx = n5cpp_file2ctx(file);
	u32 w, h, l, t;

	if (s->type != V4L2_BUF_TYPE_VIDEO_OUTPUT || s->target != V4L2_SEL_TGT_CROP)
		return -EINVAL;
	if (vb2_is_busy(v4l2_m2m_get_vq(ctx->fh.m2m_ctx, V4L2_BUF_TYPE_VIDEO_CAPTURE)))
		return -EBUSY;
	w = clamp_t(u32, round_down(s->r.width, 2), MIN_W, ctx->in_w);
	h = clamp_t(u32, round_down(s->r.height, 4), MIN_H, ctx->in_h);
	l = min_t(u32, round_down(max(s->r.left, 0), 2), ctx->in_w - w);
	t = min_t(u32, round_down(max(s->r.top, 0), 2), ctx->in_h - h);
	if (w != ctx->width)
		ctx->out_stride = w;
	ctx->left = l;
	ctx->top = t;
	ctx->width = w;
	ctx->height = ctx->out_rows = h;
	s->r = (struct v4l2_rect){ l, t, w, h };
	return 0;
}

static int n5cpp_enum_fmt(struct file *file, void *priv, struct v4l2_fmtdesc *f)
{
	if (f->index > 1)
		return -EINVAL;
	f->pixelformat = f->index ? V4L2_PIX_FMT_NV21 : V4L2_PIX_FMT_NV12;
	return 0;
}

static int n5cpp_enum_framesizes(struct file *file, void *priv, struct v4l2_frmsizeenum *s)
{
	if (s->index || (s->pixel_format != V4L2_PIX_FMT_NV12 && s->pixel_format != V4L2_PIX_FMT_NV21))
		return -EINVAL;
	s->type = V4L2_FRMSIZE_TYPE_STEPWISE;
	s->stepwise.min_width = MIN_W;
	s->stepwise.max_width = MAX_W;
	s->stepwise.step_width = 2;
	s->stepwise.min_height = MIN_H;
	s->stepwise.max_height = MAX_H;
	s->stepwise.step_height = 4;
	return 0;
}

static int n5cpp_querycap(struct file *file, void *priv, struct v4l2_capability *cap)
{
	strscpy(cap->driver, "n5-cpp", sizeof(cap->driver));
	strscpy(cap->card, "MSM8974 camera post processor", sizeof(cap->card));
	return 0;
}

static int n5cpp_s_ctrl(struct v4l2_ctrl *ctrl)
{
	struct n5cpp_ctx *ctx = container_of(ctrl->handler, struct n5cpp_ctx, ctrls);

	if (ctrl->id == N5CPP_CID_DENOISE)
		ctx->denoise = ctrl->val;
	else if (ctrl->id == N5CPP_CID_SHARPEN)
		ctx->sharpen = ctrl->val;
	return 0;
}

static const struct v4l2_ctrl_ops n5cpp_ctrl_ops = { .s_ctrl = n5cpp_s_ctrl };
static const struct v4l2_ctrl_config n5cpp_ctrl_denoise = {
	.ops = &n5cpp_ctrl_ops, .id = N5CPP_CID_DENOISE, .name = "Denoise strength", .type = V4L2_CTRL_TYPE_INTEGER,
	.min = 0, .max = 1600, .step = 1, .def = 100,
};
static const struct v4l2_ctrl_config n5cpp_ctrl_sharpen = {
	.ops = &n5cpp_ctrl_ops, .id = N5CPP_CID_SHARPEN, .name = "Sharpening strength", .type = V4L2_CTRL_TYPE_INTEGER,
	.min = 0, .max = 100, .step = 1, .def = 100,	/* more than the stock setting overflows */
};

static const struct v4l2_ioctl_ops n5cpp_ioctl_ops = {
	.vidioc_querycap = n5cpp_querycap,
	.vidioc_enum_fmt_vid_cap = n5cpp_enum_fmt,
	.vidioc_enum_fmt_vid_out = n5cpp_enum_fmt,
	.vidioc_enum_framesizes = n5cpp_enum_framesizes,
	.vidioc_g_fmt_vid_cap = n5cpp_g_fmt,
	.vidioc_g_fmt_vid_out = n5cpp_g_fmt,
	.vidioc_try_fmt_vid_cap = n5cpp_try_fmt_cap,
	.vidioc_try_fmt_vid_out = n5cpp_try_fmt_out,
	.vidioc_s_fmt_vid_cap = n5cpp_s_fmt_cap,
	.vidioc_s_fmt_vid_out = n5cpp_s_fmt_out,
	.vidioc_g_selection = n5cpp_g_selection,
	.vidioc_s_selection = n5cpp_s_selection,
	.vidioc_reqbufs = v4l2_m2m_ioctl_reqbufs,
	.vidioc_querybuf = v4l2_m2m_ioctl_querybuf,
	.vidioc_qbuf = v4l2_m2m_ioctl_qbuf,
	.vidioc_dqbuf = v4l2_m2m_ioctl_dqbuf,
	.vidioc_prepare_buf = v4l2_m2m_ioctl_prepare_buf,
	.vidioc_create_bufs = v4l2_m2m_ioctl_create_bufs,
	.vidioc_expbuf = v4l2_m2m_ioctl_expbuf,
	.vidioc_streamon = v4l2_m2m_ioctl_streamon,
	.vidioc_streamoff = v4l2_m2m_ioctl_streamoff,
};

static int n5cpp_queue_setup(struct vb2_queue *q, unsigned int *nbufs, unsigned int *nplanes, unsigned int sizes[],
			     struct device *alloc_devs[])
{
	struct n5cpp_ctx *ctx = vb2_get_drv_priv(q);
	u32 size = n5cpp_size(ctx, V4L2_TYPE_IS_OUTPUT(q->type));

	if (*nplanes)
		return sizes[0] < size ? -EINVAL : 0;
	*nplanes = 1;
	sizes[0] = size;
	return 0;
}

static int n5cpp_buf_prepare(struct vb2_buffer *vb)
{
	struct n5cpp_ctx *ctx = vb2_get_drv_priv(vb->vb2_queue);
	struct vb2_v4l2_buffer *v = to_vb2_v4l2_buffer(vb);
	bool out = V4L2_TYPE_IS_OUTPUT(vb->vb2_queue->type);
	u32 size = n5cpp_size(ctx, out);

	if (vb2_plane_size(vb, 0) < size)
		return -EINVAL;
	v->field = V4L2_FIELD_NONE;
	if (!out)
		vb2_set_plane_payload(vb, 0, size);
	return 0;
}

static void n5cpp_buf_queue(struct vb2_buffer *vb)
{
	struct n5cpp_ctx *ctx = vb2_get_drv_priv(vb->vb2_queue);

	v4l2_m2m_buf_queue(ctx->fh.m2m_ctx, to_vb2_v4l2_buffer(vb));
}

static void n5cpp_stop_streaming(struct vb2_queue *q)
{
	struct n5cpp_ctx *ctx = vb2_get_drv_priv(q);
	struct vb2_v4l2_buffer *b;

	for (;;) {
		b = V4L2_TYPE_IS_OUTPUT(q->type) ? v4l2_m2m_src_buf_remove(ctx->fh.m2m_ctx) :
						   v4l2_m2m_dst_buf_remove(ctx->fh.m2m_ctx);
		if (!b)
			break;
		v4l2_m2m_buf_done(b, VB2_BUF_STATE_ERROR);
	}
}

static const struct vb2_ops n5cpp_vb2_ops = {
	.queue_setup = n5cpp_queue_setup,
	.buf_prepare = n5cpp_buf_prepare,
	.buf_queue = n5cpp_buf_queue,
	.stop_streaming = n5cpp_stop_streaming,
};

static int n5cpp_queue_init(void *priv, struct vb2_queue *src, struct vb2_queue *dst)
{
	struct n5cpp_ctx *ctx = priv;
	struct vb2_queue *q;
	int ret, i;

	for (i = 0; i < 2; i++) {
		q = i ? dst : src;
		q->type = i ? V4L2_BUF_TYPE_VIDEO_CAPTURE : V4L2_BUF_TYPE_VIDEO_OUTPUT;
		q->io_modes = VB2_MMAP | VB2_DMABUF;
		q->drv_priv = ctx;
		q->buf_struct_size = sizeof(struct v4l2_m2m_buffer);
		q->ops = &n5cpp_vb2_ops;
		q->mem_ops = &vb2_dma_contig_memops;
		q->timestamp_flags = V4L2_BUF_FLAG_TIMESTAMP_COPY;
		q->lock = &ctx->c->vlock;
		q->dev = ctx->c->dev;
		ret = vb2_queue_init(q);
		if (ret)
			return ret;
	}
	return 0;
}

static int n5cpp_open(struct file *file)
{
	struct n5cpp *c = video_drvdata(file);
	struct n5cpp_ctx *ctx;
	int ret = 0;

	ctx = kzalloc(sizeof(*ctx), GFP_KERNEL);
	if (!ctx)
		return -ENOMEM;
	ctx->c = c;
	ctx->width = ctx->in_w = 1280;
	ctx->height = ctx->in_h = ctx->out_rows = 960;
	ctx->fourcc = V4L2_PIX_FMT_NV12;
	ctx->in_stride = ctx->out_stride = 1280;
	ctx->colorspace = V4L2_COLORSPACE_JPEG;
	ctx->denoise = ctx->sharpen = 100;

	mutex_lock(&c->vlock);
	if (!c->users) {
		mutex_lock(&c->lock);
		ret = n5cpp_power(c, true);
		if (ret)
			n5cpp_power(c, false);
		mutex_unlock(&c->lock);
	}
	if (ret)
		goto unlock;
	v4l2_fh_init(&ctx->fh, &c->vdev);
	v4l2_ctrl_handler_init(&ctx->ctrls, 2);
	v4l2_ctrl_new_custom(&ctx->ctrls, &n5cpp_ctrl_denoise, NULL);
	v4l2_ctrl_new_custom(&ctx->ctrls, &n5cpp_ctrl_sharpen, NULL);
	ctx->fh.ctrl_handler = &ctx->ctrls;
	ctx->fh.m2m_ctx = ctx->ctrls.error ? ERR_PTR(ctx->ctrls.error) : v4l2_m2m_ctx_init(c->m2m, ctx, n5cpp_queue_init);
	if (IS_ERR(ctx->fh.m2m_ctx)) {
		ret = PTR_ERR(ctx->fh.m2m_ctx);
		v4l2_ctrl_handler_free(&ctx->ctrls);
		v4l2_fh_exit(&ctx->fh);
		if (!c->users) {
			mutex_lock(&c->lock);
			n5cpp_power(c, false);
			mutex_unlock(&c->lock);
		}
		goto unlock;
	}
	v4l2_fh_add(&ctx->fh, file);
	c->users++;
unlock:
	mutex_unlock(&c->vlock);
	if (ret)
		kfree(ctx);
	return ret;
}

static int n5cpp_release(struct file *file)
{
	struct n5cpp *c = video_drvdata(file);
	struct n5cpp_ctx *ctx = n5cpp_file2ctx(file);

	mutex_lock(&c->vlock);
	v4l2_m2m_ctx_release(ctx->fh.m2m_ctx);
	v4l2_fh_del(&ctx->fh, file);
	v4l2_fh_exit(&ctx->fh);
	v4l2_ctrl_handler_free(&ctx->ctrls);
	if (!--c->users) {
		cancel_delayed_work_sync(&c->timeout);
		mutex_lock(&c->lock);
		n5cpp_power(c, false);
		mutex_unlock(&c->lock);
	}
	mutex_unlock(&c->vlock);
	kfree(ctx);
	return 0;
}

static const struct v4l2_file_operations n5cpp_fops = {
	.owner = THIS_MODULE,
	.open = n5cpp_open,
	.release = n5cpp_release,
	.poll = v4l2_m2m_fop_poll,
	.unlocked_ioctl = video_ioctl2,
	.mmap = v4l2_m2m_fop_mmap,
};

static int n5cpp_video_register(struct n5cpp *c)
{
	struct video_device *vd = &c->vdev;
	int ret;

	mutex_init(&c->vlock);
	INIT_DELAYED_WORK(&c->timeout, n5cpp_timeout);
	memcpy(c->hdr, n5cpp_hdr_default, sizeof(c->hdr));
	ret = v4l2_device_register(c->dev, &c->v4l2);
	if (ret)
		return ret;
	c->m2m = v4l2_m2m_init(&n5cpp_m2m_ops);
	if (IS_ERR(c->m2m)) {
		ret = PTR_ERR(c->m2m);
		goto unreg;
	}
	strscpy(vd->name, "n5-cpp", sizeof(vd->name));
	vd->fops = &n5cpp_fops;
	vd->ioctl_ops = &n5cpp_ioctl_ops;
	vd->release = video_device_release_empty;
	vd->lock = &c->vlock;
	vd->v4l2_dev = &c->v4l2;
	vd->vfl_dir = VFL_DIR_M2M;
	vd->device_caps = V4L2_CAP_VIDEO_M2M | V4L2_CAP_STREAMING;
	video_set_drvdata(vd, c);
	ret = video_register_device(vd, VFL_TYPE_VIDEO, -1);
	if (ret)
		goto m2m;
	dev_info(c->dev, "video device %s\n", video_device_node_name(vd));
	return 0;
m2m:
	v4l2_m2m_release(c->m2m);
unreg:
	v4l2_device_unregister(&c->v4l2);
	return ret;
}

static const struct file_operations power_fops = { .open = simple_open, .write = power_write };
static const struct file_operations msg_fops = { .open = simple_open, .write = msg_write };
static const struct file_operations buf_fops = { .read = buf_read, .write = buf_write, .llseek = default_llseek };

static ssize_t hdr_read(struct file *f, char __user *u, size_t n, loff_t *o)
{
	struct n5cpp *c = f->private_data;

	return simple_read_from_buffer(u, n, o, c->hdr, sizeof(c->hdr));
}

static ssize_t hdr_write(struct file *f, const char __user *u, size_t n, loff_t *o)
{
	struct n5cpp *c = f->private_data;

	return simple_write_to_buffer(c->hdr, sizeof(c->hdr), o, u, n);
}
static const struct file_operations hdr_fops = { .open = simple_open, .read = hdr_read, .write = hdr_write, .llseek = default_llseek };

static int n5cpp_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct n5cpp *c;
	int ret;

	c = devm_kzalloc(dev, sizeof(*c), GFP_KERNEL);
	if (!c)
		return -ENOMEM;
	c->dev = dev;
	mutex_init(&c->lock);
	spin_lock_init(&c->rxlock);
	platform_set_drvdata(pdev, c);
	c->base = devm_platform_ioremap_resource_byname(pdev, "cpp");
	c->vbif = devm_platform_ioremap_resource_byname(pdev, "vbif");
	c->hw = devm_platform_ioremap_resource_byname(pdev, "hw");
	if (IS_ERR(c->base) || IS_ERR(c->vbif) || IS_ERR(c->hw))
		return -ENOMEM;
	c->nclks = devm_clk_bulk_get_all(dev, &c->clks);
	if (c->nclks < 0)
		return dev_err_probe(dev, c->nclks, "clocks\n");
	clk_set_rate(devm_clk_get(dev, "core"), 266670000);
	clk_set_rate(devm_clk_get(dev, "vfe"), 266670000);
	c->icc = devm_of_icc_get(dev, "cpp-mem");
	if (IS_ERR(c->icc)) {
		if (PTR_ERR(c->icc) == -EPROBE_DEFER)
			return -EPROBE_DEFER;
		c->icc = NULL;	/* works without, only slower */
	}
	c->irq = platform_get_irq(pdev, 0);
	if (c->irq < 0)
		return c->irq;
	ret = devm_request_irq(dev, c->irq, n5cpp_irq, IRQF_NO_AUTOEN, "n5-cpp", c);
	if (ret)
		return ret;
	enable_irq(c->irq);

	dma_set_mask_and_coherent(dev, DMA_BIT_MASK(32));
	/* a foreign buffer must land in one piece of address space: the mapping splits at this size */
	dma_set_max_seg_size(dev, UINT_MAX);
	c->size = (size_t)buf_mb << 20;
	if (c->size) {
		c->in = dma_alloc_coherent(dev, c->size, &c->in_iova, GFP_KERNEL);
		c->out = dma_alloc_coherent(dev, c->size, &c->out_iova, GFP_KERNEL);
	}
	if (c->size && (!c->in || !c->out)) {
		dev_err(dev, "no memory for the image buffers\n");
		ret = -ENOMEM;
		goto free;
	}
	dev_info(dev, "buffers of %zu bytes: in %pad out %pad\n", c->size, &c->in_iova, &c->out_iova);

	pm_runtime_enable(dev);
	ret = n5cpp_video_register(c);
	if (ret) {
		pm_runtime_disable(dev);
		goto free;
	}
	c->dbg = debugfs_create_dir("n5cpp", NULL);
	debugfs_create_file("power", 0200, c->dbg, c, &power_fops);
	debugfs_create_file("msg", 0200, c->dbg, c, &msg_fops);
	debugfs_create_file("rx", 0400, c->dbg, c, &rx_fops);
	debugfs_create_file("info", 0400, c->dbg, c, &info_fops);
	debugfs_create_file("hdr", 0600, c->dbg, c, &hdr_fops);
	debugfs_create_file("in", 0600, c->dbg, c, &buf_fops);
	debugfs_create_file("out", 0600, c->dbg, c, &buf_fops);
	return 0;
free:
	if (c->in)
		dma_free_coherent(dev, c->size, c->in, c->in_iova);
	if (c->out)
		dma_free_coherent(dev, c->size, c->out, c->out_iova);
	return ret;
}

static void n5cpp_remove(struct platform_device *pdev)
{
	struct n5cpp *c = platform_get_drvdata(pdev);

	debugfs_remove_recursive(c->dbg);
	video_unregister_device(&c->vdev);
	v4l2_m2m_release(c->m2m);
	v4l2_device_unregister(&c->v4l2);
	cancel_delayed_work_sync(&c->timeout);
	mutex_lock(&c->lock);
	n5cpp_power(c, false);
	mutex_unlock(&c->lock);
	pm_runtime_disable(c->dev);
	if (c->size) {
		dma_free_coherent(c->dev, c->size, c->in, c->in_iova);
		dma_free_coherent(c->dev, c->size, c->out, c->out_iova);
	}
}
static const struct of_device_id n5cpp_of[] = {
	{ .compatible = "n5,msm8974-cpp" },
	{ }
};
MODULE_DEVICE_TABLE(of, n5cpp_of);

static struct platform_driver n5cpp_driver = {
	.probe = n5cpp_probe,
	.remove = n5cpp_remove,
	.driver = { .name = "n5-cpp", .of_match_table = n5cpp_of },
};
module_platform_driver(n5cpp_driver);
MODULE_DESCRIPTION("MSM8974 camera post processor");
MODULE_LICENSE("GPL");
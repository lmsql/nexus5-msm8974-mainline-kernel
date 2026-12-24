// SPDX-License-Identifier: GPL-2.0-only
/*
 * n5-cpp: Qualcomm camera post processor (CPP) of MSM8974, test bench.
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
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/pm_runtime.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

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
static unsigned int buf_mb = 8;
module_param(buf_mb, uint, 0644);

#define RXLOG 1024

struct n5cpp {
	struct device *dev;
	void __iomem *base, *vbif, *hw;
	struct clk_bulk_data *clks;
	int nclks, irq;
	bool on;
	u32 fw_version;
	struct mutex lock;
	spinlock_t rxlock;
	u32 rx[RXLOG];
	unsigned int rxn, irqs;
	void *in, *out;
	dma_addr_t in_iova, out_iova;
	size_t size;
	struct dentry *dbg;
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

static irqreturn_t n5cpp_irq(int irq, void *data)
{
	struct n5cpp *c = data;
	u32 st = readl(c->base + MICRO_IRQGEN_STAT), n, i;
	unsigned long flags;

	spin_lock_irqsave(&c->rxlock, flags);
	c->irqs++;
	if (st & 0x8) {
		n = readl(c->base + MICRO_FIFO_TX_STAT) >> 2;
		for (i = 0; i < n && i < 64; i++) {
			u32 v = readl(c->base + MICRO_FIFO_TX_DATA);

			if (c->rxn < RXLOG)
				c->rx[c->rxn++] = v;
		}
	}
	if ((st & 0x7c0) && c->rxn + 2 <= RXLOG) {
		c->rx[c->rxn++] = 0xfa7a1000;	/* marker: fatal, next word is the status */
		c->rx[c->rxn++] = st;
	}
	spin_unlock_irqrestore(&c->rxlock, flags);
	writel(st, c->base + MICRO_IRQGEN_CLR);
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
	if (c->on)
		for (i = 0; i < n / 4; i++)
			cpp_write(c, w[i]);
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

	seq_printf(s, "on %d fw %08x irqs %u size %zu in %pad out %pad\n", c->on, c->fw_version, c->irqs,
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

static const struct file_operations power_fops = { .open = simple_open, .write = power_write };
static const struct file_operations msg_fops = { .open = simple_open, .write = msg_write };
static const struct file_operations buf_fops = { .read = buf_read, .write = buf_write, .llseek = default_llseek };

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
	c->irq = platform_get_irq(pdev, 0);
	if (c->irq < 0)
		return c->irq;
	ret = devm_request_irq(dev, c->irq, n5cpp_irq, IRQF_NO_AUTOEN, "n5-cpp", c);
	if (ret)
		return ret;
	enable_irq(c->irq);

	dma_set_mask_and_coherent(dev, DMA_BIT_MASK(32));
	c->size = (size_t)buf_mb << 20;
	c->in = dma_alloc_coherent(dev, c->size, &c->in_iova, GFP_KERNEL);
	c->out = dma_alloc_coherent(dev, c->size, &c->out_iova, GFP_KERNEL);
	if (!c->in || !c->out) {
		dev_err(dev, "no memory for the image buffers\n");
		ret = -ENOMEM;
		goto free;
	}
	dev_info(dev, "buffers of %zu bytes: in %pad out %pad\n", c->size, &c->in_iova, &c->out_iova);

	pm_runtime_enable(dev);
	c->dbg = debugfs_create_dir("n5cpp", NULL);
	debugfs_create_file("power", 0200, c->dbg, c, &power_fops);
	debugfs_create_file("msg", 0200, c->dbg, c, &msg_fops);
	debugfs_create_file("rx", 0400, c->dbg, c, &rx_fops);
	debugfs_create_file("info", 0400, c->dbg, c, &info_fops);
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
	mutex_lock(&c->lock);
	n5cpp_power(c, false);
	mutex_unlock(&c->lock);
	pm_runtime_disable(c->dev);
	dma_free_coherent(c->dev, c->size, c->in, c->in_iova);
	dma_free_coherent(c->dev, c->size, c->out, c->out_iova);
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
MODULE_DESCRIPTION("MSM8974 camera post processor, bring-up step 1");
MODULE_LICENSE("GPL");
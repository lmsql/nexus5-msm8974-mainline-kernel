// SPDX-License-Identifier: GPL-2.0-only
/*
 * n5-cpp: Qualcomm camera post processor (CPP) of MSM8974, step 1.
 * Powers the block, talks to the boot ROM of its microcontroller, loads the
 * firmware and reads the versions. Register offsets and the boot handshake
 * follow the vendor kernel's msm_cpp.c (GPL).
 */
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/firmware.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/pm_runtime.h>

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

struct n5cpp {
	struct device *dev;
	void __iomem *base, *vbif, *hw;
	struct clk_bulk_data *clks;
	int nclks;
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
	dev_info(c->dev, "FIRMWARE RUNS, version %08x\n", v);
	return cpp_poll(c, MSG_ID_TRAILER, "version: trailer");
}

static int n5cpp_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct n5cpp *c;
	int ret;

	c = devm_kzalloc(dev, sizeof(*c), GFP_KERNEL);
	if (!c)
		return -ENOMEM;
	c->dev = dev;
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

	pm_runtime_enable(dev);
	ret = pm_runtime_resume_and_get(dev);
	if (ret)
		goto off;
	ret = clk_bulk_prepare_enable(c->nclks, c->clks);
	if (ret) {
		dev_err(dev, "clock enable: %d\n", ret);
		goto put;
	}
	dev_info(dev, "core clock %lu Hz\n", clk_get_rate(devm_clk_get(dev, "core")));
	ret = cpp_boot(c);
	dev_info(dev, "step 1 result: %d\n", ret);
	writel(0x0, c->base + MICRO_CLKEN_CTL);
	clk_bulk_disable_unprepare(c->nclks, c->clks);
put:
	pm_runtime_put_sync(dev);
off:
	pm_runtime_disable(dev);
	return 0;	/* stay bound: the result is in the log */
}

static const struct of_device_id n5cpp_of[] = {
	{ .compatible = "n5,msm8974-cpp" },
	{ }
};
MODULE_DEVICE_TABLE(of, n5cpp_of);

static struct platform_driver n5cpp_driver = {
	.probe = n5cpp_probe,
	.driver = { .name = "n5-cpp", .of_match_table = n5cpp_of },
};
module_platform_driver(n5cpp_driver);
MODULE_DESCRIPTION("MSM8974 camera post processor, bring-up step 1");
MODULE_LICENSE("GPL");
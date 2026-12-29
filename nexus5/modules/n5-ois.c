// SPDX-License-Identifier: GPL-2.0-only
/*
 * Optical image stabiliser of the LG Nexus 5 (hammerhead) rear camera.
 *
 * The module carries one of two controllers, told apart by the maker byte in
 * its EEPROM: ON Semi LC898111A or Rohm BU24205GWL. Both read their own gyro
 * and drive the lens by themselves. The CPU only loads the settings when the
 * camera starts, switches between photo and video, and parks the lens at the
 * end. There is no timer, no interrupt and no polling in between.
 *
 * The register sequences come from LG's GPL driver in Google's msm 3.4 kernel
 * (camera_v2/sensor/ois, Copyright (c) 2013, The LG Electronics; Copyright (c)
 * 2011-2013, The Linux Foundation). lc898111a-seq.h is cut out of it.
 *
 * /dev/n5ois: write "1" for photo and preview, "2" for video, "0" for off.
 * Closing the file switches the stabiliser off, also when the camera process
 * dies. Reading it reports the state, for tests.
 */
#include <linux/delay.h>
#include <linux/firmware.h>
#include <linux/i2c.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <media/n5-cam-power.h>
#include <linux/unaligned.h>
#include <linux/workqueue.h>

#define EEPROM_ADDR	0x50
#define ONSEMI_ADDR	0x24
#define ROHM_ADDR	0x3e
#define EEPROM_MAKER	0x0700

enum { MODE_OFF, MODE_STILL, MODE_VIDEO };

struct ois_chip {
	const char *name;
	u8 addr;
	int (*on)(void);
	int (*mode)(int mode);
	void (*park)(void);
	int (*stat)(s16 *gyro, s16 *hall);
};

static struct i2c_adapter *ois_adap;
static struct workqueue_struct *ois_wq;
static struct miscdevice ois_misc;
static DEFINE_MUTEX(ois_lock);		/* the hardware and the state below */
static const struct ois_chip *ois_chip;
static int ois_maker = -1;
static int ois_state;			/* what the hardware does */
static int ois_target;			/* what the camera asked for */
static bool ois_powered;
static bool ois_failed;			/* no retries until the next open */
static int ois_err;			/* first bus error of a sequence */
static unsigned long ois_busy;		/* one writer at a time */

/* ---- bus ---- */

static int ois_xfer_write(u8 addr, u16 reg, const u8 *data, int len)
{
	u8 buf[10];
	struct i2c_msg msg = { .addr = addr, .len = len + 2, .buf = buf };
	int ret;

	if (len > 8)
		return -EINVAL;
	put_unaligned_be16(reg, buf);
	memcpy(buf + 2, data, len);
	ret = i2c_transfer(ois_adap, &msg, 1);
	return ret == 1 ? 0 : ret < 0 ? ret : -EIO;
}

static int ois_xfer_read(u8 addr, u16 reg, u8 *data, int len)
{
	u8 buf[2];
	struct i2c_msg msg[2] = {
		{ .addr = addr, .len = 2, .buf = buf },
		{ .addr = addr, .len = len, .buf = data, .flags = I2C_M_RD },
	};
	int ret;

	put_unaligned_be16(reg, buf);
	ret = i2c_transfer(ois_adap, msg, 2);
	return ret == 2 ? 0 : ret < 0 ? ret : -EIO;
}

/*
 * The sequences do not look at each result: after the first error the rest is
 * skipped, and the caller finds the error in ois_err.
 */
static void ois_wr(u16 reg, const u8 *data, int len)
{
	if (ois_err)
		return;
	ois_err = ois_xfer_write(ois_chip->addr, reg, data, len);
	if (ois_err)
		pr_err("n5-ois: write %04x: %d\n", reg, ois_err);
}

static void ois_rd(u16 reg, u8 *data, int len)
{
	memset(data, 0, len);
	if (ois_err)
		return;
	ois_err = ois_xfer_read(ois_chip->addr, reg, data, len);
	if (ois_err)
		pr_err("n5-ois: read %04x: %d\n", reg, ois_err);
}

static void reg_write_addr(u16 reg, u8 val)
{
	ois_wr(reg, &val, 1);
}

static void reg_read_addr(u16 reg, u8 *val)
{
	ois_rd(reg, val, 1);
}

static void ram_write_addr(u16 reg, u16 val)
{
	u8 b[2];

	put_unaligned_be16(val, b);
	ois_wr(reg, b, 2);
}

static void ram_read_addr(u16 reg, u16 *val)
{
	u8 b[2];

	ois_rd(reg, b, 2);
	*val = get_unaligned_be16(b);
}

static void ram_write_32addr(u16 reg, u32 val)
{
	u8 b[4];

	put_unaligned_be32(val, b);
	ois_wr(reg, b, 4);
}

static void ram_read_32addr(u16 reg, u32 *val)
{
	u8 b[4];

	ois_rd(reg, b, 4);
	*val = get_unaligned_be32(b);
}

static void ee_read(u16 reg, u8 *data, int len)
{
	memset(data, 0, len);
	if (ois_err)
		return;
	ois_err = ois_xfer_read(EEPROM_ADDR, reg, data, len);
	if (ois_err)
		pr_err("n5-ois: EEPROM %04x: %d\n", reg, ois_err);
}

static u16 ee16(u16 reg)
{
	u8 b[2];

	ee_read(reg, b, 2);
	return get_unaligned_be16(b);
}

static u32 ee32(u16 reg)
{
	u8 b[4];

	ee_read(reg, b, 4);
	return get_unaligned_be32(b);
}

static void with_time(unsigned int ms)
{
	usleep_range(ms * 1000, ms * 1000 + 500);
}

/* ---- ON Semi LC898111A ---- */

#include "lc898111a-seq.h"

static void e2p_data(void)
{
	memset(&StCalDat, 0, sizeof(StCalDat));
	StCalDat.UsAdjCompF = ee16(ADJ_COMP_FLAG);
	StCalDat.StHalAdj.UsHlxOff = ee16(HALL_OFFSET_X);
	StCalDat.StHalAdj.UsHlxGan = ee16(HALL_BIAS_X);
	StCalDat.StHalAdj.UsAdxOff = ee16(HALL_AD_OFFSET_X);
	StCalDat.StHalAdj.UsHlyOff = ee16(HALL_OFFSET_Y);
	StCalDat.StHalAdj.UsHlyGan = ee16(HALL_BIAS_Y);
	StCalDat.StHalAdj.UsAdyOff = ee16(HALL_AD_OFFSET_Y);
	StCalDat.StLopGan.UsLxgVal = ee16(LOOP_GAIN_X);
	StCalDat.StLopGan.UsLygVal = ee16(LOOP_GAIN_Y);
	StCalDat.StLenCen.UsLsxVal = ee16(LENS_CENTER_FINAL_X);
	StCalDat.StLenCen.UsLsyVal = ee16(LENS_CENTER_FINAL_Y);
	StCalDat.StGvcOff.UsGxoVal = ee16(GYRO_AD_OFFSET_X);
	StCalDat.StGvcOff.UsGyoVal = ee16(GYRO_AD_OFFSET_Y);
	StCalDat.UlGxgVal = ee32(GYRO_GAIN_X);
	StCalDat.UlGygVal = ee32(GYRO_GAIN_Y);
	StCalDat.UsOscVal = ee16(OSC_CLK_VAL);
	StCalDat.UsVerDat = ee16(SYSTEM_VERSION_INFO);
}

static int onsemi_on(void)
{
	u8 probe;
	int ret;

	reg_read_addr(0x027f, &probe);
	if (ois_err)
		return ois_err;

	with_time(5);
	reg_write_addr(SOFRES1, 0x00);
	with_time(5);
	reg_write_addr(SOFRES1, 0x11);

	e2p_data();
	version_info();
	if (ois_err)
		return ois_err;
	/* the version picks a row of the filter tables */
	if (UcVerLow >= ARRAY_SIZE(CsHalReg) || UcVerLow >= ARRAY_SIZE(CsHalFil) ||
	    UcVerLow >= ARRAY_SIZE(CsGyrFil)) {
		pr_err("n5-ois: unknown filter version %04x\n", StCalDat.UsVerDat);
		return -ENODEV;
	}

	init_clk();
	init_io_port();
	init_mon();
	init_srv();
	init_gyro();
	ret = init_hll_filter();
	if (!ret)
		ret = init_gyro_filter();
	if (!ret)
		ret = init_digital_gyro();
	if (ois_err || ret)
		return ois_err ?: ret;
	init_adjust();

	with_time(5);
	return_center(0);
	msleep(100);
	return ois_err;
}

static int onsemi_mode(int mode)
{
	if (ois_state != MODE_OFF)
		ois_diable();
	vs_mode_convert(mode == MODE_VIDEO ? ON : OFF);
	ois_enable();
	return ois_err;
}

/* let the lens down slowly, otherwise it drops with a click */
static void onsemi_park(void)
{
	u16 hall;
	int i;

	ois_diable();
	with_time(1);

	ram_write_addr(LXOLMT, 0x1200);
	with_time(2);
	ram_read_addr(HXTMP, &hall);
	ram_write_addr(HXSEPT1, -hall);

	ram_write_addr(LYOLMT, 0x1200);
	with_time(2);
	ram_read_addr(HYTMP, &hall);
	ram_write_addr(HYSEPT1, -hall);

	for (i = 0x1100; i >= 0 && !ois_err; i -= 0x100) {
		ram_write_addr(LXOLMT, i);
		ram_write_addr(LYOLMT, i);
		with_time(2);
	}

	srv_con(X_DIR, OFF);
	srv_con(Y_DIR, OFF);
}

/* the chip computes with 32-bit floats; 1.0 becomes 32767 here */
static s16 float_to_s16(u32 f)
{
	int shift = 127 + 23 - 15 - (int)((f >> 23) & 0xff);
	u32 frac = (f & 0x7fffff) | 0x800000;

	if (shift < 9)
		frac = 0x7fff;
	else
		frac = shift > 31 ? 0 : frac >> shift;
	return f >> 31 ? -(s16)frac : (s16)frac;
}

static int onsemi_stat(s16 *gyro, s16 *hall)
{
	u32 g;
	u16 h;

	ram_read_32addr(GXADZ, &g);
	gyro[0] = float_to_s16(g);
	ram_read_32addr(GYADZ, &g);
	gyro[1] = float_to_s16(g);
	ram_read_addr(HXIN, &h);
	hall[0] = h;
	ram_read_addr(HYIN, &h);
	hall[1] = h;
	return ois_err;
}

static const struct ois_chip onsemi = {
	.name = "LC898111A",
	.addr = ONSEMI_ADDR,
	.on = onsemi_on,
	.mode = onsemi_mode,
	.park = onsemi_park,
	.stat = onsemi_stat,
};

/* ---- Rohm BU24205GWL ---- */

#define ROHM_CAL		0x0900
#define ROHM_CAL_LEN		28
#define ROHM_CAL_VERSION	(ROHM_CAL + 0x1c)
#define ROHM_CAL_DEST		0x13a8

static const struct {
	const char *name[3];
	u32 sum;
} rohm_fw[] = {
	{ { "bu24205_LGIT_VER_2_DATA1.bin", "bu24205_LGIT_VER_2_DATA2.bin",
	    "bu24205_LGIT_VER_2_DATA3.bin" }, 0x0002f737 },
	/* LG's driver asks for VER_3_CAL without ".bin", never finds it and
	 * always ends up with these */
	{ { "bu24205_LGIT_VER_3_DATA1.bin", "bu24205_LGIT_VER_3_DATA2.bin",
	    "bu24205_LGIT_VER_3_DATA3.bin" }, 0x0002f836 },
};

static const struct {
	u16 size, dest;
} rohm_part[3] = { { 0x0894, 0x0000 }, { 0x00d4, 0x5400 }, { 0x0098, 0x1188 } };

/* 0: no answer; the chip sets 1 when it is ready for the next command */
static int rohm_ready(void)
{
	u8 status = 0;
	int i;

	for (i = 0; i < 10; i++) {
		reg_read_addr(0x6024, &status);
		if (ois_err || status == 1)
			break;
		with_time(2);
	}
	return ois_err ? 0 : status;
}

static void rohm_load(u16 dest, const u8 *data, int len)
{
	int n;

	for (; len > 0 && !ois_err; len -= n, data += n, dest += n) {
		n = min(len, 6);
		ois_wr(dest, data, n);
	}
}

static int rohm_on(void)
{
	const struct firmware *fw;
	u8 cal[ROHM_CAL_LEN];
	int ver, i, ret;
	u32 sum;

	ver = ee16(ROHM_CAL_VERSION);
	if (ois_err)
		return ois_err;
	if (ver < 1 || ver > ARRAY_SIZE(rohm_fw)) {
		pr_err("n5-ois: unknown calibration version %d\n", ver);
		return -ENODEV;
	}
	if (!rohm_ready())
		return ois_err ?: -ETIMEDOUT;

	reg_write_addr(0xf010, 0x00);		/* start of the download */
	for (i = 0; i < 3; i++) {
		ret = request_firmware(&fw, rohm_fw[ver - 1].name[i],
				       ois_misc.this_device);
		if (ret)
			return ret;
		if (fw->size == rohm_part[i].size)
			rohm_load(rohm_part[i].dest, fw->data, fw->size);
		else
			ret = -EINVAL;
		release_firmware(fw);
		if (ret)
			return ret;
	}
	ram_read_32addr(0xf008, &sum);
	if (!ois_err && sum != rohm_fw[ver - 1].sum) {
		pr_err("n5-ois: checksum %08x\n", sum);
		return -EIO;
	}
	for (i = 0; i < ROHM_CAL_LEN; i += 4)
		ee_read(ROHM_CAL + i, cal + i, 4);
	rohm_load(ROHM_CAL_DEST, cal, ROHM_CAL_LEN);
	reg_write_addr(0xf006, 0x00);		/* end of the download */
	if (!rohm_ready())
		return ois_err ?: -ETIMEDOUT;

	for (i = 0; i < 5; i++) {
		reg_write_addr(0x6020, 0x01);	/* lens to the centre */
		if (rohm_ready())
			break;
	}
	if (i == 5)
		return ois_err ?: -ETIMEDOUT;
	reg_write_addr(0x6023, 0x04);		/* gyro on */
	if (!rohm_ready())
		return ois_err ?: -ETIMEDOUT;
	return ois_err;
}

static int rohm_mode(int mode)
{
	if (ois_state != MODE_OFF) {
		reg_write_addr(0x6020, 0x01);
		if (!rohm_ready())
			return ois_err ?: -ETIMEDOUT;
	}
	/* LG uses the same setting for preview with photos and for video */
	reg_write_addr(0x6021, 0x11);
	reg_write_addr(0x6020, 0x02);
	return ois_err;
}

static void rohm_park(void)
{
	reg_write_addr(0x6020, 0x01);
	if (!rohm_ready())
		return;
	reg_write_addr(0x609e, 0x01);
	msleep(100);
}

static int rohm_stat(s16 *gyro, s16 *hall)
{
	u16 v;
	u8 b;

	ram_read_addr(0x6044, &v);
	gyro[0] = v;
	ram_read_addr(0x6042, &v);
	gyro[1] = v;
	reg_read_addr(0x6058, &b);
	hall[0] = (s8)b * 256;
	reg_read_addr(0x6059, &b);
	hall[1] = (s8)b * 256;
	return ois_err;
}

static const struct ois_chip rohm = {
	.name = "BU24205GWL",
	.addr = ROHM_ADDR,
	.on = rohm_on,
	.mode = rohm_mode,
	.park = rohm_park,
	.stat = rohm_stat,
};

/* ---- common part ---- */

static int ois_identify(void)
{
	u8 maker;

	if (ois_chip)
		return 0;
	ee_read(EEPROM_MAKER, &maker, 1);
	if (ois_err)
		return ois_err;
	ois_maker = maker;
	switch (maker) {
	case 1:
		ois_chip = &onsemi;
		break;
	case 2:
	case 5:
		ois_chip = &rohm;
		break;
	default:
		pr_err("n5-ois: unknown maker %d\n", maker);
		return -ENODEV;
	}
	pr_info("n5-ois: %s (maker %d)\n", ois_chip->name, maker);
	return 0;
}

static void ois_power_off(void)
{
	n5_cam_power_put(NULL);
	ois_powered = false;
	ois_state = MODE_OFF;
}

static int ois_start(void)
{
	int ret;

	ret = n5_cam_power_get(NULL);
	if (ret)
		return ret;
	ois_powered = true;
	msleep(20);
	ret = ois_identify();
	return ret ?: ois_chip->on();
}

static void ois_work_fn(struct work_struct *work)
{
	int target = READ_ONCE(ois_target);
	int ret = 0;

	mutex_lock(&ois_lock);
	ois_err = 0;
	if (target == ois_state || (ois_failed && target != MODE_OFF))
		goto out;

	if (target == MODE_OFF) {
		ois_chip->park();
		ois_power_off();
		goto out;
	}

	if (!ois_powered)
		ret = ois_start();
	if (!ret)
		ret = ois_chip->mode(target);
	if (ret) {
		pr_err("n5-ois: start failed: %d\n", ret);
		ois_failed = true;
		if (ois_powered)
			ois_power_off();
	} else {
		ois_state = target;
	}
out:
	mutex_unlock(&ois_lock);
}
static DECLARE_WORK(ois_work, ois_work_fn);

static void ois_request(int target)
{
	WRITE_ONCE(ois_target, target);
	queue_work(ois_wq, &ois_work);
}

static int ois_open(struct inode *inode, struct file *file)
{
	/* whoever only reads may look on while the camera has it */
	if (!(file->f_mode & FMODE_WRITE))
		return 0;
	if (test_and_set_bit(0, &ois_busy))
		return -EBUSY;
	mutex_lock(&ois_lock);
	ois_failed = false;
	mutex_unlock(&ois_lock);
	return 0;
}

static int ois_release(struct inode *inode, struct file *file)
{
	if (!(file->f_mode & FMODE_WRITE))
		return 0;
	ois_request(MODE_OFF);
	clear_bit(0, &ois_busy);
	return 0;
}

static ssize_t ois_write(struct file *file, const char __user *buf,
			 size_t len, loff_t *pos)
{
	char c;

	if (!len)
		return 0;
	if (get_user(c, buf))
		return -EFAULT;
	if (c < '0' || c > '2')
		return -EINVAL;
	/* does not wait: the camera must not start later because of this */
	ois_request(c - '0');
	return len;
}

static ssize_t ois_read(struct file *file, char __user *buf, size_t len,
			loff_t *pos)
{
	s16 gyro[2] = {}, hall[2] = {};
	char text[128];
	int n, ret = 0;

	mutex_lock(&ois_lock);
	ois_err = 0;
	if (ois_state != MODE_OFF)
		ret = ois_chip->stat(gyro, hall);
	n = scnprintf(text, sizeof(text),
		      "maker %d chip %s mode %d failed %d err %d gyro %d %d hall %d %d\n",
		      ois_maker, ois_chip ? ois_chip->name : "-", ois_state,
		      ois_failed, ret, gyro[0], gyro[1], hall[0], hall[1]);
	mutex_unlock(&ois_lock);
	if (len < n)
		return -EINVAL;
	return copy_to_user(buf, text, n) ? -EFAULT : n;
}

static const struct file_operations ois_fops = {
	.owner = THIS_MODULE,
	.open = ois_open,
	.release = ois_release,
	.read = ois_read,
	.write = ois_write,
	.llseek = noop_llseek,
};

static struct miscdevice ois_misc = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "n5ois",
	.fops = &ois_fops,
};

static int __init ois_init(void)
{
	struct device_node *sensor, *bus;
	int ret;

	sensor = of_find_compatible_node(NULL, NULL, "sony,imx179");
	bus = of_get_parent(sensor);
	of_node_put(sensor);
	ois_adap = bus ? of_get_i2c_adapter_by_node(bus) : NULL;
	of_node_put(bus);
	if (!ois_adap)
		return -ENODEV;

	ois_wq = alloc_ordered_workqueue("n5-ois", 0);
	if (!ois_wq) {
		ret = -ENOMEM;
		goto err_adap;
	}

	ret = misc_register(&ois_misc);
	if (ret)
		goto err_wq;
	return 0;

err_wq:
	destroy_workqueue(ois_wq);
err_adap:
	i2c_put_adapter(ois_adap);
	return ret;
}

static void __exit ois_exit(void)
{
	misc_deregister(&ois_misc);
	destroy_workqueue(ois_wq);	/* finishes the parking first */
	i2c_put_adapter(ois_adap);
}

module_init(ois_init);
module_exit(ois_exit);

MODULE_SOFTDEP("pre: imx179 i2c-qcom-cci");
MODULE_DESCRIPTION("LG Nexus 5 rear camera optical image stabiliser");
MODULE_LICENSE("GPL");

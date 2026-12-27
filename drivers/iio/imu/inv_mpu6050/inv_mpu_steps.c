// SPDX-License-Identifier: GPL-2.0-only
/*
 * Step counting by the motion processor (DMP) inside the MPU-6515, as the Nexus 5 did it originally.
 *
 * The processor runs InvenSense's own program, which it loses with the supply. It is loaded each time counting is
 * switched on. It then takes the accelerometer at 200 Hz, counts without the CPU, also in sleep, and raises an
 * interrupt for a step. Addresses and values are those of the 3.4 driver (drivers/staging/iio/imu/inv_mpu).
 */

#include <linux/crc32.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/firmware.h>
#include <linux/pm_runtime.h>
#include <linux/regmap.h>
#include <linux/slab.h>
#include <linux/sysfs.h>
#include <linux/unaligned.h>

#include "inv_mpu_iio.h"

#define N5_DMP_FW		"inv_mpu6515_dmp.bin"
#define N5_DMP_SIZE		2639
#define N5_DMP_CRC		0xa139df62
/* the first 32 bytes belong to the chip */
#define N5_DMP_LOAD_START	0x20
#define N5_DMP_PROGRAM_START	0x0400

#define N5_REG_MEM_BANK		0x6D
#define N5_REG_MEM_ADDR		0x6E
#define N5_REG_MEM_RW		0x6F
#define N5_REG_PROGRAM_START	0x70

#define N5_MEM_PEAK_THRESHOLD	920
#define N5_MEM_STEPS		864
/* for the 2 g range; the program works on raw samples, so it is halved with every wider range */
#define N5_PEAK_THRESHOLD_2G	0x02031885

struct n5_dmp_patch {
	u16 addr;
	u8 len;
	u8 val[3];
};

static const struct n5_dmp_patch n5_dmp_setup[] = {
	/* how the chip sits in the phone: x and y swapped, z turned round */
	{ 1203, 3, { 0xcd, 0x4c, 0x6c } },
	{ 1228, 3, { 0x36, 0x56, 0x77 } },
	{ 1207, 3, { 0xc9, 0x0c, 0x2c } },
	{ 1214, 3, { 0x26, 0x46, 0x67 } },
	/* nothing of the processor's own goes to the FIFO */
	{ 2198, 2, { 0xf4, 0x12 } },	/* gyroscope */
	{ 2164, 2, { 0xf4, 0x12 } },	/* accelerometer */
	{ 2060, 2, { 0xf4, 0x13 } },	/* rotation without compass */
	{ 2095, 2, { 0xf4, 0x13 } },	/* rotation */
	{ 2130, 2, { 0xf4, 0x12 } },	/* rotation while walking */
	{ 2030, 2, { 0xf4, 0x0e } },	/* step packets */
	{ 2232, 2, { 0xf4, 0x12 } },	/* compass */
	{ 2266, 2, { 0xf4, 0x12 } },	/* pressure */
	{ 2605, 2, { 0xf4, 0x03 } },	/* step mark in other packets */
	{ 2362, 1, { 0xa3 } },		/* interrupt for events only */
	{ 2364, 1, { 0xf1 } },		/* step counter on */
	{ 2593, 3, { 0xf4, 0x44, 0xf1 } },	/* interrupt for a step */
};

static int n5_dmp_seek(struct inv_mpu6050_state *st, unsigned int addr)
{
	int ret = regmap_write(st->map, N5_REG_MEM_BANK, addr >> 8);

	return ret ?: regmap_write(st->map, N5_REG_MEM_ADDR, addr & 0xff);
}

/* one access must stay inside a bank of 256 bytes; the buffer must be fit for DMA */
static int n5_dmp_xfer(struct inv_mpu6050_state *st, unsigned int addr, u8 *buf, size_t len, bool write)
{
	while (len) {
		size_t n = min3(len, (size_t)32, (size_t)(256 - (addr & 0xff)));
		int ret = n5_dmp_seek(st, addr);

		if (!ret)
			ret = write ? regmap_noinc_write(st->map, N5_REG_MEM_RW, buf, n) :
				      regmap_noinc_read(st->map, N5_REG_MEM_RW, buf, n);
		if (ret)
			return ret;
		addr += n;
		buf += n;
		len -= n;
	}
	return 0;
}

/* called with st->lock held, the chip on */
int n5_dmp_scale(struct inv_mpu6050_state *st)
{
	u8 *b __free(kfree) = kmalloc(4, GFP_KERNEL);

	if (!b)
		return -ENOMEM;
	put_unaligned_be32(N5_PEAK_THRESHOLD_2G >> st->chip_config.accl_fs, b);
	return n5_dmp_xfer(st, N5_MEM_PEAK_THRESHOLD, b, 4, true);
}

/* the steps since the program was loaded; called with st->lock held, the chip on */
int n5_dmp_steps(struct inv_mpu6050_state *st, u32 *steps)
{
	u8 *b __free(kfree) = kmalloc(4, GFP_KERNEL);
	int ret;

	if (!b)
		return -ENOMEM;
	ret = n5_dmp_xfer(st, N5_MEM_STEPS, b, 4, false);
	if (!ret)
		*steps = get_unaligned_be32(b);
	return ret;
}

/* called with st->lock held, the chip on and sampling at 200 Hz */
int n5_dmp_start(struct inv_mpu6050_state *st)
{
	struct device *dev = regmap_get_device(st->map);
	u8 *b __free(kfree) = NULL;
	int ret, i;

	if (!st->n5_dmp_fw) {
		ret = request_firmware(&st->n5_dmp_fw, N5_DMP_FW, dev);
		if (ret)
			return ret;
	}
	if (st->n5_dmp_fw->size != N5_DMP_SIZE || crc32(0, st->n5_dmp_fw->data, N5_DMP_SIZE) != N5_DMP_CRC) {
		dev_err(dev, "%s is not the program of this chip\n", N5_DMP_FW);
		release_firmware(st->n5_dmp_fw);
		st->n5_dmp_fw = NULL;
		return -EINVAL;
	}

	b = kmemdup(st->n5_dmp_fw->data, N5_DMP_SIZE, GFP_KERNEL);
	if (!b)
		return -ENOMEM;
	ret = regmap_write(st->map, st->reg->user_ctrl, st->chip_config.user_ctrl & ~INV_MPU6050_BIT_DMP_EN);
	if (!ret)
		ret = n5_dmp_xfer(st, N5_DMP_LOAD_START, b + N5_DMP_LOAD_START, N5_DMP_SIZE - N5_DMP_LOAD_START, true);
	if (!ret)
		ret = n5_dmp_xfer(st, N5_DMP_LOAD_START, b + N5_DMP_LOAD_START, N5_DMP_SIZE - N5_DMP_LOAD_START, false);
	if (ret)
		return ret;
	if (memcmp(b + N5_DMP_LOAD_START, st->n5_dmp_fw->data + N5_DMP_LOAD_START, N5_DMP_SIZE - N5_DMP_LOAD_START)) {
		dev_err(dev, "the program of the motion processor was not stored\n");
		return -EIO;
	}

	ret = regmap_write(st->map, N5_REG_PROGRAM_START, N5_DMP_PROGRAM_START >> 8);
	if (!ret)
		ret = regmap_write(st->map, N5_REG_PROGRAM_START + 1, N5_DMP_PROGRAM_START & 0xff);
	for (i = 0; !ret && i < ARRAY_SIZE(n5_dmp_setup); i++) {
		memcpy(b, n5_dmp_setup[i].val, n5_dmp_setup[i].len);
		ret = n5_dmp_xfer(st, n5_dmp_setup[i].addr, b, n5_dmp_setup[i].len, true);
	}
	if (!ret)
		ret = n5_dmp_scale(st);
	if (!ret)
		ret = regmap_write(st->map, st->reg->user_ctrl,
				   (st->chip_config.user_ctrl & ~INV_MPU6050_BIT_DMP_EN) | INV_MPU6050_BIT_DMP_RST);
	if (ret)
		return ret;
	usleep_range(5000, 6000);
	st->chip_config.user_ctrl |= INV_MPU6050_BIT_DMP_EN;
	ret = regmap_write(st->map, st->reg->user_ctrl, st->chip_config.user_ctrl);
	if (!ret)
		ret = regmap_update_bits(st->map, st->reg->int_enable, INV_MPU6050_BIT_DMP_INT_EN,
					 INV_MPU6050_BIT_DMP_INT_EN);
	return ret;
}

/* called with st->lock held, the chip on */
void n5_dmp_stop(struct inv_mpu6050_state *st)
{
	regmap_update_bits(st->map, st->reg->int_enable, INV_MPU6050_BIT_DMP_INT_EN, 0);
	st->chip_config.user_ctrl &= ~INV_MPU6050_BIT_DMP_EN;
	regmap_write(st->map, st->reg->user_ctrl, st->chip_config.user_ctrl);
}

/* whoever waits (poll) on in_steps_input reads the new number; the event channel has one reader, for wake on motion */
void n5_steps_event(struct iio_dev *indio_dev)
{
	sysfs_notify(&indio_dev->dev.kobj, NULL, "in_steps_input");
}

MODULE_FIRMWARE(N5_DMP_FW);

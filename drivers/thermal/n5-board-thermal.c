// SPDX-License-Identifier: GPL-2.0-only
/*
 * Nexus 5 board temperature: the 100k thermistor next to the crystal (XO_THERM with the
 * 100k pull-up of the PM8941 converter), the sensor the original thermal service uses.
 *
 * The zone on top of it only slows the CPU further than the chip sensors already do, so a
 * reading that cannot be true must never hold the CPU down: the last good value is kept for
 * two more readings, after that the zone is told "cool" until the sensor makes sense again.
 */
#include <linux/iio/consumer.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/thermal.h>

#define N5_BOARD_MIN	(-30000)
#define N5_BOARD_MAX	90000	/* the chip limits act long before the board gets here */
#define N5_BOARD_COOL	25000
#define N5_BOARD_KEEP	2

struct n5_board {
	struct device *dev;
	struct iio_channel *chan;
	int last;
	int bad;
};

/* For checking the steps by hand: millidegrees instead of the sensor, 1 = failed reading, 0 = off */
static int test_temp;
module_param(test_temp, int, 0600);

static int n5_board_get_temp(struct thermal_zone_device *tz, int *temp)
{
	struct n5_board *b = thermal_zone_device_priv(tz);
	int test = READ_ONCE(test_temp);
	int val = 0, ret;

	if (test == 1) {
		ret = -EIO;
	} else if (test) {
		val = test;
		ret = 0;
	} else {
		ret = iio_read_channel_processed(b->chan, &val);
	}

	if (ret >= 0 && val >= N5_BOARD_MIN && val <= N5_BOARD_MAX) {
		if (b->bad > N5_BOARD_KEEP)
			dev_info(b->dev, "board sensor is back: %d\n", val);
		b->bad = 0;
		b->last = val;
	} else if (b->bad <= N5_BOARD_KEEP && ++b->bad > N5_BOARD_KEEP) {
		dev_warn(b->dev, "board sensor gives no usable value (%d, %d), its limits are off\n",
			 ret, val);
		b->last = N5_BOARD_COOL;
	}

	*temp = b->last;
	return 0;
}

static const struct thermal_zone_device_ops n5_board_ops = {
	.get_temp = n5_board_get_temp,
};

static int n5_board_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct thermal_zone_device *tz;
	struct n5_board *b;

	b = devm_kzalloc(dev, sizeof(*b), GFP_KERNEL);
	if (!b)
		return -ENOMEM;

	b->dev = dev;
	b->last = N5_BOARD_COOL;
	b->chan = devm_iio_channel_get(dev, NULL);
	if (IS_ERR(b->chan))
		return dev_err_probe(dev, PTR_ERR(b->chan), "no converter channel\n");

	tz = devm_thermal_of_zone_register(dev, 0, b, &n5_board_ops);
	if (IS_ERR(tz))
		return dev_err_probe(dev, PTR_ERR(tz), "no thermal zone\n");

	return 0;
}

static const struct of_device_id n5_board_match[] = {
	{ .compatible = "lge,hammerhead-board-thermal" },
	{ }
};
MODULE_DEVICE_TABLE(of, n5_board_match);

static struct platform_driver n5_board_driver = {
	.probe = n5_board_probe,
	.driver = {
		.name = "n5-board-thermal",
		.of_match_table = n5_board_match,
	},
};
module_platform_driver(n5_board_driver);

MODULE_DESCRIPTION("Nexus 5 board temperature");
MODULE_LICENSE("GPL");

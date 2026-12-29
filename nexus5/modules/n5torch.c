// SPDX-License-Identifier: GPL-2.0-only
/*
 * n5torch: the camera LED of the Nexus 5 as a torch (PM8941 flash peripheral at 0xd300, second SPMI id).
 * Register values as the stock kernel (leds-qpnp.c, torch mode) writes them, read back from a stock phone:
 * on: 5 V boost, max current 0x0f, both LED currents, unlock 0xa5 -> torch 0x00, module 0x80, strobe 0xc0;
 * off: module 0, strobe 0, unlock -> torch 0x03, boost off. Torch mode only: 200 mA at most, no flash pulse.
 */
#include <linux/module.h>
#include <linux/leds.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/regmap.h>
#include <linux/regulator/consumer.h>

#define BASE		0xd300
#define MAX_CURR	(BASE + 0x41)
#define LED0_CURR	(BASE + 0x42)
#define LED1_CURR	(BASE + 0x43)
#define ENABLE		(BASE + 0x46)
#define STROBE		(BASE + 0x47)
#define UNLOCK		(BASE + 0xd0)
#define TORCH		(BASE + 0xe4)
#define MAX_MA		200
#define TORCH_LEVELS	0x0f

static struct regmap *map;
static struct regulator *boost;
static struct platform_device *pdev_ref;
static bool lit;
static DEFINE_MUTEX(lock);

static int n5torch_set(struct led_classdev *c, enum led_brightness b)
{
	int ret = 0;
	unsigned int lvl = b * TORCH_LEVELS / MAX_MA;

	mutex_lock(&lock);
	if (b && !lvl)
		lvl = 1;
	if (lvl) {
		if (!lit) {
			ret = regulator_enable(boost);
			if (ret)
				goto out;
			lit = true;
		}
		regmap_write(map, UNLOCK, 0xa5);
		regmap_write(map, TORCH, 0x00);
		regmap_write(map, LED0_CURR, lvl);
		regmap_write(map, LED1_CURR, lvl);
		regmap_write(map, MAX_CURR, TORCH_LEVELS);
		regmap_write(map, ENABLE, 0x80);
		ret = regmap_write(map, STROBE, 0xc0);
	} else if (lit) {
		regmap_write(map, ENABLE, 0x00);
		regmap_write(map, STROBE, 0x00);
		regmap_write(map, UNLOCK, 0xa5);
		regmap_write(map, TORCH, 0x03);
		regulator_disable(boost);
		lit = false;
	}
out:
	mutex_unlock(&lock);
	return ret;
}

static struct led_classdev cdev = {
	.name = "led:flash_torch",
	.max_brightness = MAX_MA,
	.brightness_set_blocking = n5torch_set,
	.flags = LED_CORE_SUSPENDRESUME,
};

static int __init n5torch_init(void)
{
	struct device_node *np = of_find_compatible_node(NULL, NULL, "qcom,pm8941-regulators");
	unsigned int sub = 0;
	int ret;

	if (!np)
		return -ENODEV;
	pdev_ref = of_find_device_by_node(np);
	of_node_put(np);
	if (!pdev_ref)
		return -EPROBE_DEFER;
	map = dev_get_regmap(pdev_ref->dev.parent, NULL);
	if (!map || regmap_read(map, BASE + 0x04, &sub) || sub != 0x18) {
		pr_err("n5torch: no flash peripheral (type %#x)\n", sub);
		ret = -ENODEV;
		goto put;
	}
	boost = regulator_get(NULL, "s4");
	if (IS_ERR(boost)) {
		ret = PTR_ERR(boost);
		pr_err("n5torch: no 5 V boost: %d\n", ret);
		goto put;
	}
	ret = led_classdev_register(NULL, &cdev);
	if (ret) {
		regulator_put(boost);
		goto put;
	}
	pr_info("n5torch: ready, up to %d mA\n", MAX_MA);
	return 0;
put:
	put_device(&pdev_ref->dev);
	return ret;
}

static void __exit n5torch_exit(void)
{
	led_classdev_unregister(&cdev);
	n5torch_set(&cdev, 0);
	regulator_put(boost);
	put_device(&pdev_ref->dev);
}

module_init(n5torch_init);
module_exit(n5torch_exit);
MODULE_DESCRIPTION("Nexus 5 camera LED as a torch");
MODULE_LICENSE("GPL");

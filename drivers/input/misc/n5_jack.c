// SPDX-License-Identifier: GPL-2.0-only
/*
 * Headset jack of the Nexus 5 (Maxim MAX1462x): detect line (low = plugged), key line (with the
 * microphone bias on: high = 4-pole headset, low = 3-pole headphones or the button pressed), bias enable.
 * Reports the two jack switches and the headset button as KEY_MEDIA.
 */
#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/platform_device.h>

struct n5_jack {
	struct input_dev *in;
	struct gpio_desc *detect, *key;
	struct mutex lock;
	bool plugged, mic;
};

static irqreturn_t n5_jack_detect(int irq, void *d)
{
	struct n5_jack *j = d;
	bool plugged;

	mutex_lock(&j->lock);
	msleep(60);	/* contacts; the type needs at least 40 ms */
	plugged = gpiod_get_value_cansleep(j->detect);
	if (plugged != j->plugged) {
		j->plugged = plugged;
		j->mic = plugged && gpiod_get_value_cansleep(j->key);
		input_report_key(j->in, KEY_MEDIA, 0);
		input_report_switch(j->in, SW_HEADPHONE_INSERT, j->plugged);
		input_report_switch(j->in, SW_MICROPHONE_INSERT, j->mic);
		input_sync(j->in);
		dev_info(j->in->dev.parent, "%s\n", !plugged ? "unplugged" : j->mic ? "headset" : "headphones");
	}
	mutex_unlock(&j->lock);
	return IRQ_HANDLED;
}

static irqreturn_t n5_jack_key(int irq, void *d)
{
	struct n5_jack *j = d;
	bool down;

	mutex_lock(&j->lock);
	if (j->mic) {
		msleep(50);	/* pulling the plug also moves this line */
		down = !gpiod_get_value_cansleep(j->key);
		if (!down || gpiod_get_value_cansleep(j->detect)) {
			input_report_key(j->in, KEY_MEDIA, down);
			input_sync(j->in);
		}
	}
	mutex_unlock(&j->lock);
	return IRQ_HANDLED;
}

static int n5_jack_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct gpio_desc *bias;
	struct n5_jack *j;
	int irq, ret;

	j = devm_kzalloc(dev, sizeof(*j), GFP_KERNEL);
	if (!j)
		return -ENOMEM;
	mutex_init(&j->lock);
	bias = devm_gpiod_get(dev, "mic-enable", GPIOD_OUT_HIGH);
	if (IS_ERR(bias))
		return dev_err_probe(dev, PTR_ERR(bias), "mic-enable\n");
	j->detect = devm_gpiod_get(dev, "detect", GPIOD_IN);
	if (IS_ERR(j->detect))
		return dev_err_probe(dev, PTR_ERR(j->detect), "detect\n");
	j->key = devm_gpiod_get(dev, "key", GPIOD_IN);
	if (IS_ERR(j->key))
		return dev_err_probe(dev, PTR_ERR(j->key), "key\n");

	j->in = devm_input_allocate_device(dev);
	if (!j->in)
		return -ENOMEM;
	j->in->name = "n5-headset";
	j->in->id.bustype = BUS_HOST;
	input_set_capability(j->in, EV_SW, SW_HEADPHONE_INSERT);
	input_set_capability(j->in, EV_SW, SW_MICROPHONE_INSERT);
	input_set_capability(j->in, EV_KEY, KEY_MEDIA);
	ret = input_register_device(j->in);
	if (ret)
		return ret;

	irq = gpiod_to_irq(j->detect);
	if (irq < 0)
		return irq;
	ret = devm_request_threaded_irq(dev, irq, NULL, n5_jack_detect,
					IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING | IRQF_ONESHOT, "n5_jack", j);
	if (ret)
		return ret;
	irq = gpiod_to_irq(j->key);
	if (irq < 0)
		return irq;
	ret = devm_request_threaded_irq(dev, irq, NULL, n5_jack_key,
					IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING | IRQF_ONESHOT, "n5_jack_key", j);
	if (ret)
		return ret;
	n5_jack_detect(0, j);	/* plugged in before boot */
	return 0;
}

static const struct of_device_id n5_jack_of[] = {
	{ .compatible = "lge,hammerhead-headset" },
	{ }
};
MODULE_DEVICE_TABLE(of, n5_jack_of);

static struct platform_driver n5_jack_driver = {
	.probe = n5_jack_probe,
	.driver = { .name = "n5_jack", .of_match_table = n5_jack_of },
};
module_platform_driver(n5_jack_driver);
MODULE_DESCRIPTION("LG Nexus 5 headset jack");
MODULE_LICENSE("GPL");

// SPDX-License-Identifier: GPL-2.0-only
/*
 * n5usbstate: /sys/class/android_usb/android0/state as Android's UsbDeviceManager expects it from Android kernels
 * (CONFIG_USB_CONFIGFS_UEVENT is not in mainline). A writer (vendor/bin/n5usb, which follows the UDC state)
 * writes DISCONNECTED, CONNECTED or CONFIGURED; each change goes out as a uevent USB_STATE=... from
 * /devices/virtual/android_usb/android0, and reads give the last value.
 * f_midi/alsa: card and device number of the MIDI gadget, "-1 -1" without one, as f_midi.c of Android kernels gives it.
 */
#include <linux/module.h>
#include <linux/device.h>
#include <linux/string.h>
#include <linux/mutex.h>
#include <linux/kdev_t.h>
#include <sound/core.h>

static const struct class android_usb = { .name = "android_usb" };
static struct device *dev;
static char state[16] = "DISCONNECTED";
static DEFINE_MUTEX(lock);

static ssize_t state_show(struct device *d, struct device_attribute *a, char *buf)
{
	ssize_t n;

	mutex_lock(&lock);
	n = sysfs_emit(buf, "%s\n", state);
	mutex_unlock(&lock);
	return n;
}

static ssize_t state_store(struct device *d, struct device_attribute *a, const char *buf, size_t len)
{
	char v[16], env[32];
	char *envp[] = { env, NULL };

	strscpy(v, buf, sizeof(v));
	strim(v);
	if (strcmp(v, "DISCONNECTED") && strcmp(v, "CONNECTED") && strcmp(v, "CONFIGURED"))
		return -EINVAL;
	mutex_lock(&lock);
	strscpy(state, v, sizeof(state));
	mutex_unlock(&lock);
	snprintf(env, sizeof(env), "USB_STATE=%s", v);
	kobject_uevent_env(&dev->kobj, KOBJ_CHANGE, envp);
	return len;
}
static DEVICE_ATTR_RW(state);

static ssize_t alsa_show(struct device *d, struct device_attribute *a, char *buf)
{
	int i, found = -1;

	for (i = 0; i < SNDRV_CARDS && found < 0; i++) {
		struct snd_card *card = snd_card_ref(i);

		if (!card)
			continue;
		if (!strcmp(card->driver, "MIDI Gadget"))
			found = i;
		snd_card_unref(card);
	}
	return sysfs_emit(buf, "%d %d\n", found, found < 0 ? -1 : 0);
}
static DEVICE_ATTR_RO(alsa);

static struct attribute *midi_attrs[] = { &dev_attr_alsa.attr, NULL };
static const struct attribute_group midi_group = { .name = "f_midi", .attrs = midi_attrs };

static int __init n5usbstate_init(void)
{
	int ret = class_register(&android_usb);

	if (ret)
		return ret;
	dev = device_create(&android_usb, NULL, MKDEV(0, 0), NULL, "android0");
	if (IS_ERR(dev)) {
		class_unregister(&android_usb);
		return PTR_ERR(dev);
	}
	ret = device_create_file(dev, &dev_attr_state);
	if (!ret)
		ret = sysfs_create_group(&dev->kobj, &midi_group);
	if (ret) {
		device_destroy(&android_usb, MKDEV(0, 0));
		class_unregister(&android_usb);
	}
	return ret;
}

static void __exit n5usbstate_exit(void)
{
	sysfs_remove_group(&dev->kobj, &midi_group);
	device_remove_file(dev, &dev_attr_state);
	device_destroy(&android_usb, MKDEV(0, 0));
	class_unregister(&android_usb);
}

module_init(n5usbstate_init);
module_exit(n5usbstate_exit);
MODULE_DESCRIPTION("Android USB state uevents for the Nexus 5 on mainline");
MODULE_LICENSE("GPL");

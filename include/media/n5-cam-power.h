/* SPDX-License-Identifier: GPL-2.0 */
#ifndef __MEDIA_N5_CAM_POWER_H
#define __MEDIA_N5_CAM_POWER_H

struct device;

/*
 * The power of the rear camera module of the Nexus 5 (imx179.ko), shared by the sensor, the lens driver,
 * the EEPROM and the stabiliser. It is not a regulator: switching it needs regulator calls of its own, and those
 * from inside a regulator's enable or disable wait for regulator_list_mutex while the regulator's own lock is held.
 * Another user of the same regulator holds the first and waits for the second: neither ever goes on.
 */
int n5_cam_power_get(struct device *dev);	/* -EPROBE_DEFER until the power device is there */
void n5_cam_power_put(struct device *dev);
bool n5_cam_power_is_on(void);

#endif

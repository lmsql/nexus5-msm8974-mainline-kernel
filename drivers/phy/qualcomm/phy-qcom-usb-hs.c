// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2016 Linaro Ltd
 */
#include <linux/module.h>
#include <linux/ulpi/driver.h>
#include <linux/ulpi/regs.h>
#include <linux/clk.h>
#include <linux/regulator/consumer.h>
#include <linux/of.h>
#include <linux/phy/phy.h>
#include <linux/reset.h>
#include <linux/extcon.h>
#include <linux/notifier.h>
#include <linux/delay.h>
#include <linux/power_supply.h>

#define ULPI_PWR_CLK_MNG_REG		0x88
# define ULPI_PWR_OTG_COMP_DISABLE	BIT(0)

#define ULPI_MISC_A			0x96
# define ULPI_MISC_A_VBUSVLDEXTSEL	BIT(1)
# define ULPI_MISC_A_VBUSVLDEXT		BIT(0)


/* Charger detection block of the SNPS 28nm PHY: plain, set, clear */
#define ULPI_CHG_CTRL_SET		0x85
#define ULPI_CHG_CTRL_CLR		0x86
#define ULPI_CHG_STATUS			0x87
# define ULPI_CHG_VDAT_DET		BIT(0)
# define ULPI_CHG_DCD_OUT		BIT(1)

struct ulpi_seq {
	u8 addr;
	u8 val;
};

struct qcom_usb_hs_phy {
	struct ulpi *ulpi;
	struct phy *phy;
	struct clk *ref_clk;
	struct clk *sleep_clk;
	struct regulator *v1p8;
	struct regulator *v3p3;
	struct reset_control *reset;
	struct extcon_dev *vbus_edev;
	struct notifier_block vbus_notify;
	struct power_supply *port;
	enum power_supply_usb_type port_type;
	int port_ua;	/* 0: nothing connected, or not known yet */
	struct ulpi_seq init_seq[];
};

static int qcom_usb_hs_phy_set_mode(struct phy *phy,
				    enum phy_mode mode, int submode)
{
	struct qcom_usb_hs_phy *uphy = phy_get_drvdata(phy);
	u8 addr;
	int ret;

	if (!uphy->vbus_edev) {
		u8 val = 0;

		switch (mode) {
		case PHY_MODE_USB_OTG:
		case PHY_MODE_USB_HOST:
			val |= ULPI_INT_IDGRD;
			fallthrough;
		case PHY_MODE_USB_DEVICE:
			val |= ULPI_INT_SESS_VALID;
			break;
		default:
			break;
		}

		ret = ulpi_write(uphy->ulpi, ULPI_USB_INT_EN_RISE, val);
		if (ret)
			return ret;
		ret = ulpi_write(uphy->ulpi, ULPI_USB_INT_EN_FALL, val);
	} else {
		switch (mode) {
		case PHY_MODE_USB_OTG:
		case PHY_MODE_USB_DEVICE:
			addr = ULPI_SET(ULPI_MISC_A);
			break;
		case PHY_MODE_USB_HOST:
			addr = ULPI_CLR(ULPI_MISC_A);
			break;
		default:
			return -EINVAL;
		}

		ret = ulpi_write(uphy->ulpi, ULPI_SET(ULPI_PWR_CLK_MNG_REG),
				 ULPI_PWR_OTG_COMP_DISABLE);
		if (ret)
			return ret;
		ret = ulpi_write(uphy->ulpi, addr, ULPI_MISC_A_VBUSVLDEXTSEL);
	}

	return ret;
}

static int
qcom_usb_hs_phy_vbus_notifier(struct notifier_block *nb, unsigned long event,
			      void *ptr)
{
	struct qcom_usb_hs_phy *uphy;
	u8 addr;

	uphy = container_of(nb, struct qcom_usb_hs_phy, vbus_notify);

	if (event)
		addr = ULPI_SET(ULPI_MISC_A);
	else
		addr = ULPI_CLR(ULPI_MISC_A);

	return ulpi_write(uphy->ulpi, addr, ULPI_MISC_A_VBUSVLDEXT);
}

static int qcom_usb_hs_phy_power_on(struct phy *phy)
{
	struct qcom_usb_hs_phy *uphy = phy_get_drvdata(phy);
	struct ulpi *ulpi = uphy->ulpi;
	const struct ulpi_seq *seq;
	int ret, state;

	ret = clk_prepare_enable(uphy->ref_clk);
	if (ret)
		return ret;

	ret = clk_prepare_enable(uphy->sleep_clk);
	if (ret)
		goto err_sleep;

	ret = regulator_set_load(uphy->v1p8, 50000);
	if (ret < 0)
		goto err_1p8;

	ret = regulator_enable(uphy->v1p8);
	if (ret)
		goto err_1p8;

	ret = regulator_set_voltage_triplet(uphy->v3p3, 3050000, 3300000,
					    3300000);
	if (ret)
		goto err_3p3;

	ret = regulator_set_load(uphy->v3p3, 50000);
	if (ret < 0)
		goto err_3p3;

	ret = regulator_enable(uphy->v3p3);
	if (ret)
		goto err_3p3;

	for (seq = uphy->init_seq; seq->addr; seq++) {
		ret = ulpi_write(ulpi, ULPI_EXT_VENDOR_SPECIFIC + seq->addr,
				 seq->val);
		if (ret)
			goto err_ulpi;
	}

	if (uphy->reset) {
		ret = reset_control_reset(uphy->reset);
		if (ret)
			goto err_ulpi;
	}

	if (uphy->vbus_edev) {
		state = extcon_get_state(uphy->vbus_edev, EXTCON_USB);
		/* setup initial state */
		qcom_usb_hs_phy_vbus_notifier(&uphy->vbus_notify, state,
					      uphy->vbus_edev);
		ret = extcon_register_notifier(uphy->vbus_edev, EXTCON_USB,
					       &uphy->vbus_notify);
		if (ret)
			goto err_ulpi;
	}

	return 0;
err_ulpi:
	regulator_disable(uphy->v3p3);
err_3p3:
	regulator_disable(uphy->v1p8);
err_1p8:
	clk_disable_unprepare(uphy->sleep_clk);
err_sleep:
	clk_disable_unprepare(uphy->ref_clk);
	return ret;
}

static int qcom_usb_hs_phy_power_off(struct phy *phy)
{
	struct qcom_usb_hs_phy *uphy = phy_get_drvdata(phy);

	if (uphy->vbus_edev)
		extcon_unregister_notifier(uphy->vbus_edev, EXTCON_USB,
					   &uphy->vbus_notify);
	regulator_disable(uphy->v3p3);
	regulator_disable(uphy->v1p8);
	clk_disable_unprepare(uphy->sleep_clk);
	clk_disable_unprepare(uphy->ref_clk);

	return 0;
}

static int qcom_usb_hs_phy_chg_block(struct qcom_usb_hs_phy *uphy, bool on)
{
	struct ulpi *ulpi = uphy->ulpi;
	int ret, func;

	func = ulpi_read(ulpi, ULPI_FUNC_CTRL);
	if (func < 0)
		return func;
	func &= ~ULPI_FUNC_CTRL_OPMODE_MASK;
	if (on) {
		ret = ulpi_write(ulpi, ULPI_FUNC_CTRL,
				 func | ULPI_FUNC_CTRL_OPMODE_NONDRIVING);
		if (!ret)
			ret = ulpi_write(ulpi, ULPI_CLR(ULPI_OTG_CTRL),
					 ULPI_OTG_CTRL_DP_PULLDOWN |
					 ULPI_OTG_CTRL_DM_PULLDOWN);
		if (!ret)
			ret = ulpi_write(ulpi, ULPI_CHG_CTRL_CLR, 0x1f);
	} else {
		ret = ulpi_write(ulpi, ULPI_CHG_CTRL_CLR, 0x3f);
	}
	/* clear the interrupts of the block and mask them */
	if (!ret)
		ret = ulpi_write(ulpi, 0x92, 0x1f);
	if (!ret)
		ret = ulpi_write(ulpi, 0x95, 0x1f);
	if (!on) {
		int err = ulpi_write(ulpi, ULPI_SET(ULPI_OTG_CTRL),
				     ULPI_OTG_CTRL_DP_PULLDOWN |
				     ULPI_OTG_CTRL_DM_PULLDOWN);

		if (!err)
			err = ulpi_write(ulpi, ULPI_FUNC_CTRL,
					 func | ULPI_FUNC_CTRL_OPMODE_NORMAL);
		ret = ret ?: err;
	}
	udelay(100);

	return ret;
}

/* Battery Charging 1.2, in the order and with the times of the vendor kernel */
static int qcom_usb_hs_phy_chg_detect(struct qcom_usb_hs_phy *uphy)
{
	struct ulpi *ulpi = uphy->ulpi;
	int ret, i;

	/* data contact: wait until the data pins touch, 750 ms at most */
	ret = ulpi_write(ulpi, ULPI_CHG_CTRL_SET, 0x10);
	if (ret)
		return ret;
	for (i = 0; i < 15; i++) {
		msleep(50);
		ret = ulpi_read(ulpi, ULPI_CHG_STATUS);
		if (ret < 0)
			return ret;
		if (ret & ULPI_CHG_DCD_OUT)
			break;
	}
	ret = ulpi_write(ulpi, ULPI_CHG_CTRL_CLR, 0x10);
	if (ret)
		return ret;

	/* a charger with its own levels on the data lines */
	ret = ulpi_read(ulpi, ULPI_DEBUG);
	if (ret < 0)
		return ret;
	if (ret & (ULPI_DEBUG_LINESTATE0 | ULPI_DEBUG_LINESTATE1)) {
		uphy->port_type = POWER_SUPPLY_USB_TYPE_APPLE_BRICK_ID;
		uphy->port_ua = 1500000;
		return 0;
	}

	/* primary: a computer does not answer with a voltage on DM */
	ret = ulpi_write(ulpi, ULPI_CHG_CTRL_SET, 0x2);
	if (!ret)
		ret = ulpi_write(ulpi, ULPI_CHG_CTRL_SET, 0x1);
	if (ret)
		return ret;
	msleep(50);
	ret = ulpi_read(ulpi, ULPI_CHG_STATUS);
	if (ret < 0)
		return ret;
	if (!(ret & ULPI_CHG_VDAT_DET)) {
		uphy->port_type = POWER_SUPPLY_USB_TYPE_SDP;
		uphy->port_ua = 500000;
		return 0;
	}
	ret = ulpi_write(ulpi, ULPI_CHG_CTRL_CLR, 0x3);
	if (ret)
		return ret;
	msleep(20);

	/* secondary: only a wall charger has its data lines shorted */
	ret = ulpi_write(ulpi, ULPI_CHG_CTRL_SET, 0x8);
	if (!ret)
		ret = ulpi_write(ulpi, ULPI_CHG_CTRL_SET, 0x2);
	if (!ret)
		ret = ulpi_write(ulpi, ULPI_CHG_CTRL_SET, 0x1);
	if (ret)
		return ret;
	msleep(50);
	ret = ulpi_read(ulpi, ULPI_CHG_STATUS);
	if (ret < 0)
		return ret;
	uphy->port_type = ret & ULPI_CHG_VDAT_DET ? POWER_SUPPLY_USB_TYPE_DCP :
						    POWER_SUPPLY_USB_TYPE_CDP;
	uphy->port_ua = 1500000;

	return 0;
}

/*
 * port 0: the PHY has power, the pull-up is still off, the only time to look.
 * port 1: a host has configured us. No wall charger does that, so an answer
 * that says so is wrong or belongs to the last cable: a computer's 500 mA.
 */
static int qcom_usb_hs_phy_connect(struct phy *phy, int port)
{
	struct qcom_usb_hs_phy *uphy = phy_get_drvdata(phy);
	int ret, err;

	if (!uphy->port)
		return 0;
	if (port == 1) {
		if (!uphy->port_ua ||
		    uphy->port_type == POWER_SUPPLY_USB_TYPE_SDP ||
		    uphy->port_type == POWER_SUPPLY_USB_TYPE_CDP)
			return 0;
		uphy->port_type = POWER_SUPPLY_USB_TYPE_SDP;
		uphy->port_ua = 500000;
		dev_info(&uphy->ulpi->dev, "a host talks to us: computer, 500 mA\n");
		power_supply_changed(uphy->port);
		return 0;
	}
	if (uphy->port_ua)
		return 0;

	ret = qcom_usb_hs_phy_chg_block(uphy, true);
	if (!ret)
		ret = qcom_usb_hs_phy_chg_detect(uphy);
	err = qcom_usb_hs_phy_chg_block(uphy, false);
	if (ret || err) {
		dev_warn(&uphy->ulpi->dev, "charger detection failed: %d %d\n",
			 ret, err);
		uphy->port_type = POWER_SUPPLY_USB_TYPE_UNKNOWN;
		uphy->port_ua = 500000;
	}
	dev_info(&uphy->ulpi->dev, "%s, %d mA\n",
		 uphy->port_type == POWER_SUPPLY_USB_TYPE_SDP ? "computer" :
		 uphy->port_type == POWER_SUPPLY_USB_TYPE_CDP ? "charging port" :
		 uphy->port_type == POWER_SUPPLY_USB_TYPE_DCP ? "wall charger" :
		 uphy->port_type == POWER_SUPPLY_USB_TYPE_UNKNOWN ? "unknown port" :
		 "charger with its own levels", uphy->port_ua / 1000);
	power_supply_changed(uphy->port);

	return 0;
}

static int qcom_usb_hs_phy_disconnect(struct phy *phy, int port)
{
	struct qcom_usb_hs_phy *uphy = phy_get_drvdata(phy);

	if (!uphy->port || !uphy->port_ua)
		return 0;
	uphy->port_ua = 0;
	uphy->port_type = POWER_SUPPLY_USB_TYPE_UNKNOWN;
	power_supply_changed(uphy->port);

	return 0;
}

static int qcom_usb_hs_port_get(struct power_supply *psy,
				enum power_supply_property psp,
				union power_supply_propval *val)
{
	struct qcom_usb_hs_phy *uphy = power_supply_get_drvdata(psy);

	switch (psp) {
	case POWER_SUPPLY_PROP_ONLINE:
		val->intval = !!uphy->port_ua;
		return 0;
	case POWER_SUPPLY_PROP_USB_TYPE:
		val->intval = uphy->port_type;
		return 0;
	case POWER_SUPPLY_PROP_CURRENT_MAX:
		val->intval = uphy->port_ua;
		return 0;
	default:
		return -EINVAL;
	}
}

static enum power_supply_property qcom_usb_hs_port_props[] = {
	POWER_SUPPLY_PROP_ONLINE,
	POWER_SUPPLY_PROP_USB_TYPE,
	POWER_SUPPLY_PROP_CURRENT_MAX,
};

static const struct power_supply_desc qcom_usb_hs_port_desc = {
	.name = "usb-port",
	.type = POWER_SUPPLY_TYPE_USB,
	.usb_types = BIT(POWER_SUPPLY_USB_TYPE_UNKNOWN) |
		     BIT(POWER_SUPPLY_USB_TYPE_SDP) |
		     BIT(POWER_SUPPLY_USB_TYPE_CDP) |
		     BIT(POWER_SUPPLY_USB_TYPE_DCP) |
		     BIT(POWER_SUPPLY_USB_TYPE_APPLE_BRICK_ID),
	.properties = qcom_usb_hs_port_props,
	.num_properties = ARRAY_SIZE(qcom_usb_hs_port_props),
	.get_property = qcom_usb_hs_port_get,
};

static char *qcom_usb_hs_port_supplied_to[] = { "bq24190-charger" };

static const struct phy_ops qcom_usb_hs_phy_ops = {
	.connect = qcom_usb_hs_phy_connect,
	.disconnect = qcom_usb_hs_phy_disconnect,
	.power_on = qcom_usb_hs_phy_power_on,
	.power_off = qcom_usb_hs_phy_power_off,
	.set_mode = qcom_usb_hs_phy_set_mode,
	.owner = THIS_MODULE,
};

static int qcom_usb_hs_phy_probe(struct ulpi *ulpi)
{
	struct qcom_usb_hs_phy *uphy;
	struct phy_provider *p;
	struct clk *clk;
	struct regulator *reg;
	struct reset_control *reset;
	int size;
	int ret;

	size = of_property_count_u8_elems(ulpi->dev.of_node, "qcom,init-seq");
	if (size < 0)
		size = 0;

	uphy = devm_kzalloc(&ulpi->dev, struct_size(uphy, init_seq, (size / 2) + 1), GFP_KERNEL);
	if (!uphy)
		return -ENOMEM;
	ulpi_set_drvdata(ulpi, uphy);
	uphy->ulpi = ulpi;

	ret = of_property_read_u8_array(ulpi->dev.of_node, "qcom,init-seq",
					(u8 *)uphy->init_seq, size);
	if (ret && size)
		return ret;
	/* NUL terminate */
	uphy->init_seq[size / 2].addr = uphy->init_seq[size / 2].val = 0;

	uphy->ref_clk = clk = devm_clk_get(&ulpi->dev, "ref");
	if (IS_ERR(clk))
		return PTR_ERR(clk);

	uphy->sleep_clk = clk = devm_clk_get(&ulpi->dev, "sleep");
	if (IS_ERR(clk))
		return PTR_ERR(clk);

	uphy->v1p8 = reg = devm_regulator_get(&ulpi->dev, "v1p8");
	if (IS_ERR(reg))
		return PTR_ERR(reg);

	uphy->v3p3 = reg = devm_regulator_get(&ulpi->dev, "v3p3");
	if (IS_ERR(reg))
		return PTR_ERR(reg);

	uphy->reset = reset = devm_reset_control_get(&ulpi->dev, "por");
	if (IS_ERR(reset)) {
		if (PTR_ERR(reset) == -EPROBE_DEFER)
			return PTR_ERR(reset);
		uphy->reset = NULL;
	}

	uphy->phy = devm_phy_create(&ulpi->dev, ulpi->dev.of_node,
				    &qcom_usb_hs_phy_ops);
	if (IS_ERR(uphy->phy))
		return PTR_ERR(uphy->phy);

	uphy->vbus_edev = extcon_get_edev_by_phandle(&ulpi->dev, 0);
	if (IS_ERR(uphy->vbus_edev)) {
		if (PTR_ERR(uphy->vbus_edev) != -ENODEV)
			return PTR_ERR(uphy->vbus_edev);
		uphy->vbus_edev = NULL;
	}

	uphy->vbus_notify.notifier_call = qcom_usb_hs_phy_vbus_notifier;
	phy_set_drvdata(uphy->phy, uphy);

	if (of_property_read_bool(ulpi->dev.of_node, "qcom,charger-detection")) {
		struct power_supply_config cfg = {
			.drv_data = uphy,
			.supplied_to = qcom_usb_hs_port_supplied_to,
			.num_supplicants = ARRAY_SIZE(qcom_usb_hs_port_supplied_to),
			.no_wakeup_source = true,
		};

		uphy->port = devm_power_supply_register(&ulpi->dev,
							&qcom_usb_hs_port_desc,
							&cfg);
		if (IS_ERR(uphy->port))
			return PTR_ERR(uphy->port);
	}

	p = devm_of_phy_provider_register(&ulpi->dev, of_phy_simple_xlate);
	return PTR_ERR_OR_ZERO(p);
}

static const struct of_device_id qcom_usb_hs_phy_match[] = {
	{ .compatible = "qcom,usb-hs-phy", },
	{ }
};
MODULE_DEVICE_TABLE(of, qcom_usb_hs_phy_match);

static struct ulpi_driver qcom_usb_hs_phy_driver = {
	.probe = qcom_usb_hs_phy_probe,
	.driver = {
		.name = "qcom_usb_hs_phy",
		.of_match_table = qcom_usb_hs_phy_match,
	},
};
module_ulpi_driver(qcom_usb_hs_phy_driver);

MODULE_DESCRIPTION("Qualcomm USB HS phy");
MODULE_LICENSE("GPL v2");

// SPDX-License-Identifier: GPL-2.0-only
/*
 * JDI 1080x1920 command mode panel with an Orise controller, as used in the LG Nexus 5.
 * Power order, reset timing and commands: LG's kernel for hammerhead, msm8974-hammerhead-panel.dtsi.
 */
#include <linux/backlight.h>
#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/module.h>
#include <linux/of.h>
#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>

struct n5_panel {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *enable, *reset;
};

static struct n5_panel *to_n5(struct drm_panel *panel)
{
	return container_of(panel, struct n5_panel, panel);
}

#define W(...) mipi_dsi_dcs_write_seq_multi(&ctx, __VA_ARGS__)

static int n5_prepare(struct drm_panel *panel)
{
	struct n5_panel *n5 = to_n5(panel);
	struct mipi_dsi_multi_context ctx = { .dsi = n5->dsi };

	/* reset is active low: 1 holds the panel in reset */
	gpiod_set_value_cansleep(n5->enable, 1);
	msleep(20);
	gpiod_set_value_cansleep(n5->reset, 0);
	usleep_range(15000, 16000);
	gpiod_set_value_cansleep(n5->reset, 1);
	usleep_range(20, 40);
	gpiod_set_value_cansleep(n5->reset, 0);
	usleep_range(10000, 11000);

	n5->dsi->mode_flags |= MIPI_DSI_MODE_LPM;
	W(0x00, 0x00);
	W(0xff, 0x19, 0x02, 0x01, 0x00);
	W(0x00, 0x80);
	W(0xff, 0x19, 0x02);
	W(0x00, 0x00);
	W(0xd8, 0x20, 0x20);
	W(0x00, 0x00);
	W(0xe1, 0x00, 0x0a, 0x11, 0x1b, 0x25, 0x2d, 0x38, 0x48, 0x53, 0x65, 0x70, 0x79,
	  0x80, 0x7b, 0x75, 0x6a, 0x5b, 0x4e, 0x44, 0x3e, 0x35, 0x26, 0x16, 0x00);
	W(0x00, 0x00);
	W(0xe2, 0x00, 0x0a, 0x11, 0x1b, 0x25, 0x2d, 0x38, 0x48, 0x53, 0x65, 0x70, 0x79,
	  0x80, 0x7b, 0x75, 0x6a, 0x5b, 0x4e, 0x44, 0x3e, 0x35, 0x26, 0x16, 0x00);
	W(0x00, 0x00);
	W(0xe3, 0x47, 0x49, 0x4b, 0x4e, 0x51, 0x54, 0x5a, 0x64, 0x69, 0x75, 0x7c, 0x82,
	  0x79, 0x75, 0x6f, 0x64, 0x55, 0x49, 0x40, 0x3a, 0x32, 0x25, 0x15, 0x00);
	W(0x00, 0x00);
	W(0xe4, 0x47, 0x49, 0x4b, 0x4e, 0x51, 0x54, 0x5a, 0x64, 0x69, 0x75, 0x7c, 0x82,
	  0x79, 0x75, 0x6f, 0x64, 0x55, 0x49, 0x40, 0x3a, 0x32, 0x25, 0x15, 0x00);
	W(0x00, 0x00);
	W(0xe5, 0x56, 0x57, 0x59, 0x5b, 0x5e, 0x60, 0x65, 0x6d, 0x6f, 0x79, 0x7e, 0x83,
	  0x78, 0x74, 0x6e, 0x63, 0x54, 0x47, 0x3d, 0x34, 0x28, 0x21, 0x14, 0x00);
	W(0x00, 0x00);
	W(0xe6, 0x56, 0x57, 0x59, 0x5b, 0x5e, 0x60, 0x65, 0x6d, 0x6f, 0x79, 0x7e, 0x83,
	  0x78, 0x74, 0x6e, 0x63, 0x54, 0x47, 0x3d, 0x34, 0x28, 0x21, 0x14, 0x00);
	W(0x00, 0x00);
	W(0x00, 0x00);
	W(0xff, 0x19, 0x02, 0x01, 0x00);
	W(0x00, 0x80);
	W(0xff, 0x19, 0x02);
	W(0x00, 0x83);
	W(0xf3, 0xca);
	W(0x00, 0x90);
	W(0xc4, 0x00);
	W(0x00, 0xb0);
	W(0xc5, 0x92, 0xd6, 0xa0, 0x15, 0xa0, 0x1e, 0xa0, 0x06, 0xa0, 0x0c, 0x44, 0x33, 0x30, 0x88);
	W(0x00, 0x00);
	W(0x35, 0x00);
	W(0x2a, 0x00, 0x00, 0x04, 0x37);
	W(0x2b, 0x00, 0x00, 0x07, 0x7f);
	mipi_dsi_dcs_exit_sleep_mode_multi(&ctx);
	mipi_dsi_msleep(&ctx, 120);
	mipi_dsi_dcs_set_display_on_multi(&ctx);
	n5->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;

	dev_info(panel->dev, "panel on (%d)\n", ctx.accum_err);
	if (ctx.accum_err) {
		gpiod_set_value_cansleep(n5->reset, 1);
		gpiod_set_value_cansleep(n5->enable, 0);
	}
	return ctx.accum_err;
}

static int n5_unprepare(struct drm_panel *panel)
{
	struct n5_panel *n5 = to_n5(panel);
	struct mipi_dsi_multi_context ctx = { .dsi = n5->dsi };

	mipi_dsi_dcs_set_display_off_multi(&ctx);
	msleep(50);
	mipi_dsi_dcs_enter_sleep_mode_multi(&ctx);
	msleep(100);
	gpiod_set_value_cansleep(n5->reset, 1);
	gpiod_set_value_cansleep(n5->enable, 0);
	dev_info(panel->dev, "panel off (%d)\n", ctx.accum_err);
	return 0;
}

static const struct drm_display_mode n5_mode = {
	/*
	 * Command mode: the clock only sets how fast a picture travels to the panel. At 125496 kHz that took
	 * a whole refresh (16.7 ms), so the next picture always missed the next tearing signal: 30 pictures a
	 * second at most. 150000 kHz (the mainline value) sends one in 13.9 ms. The wider horizontal total keeps
	 * the announced rate at 60 Hz (150000000 / (1298 * 1926)); in command mode nothing else uses it.
	 */
	.clock = 150000,
	.hdisplay = 1080,
	.hsync_start = 1080 + 2,
	.hsync_end = 1080 + 2 + 2,
	.htotal = 1080 + 2 + 2 + 214,
	.vdisplay = 1920,
	.vsync_start = 1920 + 2,
	.vsync_end = 1920 + 2 + 2,
	.vtotal = 1920 + 2 + 2 + 2,
	.width_mm = 62,
	.height_mm = 110,
	.type = DRM_MODE_TYPE_DRIVER | DRM_MODE_TYPE_PREFERRED,
};

static int n5_get_modes(struct drm_panel *panel, struct drm_connector *connector)
{
	struct drm_display_mode *mode = drm_mode_duplicate(connector->dev, &n5_mode);

	if (!mode)
		return -ENOMEM;
	drm_mode_set_name(mode);
	connector->display_info.width_mm = mode->width_mm;
	connector->display_info.height_mm = mode->height_mm;
	connector->display_info.bpc = 8;
	drm_mode_probed_add(connector, mode);
	return 1;
}

static const struct drm_panel_funcs n5_funcs = {
	.prepare = n5_prepare,
	.unprepare = n5_unprepare,
	.get_modes = n5_get_modes,
};

static int n5_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct n5_panel *n5;
	int ret;

	n5 = devm_drm_panel_alloc(dev, struct n5_panel, panel, &n5_funcs, DRM_MODE_CONNECTOR_DSI);
	if (IS_ERR(n5))
		return PTR_ERR(n5);
	n5->dsi = dsi;
	/* The bootloader left the panel running: keep it that way until the first prepare. */
	n5->enable = devm_gpiod_get(dev, "enable", GPIOD_OUT_HIGH);
	if (IS_ERR(n5->enable))
		return dev_err_probe(dev, PTR_ERR(n5->enable), "enable gpio\n");
	n5->reset = devm_gpiod_get(dev, "reset", GPIOD_OUT_LOW);
	if (IS_ERR(n5->reset))
		return dev_err_probe(dev, PTR_ERR(n5->reset), "reset gpio\n");

	mipi_dsi_set_drvdata(dsi, n5);
	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = 0;

	n5->panel.prepare_prev_first = true;
	ret = drm_panel_of_backlight(&n5->panel);
	if (ret)
		return dev_err_probe(dev, ret, "backlight\n");
	drm_panel_add(&n5->panel);
	ret = mipi_dsi_attach(dsi);
	if (ret)
		drm_panel_remove(&n5->panel);
	return ret;
}

static void n5_remove(struct mipi_dsi_device *dsi)
{
	struct n5_panel *n5 = mipi_dsi_get_drvdata(dsi);

	mipi_dsi_detach(dsi);
	drm_panel_remove(&n5->panel);
}

static const struct of_device_id n5_of_match[] = {
	{ .compatible = "lg,hammerhead-orise" },
	{ }
};
MODULE_DEVICE_TABLE(of, n5_of_match);

static struct mipi_dsi_driver n5_driver = {
	.probe = n5_probe,
	.remove = n5_remove,
	.driver = { .name = "panel-n5-orise", .of_match_table = n5_of_match },
};
module_mipi_dsi_driver(n5_driver);
MODULE_DESCRIPTION("LG Nexus 5 panel with an Orise controller");
MODULE_LICENSE("GPL");

// SPDX-License-Identifier: GPL-2.0
// Copyright (c) 2012-2017, The Linux Foundation. All rights reserved.
// Copyright (c) 2020, Stephan Gerhold

#include <linux/module.h>
#include <linux/of.h>
#include <linux/soc/qcom/apr.h>
#include "q6cvs.h"
#include "q6voice-common.h"

#define VSS_ISTREAM_CMD_CREATE_PASSIVE_CONTROL_SESSION	0x00011140

struct vss_istream_cmd_create_passive_control_session_cmd {
	struct apr_hdr hdr;
	char name[20];
} __packed;

#define VSS_IRECORD_CMD_START			0x000112BE
#define VSS_IRECORD_CMD_STOP			0x00011237
#define VSS_IRECORD_TAP_POINT_STREAM_END	0x00010F79
#define VSS_IRECORD_MODE_TX_RX_MIXING		0x00010F7B

struct vss_irecord_cmd_start_cmd {
	struct apr_hdr hdr;
	u32 rx_tap_point;
	u32 tx_tap_point;
	/* AFE port that the recorded conversation is written to */
	u16 port_id;
	/* both directions mixed, or one on each channel */
	u32 mode;
} __packed;

/* A control session on the stream that the modem itself runs for a call. */
struct q6voice_session *q6cvs_session_create(enum q6voice_path_type path)
{
	struct vss_istream_cmd_create_passive_control_session_cmd cmd = {};

	if (path != Q6VOICE_PATH_VOICE)
		return ERR_PTR(-EINVAL);

	cmd.hdr.pkt_size = sizeof(cmd);
	cmd.hdr.opcode = VSS_ISTREAM_CMD_CREATE_PASSIVE_CONTROL_SESSION;
	strscpy(cmd.name, "default modem voice", sizeof(cmd.name));

	return q6voice_session_create(Q6VOICE_SERVICE_CVS, path, &cmd.hdr);
}
EXPORT_SYMBOL_GPL(q6cvs_session_create);

/* Start or stop the copy of both directions of the call, mixed, to an AFE pseudo port. */
int q6cvs_record(struct q6voice_session *cvs, bool start, u16 port_id)
{
	struct vss_irecord_cmd_start_cmd cmd = {};
	struct apr_pkt stop = {};

	if (!start) {
		stop.hdr.pkt_size = APR_HDR_SIZE;
		stop.hdr.opcode = VSS_IRECORD_CMD_STOP;
		return q6voice_common_send(cvs, &stop.hdr);
	}

	cmd.hdr.pkt_size = sizeof(cmd);
	cmd.hdr.opcode = VSS_IRECORD_CMD_START;
	cmd.rx_tap_point = VSS_IRECORD_TAP_POINT_STREAM_END;
	cmd.tx_tap_point = VSS_IRECORD_TAP_POINT_STREAM_END;
	cmd.port_id = port_id;
	cmd.mode = VSS_IRECORD_MODE_TX_RX_MIXING;

	return q6voice_common_send(cvs, &cmd.hdr);
}
EXPORT_SYMBOL_GPL(q6cvs_record);

#define VSS_IVOLUME_CMD_MUTE_V2		0x0001138B
#define VSS_IVOLUME_DIRECTION_TX	0

struct vss_ivolume_cmd_mute_v2_cmd {
	struct apr_hdr hdr;
	u16 direction;
	u16 mute_flag;
	u16 ramp_duration_ms;
} __packed;

/* Silence what the other side of the call hears from us. */
int q6cvs_mute_tx(struct q6voice_session *cvs, bool mute)
{
	struct vss_ivolume_cmd_mute_v2_cmd cmd = {};

	cmd.hdr.pkt_size = sizeof(cmd);
	cmd.hdr.opcode = VSS_IVOLUME_CMD_MUTE_V2;
	cmd.direction = VSS_IVOLUME_DIRECTION_TX;
	cmd.mute_flag = mute;
	cmd.ramp_duration_ms = 20;

	return q6voice_common_send(cvs, &cmd.hdr);
}
EXPORT_SYMBOL_GPL(q6cvs_mute_tx);

static int q6cvs_probe(struct apr_device *adev)
{
	return q6voice_common_probe(adev, Q6VOICE_SERVICE_CVS);
}

static const struct of_device_id q6cvs_device_id[]  = {
	{ .compatible = "qcom,q6cvs" },
	{},
};
MODULE_DEVICE_TABLE(of, q6cvs_device_id);

static struct apr_driver qcom_q6cvs_driver = {
	.probe = q6cvs_probe,
	.remove = q6voice_common_remove,
	.callback = q6voice_common_callback,
	.driver = {
		.name = "qcom-q6cvs",
		.of_match_table = of_match_ptr(q6cvs_device_id),
	},
};

module_apr_driver(qcom_q6cvs_driver);

MODULE_AUTHOR("Stephan Gerhold <stephan@gerhold.net>");
MODULE_DESCRIPTION("Q6 Core Voice Stream");
MODULE_LICENSE("GPL v2");

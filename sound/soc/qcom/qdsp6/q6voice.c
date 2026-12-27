// SPDX-License-Identifier: GPL-2.0
// Copyright (c) 2012-2017, The Linux Foundation. All rights reserved.
// Copyright (c) 2020, Stephan Gerhold

#include <linux/device.h>
#include <linux/dma-mapping.h>
#include <linux/firmware.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <dt-bindings/sound/qcom,q6afe.h>

#include "q6afe.h"
#include "q6cvp.h"
#include "q6cvs.h"
#include "q6mvm.h"
#include "q6voice-common.h"

#define VSS_IVOCPROC_TOPOLOGY_ID_TX_SM_ECNS		0x00010F71
#define VSS_IVOCPROC_TOPOLOGY_ID_RX_DEFAULT		0x00010F77

#define VSS_ISTREAM_CMD_REGISTER_CALIBRATION_DATA_V2	0x00011369
#define VSS_ISTREAM_CMD_DEREGISTER_CALIBRATION_DATA	0x0001127A
#define VSS_IVOCPROC_CMD_REGISTER_DEVICE_CONFIG		0x00011371
#define VSS_IVOCPROC_CMD_DEREGISTER_DEVICE_CONFIG	0x00011372
#define VSS_IVOCPROC_CMD_REGISTER_CALIBRATION_DATA_V2	0x00011373
#define VSS_IVOCPROC_CMD_DEREGISTER_CALIBRATION_DATA	0x00011276
#define VSS_IVOCPROC_CMD_REGISTER_VOL_CALIBRATION_DATA	0x00011374
#define VSS_IVOCPROC_CMD_DEREGISTER_VOL_CALIBRATION_DATA	0x00011375

/*
 * Calibration of the voice processing for a call at the ear: which topologies
 * to run (the one for two microphones among them) and their tables, as the
 * vendor's calibration database gives them for these devices.
 */
#define Q6VOICE_CAL_FIRMWARE	"n5-voice-handset.bin"
#define Q6VOICE_CAL_MAGIC	"N5VOCCAL"
#define Q6VOICE_CAL_VERSION	1
#define Q6VOICE_CAL_MAX_SIZE	SZ_1M

enum q6voice_cal_section {
	Q6VOICE_CAL_STREAM,
	Q6VOICE_CAL_PROC,
	Q6VOICE_CAL_VOLUME,
	Q6VOICE_CAL_DEVICE,
	Q6VOICE_CAL_COUNT
};

struct q6voice_cal_file {
	char magic[8];
	__le32 version;
	__le32 tx_topology;
	__le32 rx_topology;
	__le32 volume_step;
	struct {
		__le32 offset, size;
		__le32 columns_offset, columns_size;
	} __packed sections[Q6VOICE_CAL_COUNT];
} __packed;

/* one block of memory for the map command, after the (empty) link to a next table */
struct q6voice_map_table {
	__le64 next_address;
	__le32 next_size;
	__le64 address;
	__le32 size;
} __packed;

struct q6voice_cal {
	/* first page: map table, after it the calibration tables */
	void *buf;
	dma_addr_t dma;
	size_t size;
	u32 tx_topo, rx_topo;
	u32 volume_step;
	struct q6voice_cal_table tables[Q6VOICE_CAL_COUNT];
	u8 columns[Q6VOICE_CAL_COUNT][Q6VOICE_COLUMN_INFO_SIZE];
};

struct q6voice_path_runtime {
	struct q6voice_session *sessions[Q6VOICE_SERVICE_COUNT];
	unsigned int started;
	/* the path runs with the calibration, mapped under this handle */
	bool calibrated;
	u32 cal_handle;
};

struct q6voice_path {
	struct q6voice *v;

	enum q6voice_path_type type;
	int tx_port, rx_port;
	u32 tx_topo, rx_topo;
	/* Serialize access to voice path session */
	struct mutex lock;
	struct q6voice_path_runtime *runtime;
	/* our control session on the stream of the modem: recording, calibration, mute */
	struct q6voice_session *cvs;
	bool recording;
	bool cvs_calibrated;
	/* the microphone is to be muted; the stream is told so while a path runs */
	bool mute_wanted;
	bool cvs_muted;
	/* calibration of a call at the ear, kept once loaded */
	struct q6voice_cal *cal;
	bool cal_wanted;
};

struct q6voice {
	struct device *dev;
	bool cvd_v2_3;
	struct q6voice_path paths[Q6VOICE_PATH_COUNT];
};

static inline struct q6voice_session *session_create(enum q6voice_path_type type,
						     int tx_port, int rx_port,
						     u32 tx_topo, u32 rx_topo)
{
	return q6cvp_session_create(type, tx_port, rx_port, tx_topo, rx_topo);
}

static struct q6voice_session *session_create_v3(enum q6voice_path_type type,
						 int tx_port, int rx_port,
						 u32 tx_topo, u32 rx_topo)
{
	struct q6voice_session *cvp;

	cvp = q6cvp_session_create_v3(type, tx_port, rx_port, tx_topo, rx_topo);
	if (cvp == NULL)
		return NULL;

	q6cvp_send_channel_info(cvp, false);
	q6cvp_send_channel_info(cvp, true);

	q6cvp_send_media_format(cvp, rx_port, false);
	q6cvp_send_media_format(cvp, tx_port, true);

	q6cvp_topology_commit(cvp);

	return cvp;
}

static struct q6voice_session *q6voice_path_get_cvs(struct q6voice_path *p)
{
	struct q6voice_session *cvs;

	if (!p->cvs) {
		cvs = q6cvs_session_create(p->type);
		if (IS_ERR(cvs))
			return cvs;
		p->cvs = cvs;
	}
	return p->cvs;
}

static void q6voice_path_put_cvs(struct q6voice_path *p)
{
	if (p->cvs && !p->recording && !p->cvs_calibrated && !p->cvs_muted) {
		q6voice_session_release(p->cvs);
		p->cvs = NULL;
	}
}

/* Bring the stream of the modem to the wanted state. The session stays open while it is muted. */
static int q6voice_path_mute(struct q6voice_path *p, bool mute)
{
	struct q6voice_session *cvs;
	int ret;

	if (mute == p->cvs_muted)
		return 0;

	cvs = q6voice_path_get_cvs(p);
	if (IS_ERR(cvs))
		return PTR_ERR(cvs);

	ret = q6cvs_mute_tx(cvs, mute);
	if (ret)
		dev_err(p->v->dev, "failed to %smute the microphone of the call: %d\n",
			mute ? "" : "un", ret);
	else
		p->cvs_muted = mute;
	q6voice_path_put_cvs(p);

	return ret;
}

static int q6voice_cal_load(struct q6voice_path *p)
{
	struct device *dev = p->v->dev;
	const struct q6voice_cal_file *f;
	struct q6voice_map_table *map;
	const struct firmware *fw;
	struct q6voice_cal *cal;
	size_t pos = PAGE_SIZE;
	int i, ret;

	ret = request_firmware_direct(&fw, Q6VOICE_CAL_FIRMWARE, dev);
	if (ret)
		return ret;

	cal = kzalloc(sizeof(*cal), GFP_KERNEL);
	if (!cal) {
		ret = -ENOMEM;
		goto out;
	}

	f = (const void *)fw->data;
	ret = -EINVAL;
	if (fw->size < sizeof(*f) || fw->size > Q6VOICE_CAL_MAX_SIZE ||
	    memcmp(f->magic, Q6VOICE_CAL_MAGIC, sizeof(f->magic)) ||
	    le32_to_cpu(f->version) != Q6VOICE_CAL_VERSION)
		goto out;

	for (i = 0; i < Q6VOICE_CAL_COUNT; i++) {
		u32 off = le32_to_cpu(f->sections[i].offset);
		u32 size = le32_to_cpu(f->sections[i].size);
		u32 col = le32_to_cpu(f->sections[i].columns_offset);
		u32 col_size = le32_to_cpu(f->sections[i].columns_size);

		if (!size || off > fw->size || size > fw->size - off ||
		    col > fw->size || col_size > fw->size - col ||
		    col_size > Q6VOICE_COLUMN_INFO_SIZE)
			goto out;
		/* only the device configuration has no columns */
		if (!col_size != (i == Q6VOICE_CAL_DEVICE))
			goto out;

		memcpy(cal->columns[i], fw->data + col, col_size);
		cal->tables[i].columns = col_size ? cal->columns[i] : NULL;
		cal->tables[i].columns_size = col_size;
		cal->tables[i].size = size;
		pos += PAGE_ALIGN(size);
	}

	cal->size = pos;
	cal->buf = dma_alloc_coherent(dev, cal->size, &cal->dma, GFP_KERNEL);
	if (!cal->buf) {
		ret = -ENOMEM;
		goto out;
	}

	pos = PAGE_SIZE;
	for (i = 0; i < Q6VOICE_CAL_COUNT; i++) {
		memcpy(cal->buf + pos,
		       fw->data + le32_to_cpu(f->sections[i].offset),
		       cal->tables[i].size);
		cal->tables[i].address = cal->dma + pos;
		pos += PAGE_ALIGN(cal->tables[i].size);
	}

	map = cal->buf;
	map->address = cpu_to_le64(cal->dma + PAGE_SIZE);
	map->size = cpu_to_le32(cal->size - PAGE_SIZE);

	cal->tx_topo = le32_to_cpu(f->tx_topology);
	cal->rx_topo = le32_to_cpu(f->rx_topology);
	cal->volume_step = le32_to_cpu(f->volume_step);
	p->cal = cal;
	cal = NULL;
	ret = 0;
out:
	if (ret)
		dev_err(dev, "cannot use %s: %d\n", Q6VOICE_CAL_FIRMWARE, ret);
	kfree(cal);
	release_firmware(fw);
	return ret;
}

/* Take back what q6voice_path_start_cal() set up, in the order the vendor kernel uses. */
static void q6voice_path_stop_cal(struct q6voice_path *p)
{
	struct q6voice_path_runtime *rt = p->runtime;
	struct q6voice_session *cvp = rt->sessions[Q6VOICE_SERVICE_CVP];

	if (cvp) {
		q6voice_common_simple_cmd(cvp, VSS_IVOCPROC_CMD_DEREGISTER_VOL_CALIBRATION_DATA);
		q6voice_common_simple_cmd(cvp, VSS_IVOCPROC_CMD_DEREGISTER_CALIBRATION_DATA);
		q6voice_common_simple_cmd(cvp, VSS_IVOCPROC_CMD_DEREGISTER_DEVICE_CONFIG);
	}
	if (p->cvs_calibrated) {
		q6voice_common_simple_cmd(p->cvs, VSS_ISTREAM_CMD_DEREGISTER_CALIBRATION_DATA);
		p->cvs_calibrated = false;
	}
	q6voice_path_put_cvs(p);

	if (cvp) {
		q6voice_session_release(cvp);
		rt->sessions[Q6VOICE_SERVICE_CVP] = NULL;
	}
	if (rt->cal_handle) {
		q6mvm_unmap_memory(rt->sessions[Q6VOICE_SERVICE_MVM], rt->cal_handle);
		rt->cal_handle = 0;
	}
	rt->calibrated = false;
}

/* Start the path with the topologies and tables of the calibration, all of it or nothing. */
static int q6voice_path_start_cal(struct q6voice_path *p, struct q6voice_session *mvm)
{
	struct q6voice_path_runtime *rt = p->runtime;
	struct q6voice_cal *cal = p->cal;
	struct device *dev = p->v->dev;
	struct q6voice_session *cvp, *cvs;
	int ret;

	/* left from an earlier start without calibration */
	if (rt->sessions[Q6VOICE_SERVICE_CVP]) {
		q6voice_session_release(rt->sessions[Q6VOICE_SERVICE_CVP]);
		rt->sessions[Q6VOICE_SERVICE_CVP] = NULL;
	}

	ret = q6mvm_map_memory(mvm, cal->dma, sizeof(struct q6voice_map_table),
			       &rt->cal_handle);
	if (ret) {
		dev_err(dev, "failed to map the calibration: %d\n", ret);
		return ret;
	}

	cvp = q6cvp_session_create(p->type, q6afe_get_port_id(p->tx_port),
				   q6afe_get_port_id(p->rx_port),
				   cal->tx_topo, cal->rx_topo);
	if (IS_ERR(cvp)) {
		ret = PTR_ERR(cvp);
		dev_err(dev, "no voice processor with topology %#x: %d\n",
			cal->tx_topo, ret);
		goto err;
	}
	rt->sessions[Q6VOICE_SERVICE_CVP] = cvp;

	/* the stream belongs to the modem, the call works without its tables */
	cvs = q6voice_path_get_cvs(p);
	ret = PTR_ERR_OR_ZERO(cvs);
	if (!ret)
		ret = q6voice_common_register_cal(cvs, VSS_ISTREAM_CMD_REGISTER_CALIBRATION_DATA_V2,
						  rt->cal_handle, &cal->tables[Q6VOICE_CAL_STREAM]);
	if (ret)
		dev_warn(dev, "no calibration for the voice stream: %d\n", ret);
	else
		p->cvs_calibrated = true;

	ret = q6voice_common_register_cal(cvp, VSS_IVOCPROC_CMD_REGISTER_DEVICE_CONFIG,
					  rt->cal_handle, &cal->tables[Q6VOICE_CAL_DEVICE]);
	if (ret)
		goto err;
	ret = q6voice_common_register_cal(cvp, VSS_IVOCPROC_CMD_REGISTER_CALIBRATION_DATA_V2,
					  rt->cal_handle, &cal->tables[Q6VOICE_CAL_PROC]);
	if (ret)
		goto err;
	ret = q6voice_common_register_cal(cvp, VSS_IVOCPROC_CMD_REGISTER_VOL_CALIBRATION_DATA,
					  rt->cal_handle, &cal->tables[Q6VOICE_CAL_VOLUME]);
	if (ret)
		goto err;

	ret = q6cvp_enable(cvp, true);
	if (ret)
		goto err;
	ret = q6mvm_attach(mvm, cvp, true);
	if (ret)
		goto err;
	ret = q6cvp_set_rx_volume_step(cvp, cal->volume_step);
	if (ret)
		goto err_detach;
	q6voice_path_mute(p, p->mute_wanted);
	ret = q6mvm_start(mvm, true);
	if (ret)
		goto err_stop;

	rt->calibrated = true;
	dev_info(dev, "voice path with calibration, topology %#x\n", cal->tx_topo);
	return 0;

err_stop:
	q6mvm_start(mvm, false);
err_detach:
	q6mvm_attach(mvm, cvp, false);
err:
	q6voice_path_stop_cal(p);
	return ret;
}

static int q6voice_path_start(struct q6voice_path *p)
{
	struct device *dev = p->v->dev;
	struct q6voice_session *mvm, *cvp;
	int ret;

	dev_dbg(dev, "start path %d\n", p->type);

	mvm = p->runtime->sessions[Q6VOICE_SERVICE_MVM];
	if (!mvm) {
		mvm = q6mvm_session_create(p->type);
		if (IS_ERR(mvm))
			return PTR_ERR(mvm);
		p->runtime->sessions[Q6VOICE_SERVICE_MVM] = mvm;
	}

	if (p->cal_wanted && p->cal) {
		ret = q6voice_path_start_cal(p, mvm);
		if (!ret)
			return 0;
		dev_warn(dev, "calibrated voice path fails (%d), going on without calibration\n", ret);
	}

	cvp = p->runtime->sessions[Q6VOICE_SERVICE_CVP];
	if (!cvp) {
		if (p->v->cvd_v2_3)
			cvp = session_create_v3(p->type,
						q6afe_get_port_id(p->tx_port),
						q6afe_get_port_id(p->rx_port),
						p->tx_topo, p->rx_topo);
		else
			cvp = session_create(p->type,
					     q6afe_get_port_id(p->tx_port),
					     q6afe_get_port_id(p->rx_port),
					     p->tx_topo, p->rx_topo);

		if (IS_ERR(cvp))
			return PTR_ERR(cvp);
		p->runtime->sessions[Q6VOICE_SERVICE_CVP] = cvp;
	}

	ret = q6cvp_enable(cvp, true);
	if (ret) {
		dev_err(dev, "failed to enable cvp: %d\n", ret);
		goto cvp_err;
	}

	ret = q6mvm_attach(mvm, cvp, true);
	if (ret) {
		dev_err(dev, "failed to attach cvp to mvm: %d\n", ret);
		goto attach_err;
	}

	q6voice_path_mute(p, p->mute_wanted);
	ret = q6mvm_start(mvm, true);
	if (ret) {
		dev_err(dev, "failed to start voice: %d\n", ret);
		goto start_err;
	}

	return ret;

start_err:
	q6mvm_start(mvm, false);
attach_err:
	q6mvm_attach(mvm, cvp, false);
cvp_err:
	q6cvp_enable(cvp, false);
	return ret;
}

int q6voice_start(struct q6voice *v, enum q6voice_path_type path, bool capture)
{
	struct q6voice_path *p = &v->paths[path];
	int ret = 0;

	mutex_lock(&p->lock);
	if (!p->runtime) {
		p->runtime = kzalloc(sizeof(*p), GFP_KERNEL);
		if (!p->runtime) {
			ret = -ENOMEM;
			goto out;
		}
	}

	if (p->runtime->started & BIT(capture)) {
		ret = -EALREADY;
		goto out;
	}

	p->runtime->started |= BIT(capture);

	/* FIXME: For now we only start if both RX/TX are active */
	if (p->runtime->started != 3)
		goto out;

	ret = q6voice_path_start(p);
	if (ret) {
		p->runtime->started &= ~BIT(capture);
		q6voice_path_mute(p, false);
		dev_err(v->dev, "failed to start path %d: %d\n", path, ret);
		goto out;
	}

out:
	mutex_unlock(&p->lock);
	return ret;
}
EXPORT_SYMBOL_GPL(q6voice_start);

static void q6voice_path_stop(struct q6voice_path *p)
{
	struct device *dev = p->v->dev;
	struct q6voice_session *mvm = p->runtime->sessions[Q6VOICE_SERVICE_MVM];
	struct q6voice_session *cvp = p->runtime->sessions[Q6VOICE_SERVICE_CVP];
	int ret;

	dev_dbg(dev, "stop path %d\n", p->type);

	ret = q6mvm_start(mvm, false);
	if (ret)
		dev_err(dev, "failed to stop voice: %d\n", ret);

	ret = q6mvm_attach(mvm, cvp, false);
	if (ret)
		dev_err(dev, "failed to detach cvp from mvm: %d\n", ret);

	/* nothing is sent any more: leave the stream of the modem as it was */
	q6voice_path_mute(p, false);

	if (p->runtime->calibrated) {
		q6voice_path_stop_cal(p);
		return;
	}

	ret = q6cvp_enable(cvp, false);
	if (ret)
		dev_err(dev, "failed to disable cvp: %d\n", ret);
}

static void q6voice_path_destroy(struct q6voice_path *p)
{
	struct q6voice_path_runtime *runtime = p->runtime;
	enum q6voice_service_type svc;

	for (svc = 0; svc < Q6VOICE_SERVICE_COUNT; ++svc) {
		if (runtime->sessions[svc])
			q6voice_session_release(runtime->sessions[svc]);
	}

	p->runtime = NULL;
	kfree(runtime);
}

int q6voice_stop(struct q6voice *v, enum q6voice_path_type path, bool capture)
{
	struct q6voice_path *p = &v->paths[path];
	int ret = 0;

	mutex_lock(&p->lock);
	if (!p->runtime || !(p->runtime->started & BIT(capture)))
		goto out;

	if (p->runtime->started == 3)
		q6voice_path_stop(p);

	p->runtime->started &= ~BIT(capture);

	if (p->runtime->started == 0)
		q6voice_path_destroy(p);

out:
	mutex_unlock(&p->lock);
	return ret;
}
EXPORT_SYMBOL_GPL(q6voice_stop);

static void q6voice_free(void *data)
{
	struct q6voice *v = data;
	enum q6voice_path_type path;

	for (path = 0; path < Q6VOICE_PATH_COUNT; ++path) {
		struct q6voice_path *p = &v->paths[path];

		mutex_lock(&p->lock);
		if (p->runtime) {
			dev_warn(v->dev,
				 "q6voice_remove() called while path %d is active\n",
				 path);

			if (p->runtime->started == 3)
				q6voice_path_stop(p);
			q6voice_path_destroy(p);
		}
		if (p->cal) {
			dma_free_coherent(v->dev, p->cal->size, p->cal->buf, p->cal->dma);
			kfree(p->cal);
			p->cal = NULL;
		}
		mutex_unlock(&p->lock);
		mutex_destroy(&p->lock);
	}
}

struct q6voice *q6voice_create(struct device *dev, bool cvd_v2_3)
{
	struct q6voice *v;
	enum q6voice_path_type path;
	int ret;

	v = devm_kzalloc(dev, sizeof(*v), GFP_KERNEL);
	if (!v)
		return ERR_PTR(-ENOMEM);

	v->dev = dev;
	v->cvd_v2_3 = cvd_v2_3;

	for (path = 0; path < Q6VOICE_PATH_COUNT; ++path) {
		struct q6voice_path *p = &v->paths[path];

		p->v = v;
		p->type = path;
		p->tx_topo = VSS_IVOCPROC_TOPOLOGY_ID_TX_SM_ECNS;
		p->rx_topo = VSS_IVOCPROC_TOPOLOGY_ID_RX_DEFAULT;
		mutex_init(&p->lock);
	}

	ret = devm_add_action(dev, q6voice_free, v);
	if (ret)
		return ERR_PTR(ret);

	return v;
}
EXPORT_SYMBOL_GPL(q6voice_create);

int q6voice_get_port(struct q6voice *v, enum q6voice_path_type path,
		     bool capture)
{
	struct q6voice_path *p = &v->paths[path];

	if (capture)
		return p->tx_port;
	else
		return p->rx_port;
}
EXPORT_SYMBOL_GPL(q6voice_get_port);

void q6voice_set_port(struct q6voice *v, enum q6voice_path_type path,
		      bool capture, int index)
{
	struct q6voice_path *p = &v->paths[path];

	if (capture)
		p->tx_port = index;
	else
		p->rx_port = index;
}
EXPORT_SYMBOL_GPL(q6voice_set_port);

/* Ask the stream of a call for a copy of the conversation on the voice record port, or end that. */
int q6voice_record(struct q6voice *v, enum q6voice_path_type path, bool on)
{
	struct q6voice_path *p = &v->paths[path];
	struct q6voice_session *cvs;
	int ret = 0;

	mutex_lock(&p->lock);
	if (on && !p->recording) {
		cvs = q6voice_path_get_cvs(p);
		if (IS_ERR(cvs)) {
			ret = PTR_ERR(cvs);
			dev_err(v->dev, "no control session on the voice stream: %d\n", ret);
		} else {
			ret = q6cvs_record(cvs, true, q6afe_get_port_id(VOICE_RECORD_RX));
			if (ret) {
				dev_err(v->dev, "the voice stream refused to record: %d\n", ret);
				q6voice_path_put_cvs(p);
			} else {
				p->recording = true;
			}
		}
	} else if (!on && p->recording) {
		ret = q6cvs_record(p->cvs, false, 0);
		p->recording = false;
		q6voice_path_put_cvs(p);
	}
	mutex_unlock(&p->lock);

	return ret;
}
EXPORT_SYMBOL_GPL(q6voice_record);

bool q6voice_recording(struct q6voice *v, enum q6voice_path_type path)
{
	return v->paths[path].recording;
}
EXPORT_SYMBOL_GPL(q6voice_recording);

/*
 * Run the next call with the calibration for the phone at the ear, or without.
 * Fails when there is no usable calibration, so the caller can set up the
 * microphones for the plain path instead.
 */
int q6voice_set_handset_cal(struct q6voice *v, enum q6voice_path_type path,
			    bool on)
{
	struct q6voice_path *p = &v->paths[path];
	int ret = 0;

	if (on && v->cvd_v2_3)
		return -EOPNOTSUPP;

	mutex_lock(&p->lock);
	if (on && !p->cal)
		ret = q6voice_cal_load(p);
	p->cal_wanted = on && !ret;
	mutex_unlock(&p->lock);

	return ret;
}
EXPORT_SYMBOL_GPL(q6voice_set_handset_cal);

/* Mute the microphone of a call, now or when the next one starts. */
int q6voice_set_tx_mute(struct q6voice *v, enum q6voice_path_type path,
			bool mute)
{
	struct q6voice_path *p = &v->paths[path];
	int ret = 0;

	mutex_lock(&p->lock);
	p->mute_wanted = mute;
	if (p->runtime && p->runtime->started == 3)
		ret = q6voice_path_mute(p, mute);
	mutex_unlock(&p->lock);

	return ret;
}
EXPORT_SYMBOL_GPL(q6voice_set_tx_mute);

bool q6voice_get_tx_mute(struct q6voice *v, enum q6voice_path_type path)
{
	return v->paths[path].mute_wanted;
}
EXPORT_SYMBOL_GPL(q6voice_get_tx_mute);

bool q6voice_get_handset_cal(struct q6voice *v, enum q6voice_path_type path)
{
	return v->paths[path].cal_wanted;
}
EXPORT_SYMBOL_GPL(q6voice_get_handset_cal);

u32 q6voice_get_topology(struct q6voice *v, enum q6voice_path_type path,
			 bool capture)
{
	struct q6voice_path *p = &v->paths[path];

	if (capture)
		return p->tx_topo;
	else
		return p->rx_topo;
}
EXPORT_SYMBOL_GPL(q6voice_get_topology);

void q6voice_set_topology(struct q6voice *v, enum q6voice_path_type path,
			  bool capture, u32 topo)
{
	struct q6voice_path *p = &v->paths[path];

	if (capture)
		p->tx_topo = topo;
	else
		p->rx_topo = topo;
}
EXPORT_SYMBOL_GPL(q6voice_set_topology);

MODULE_AUTHOR("Stephan Gerhold <stephan@gerhold.net>");
MODULE_DESCRIPTION("Q6Voice driver");
MODULE_LICENSE("GPL v2");

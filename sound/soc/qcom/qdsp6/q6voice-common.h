/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _Q6_VOICE_COMMON_H
#define _Q6_VOICE_COMMON_H

#include <linux/soc/qcom/apr.h>
#include "q6voice.h"

#define VSS_IMEMORY_CMD_MAP_PHYSICAL	0x00011334
#define VSS_IMEMORY_RSP_MAP		0x00011336
#define VSS_IMEMORY_CMD_UNMAP		0x00011337

enum q6voice_service_type {
	Q6VOICE_SERVICE_MVM,
	Q6VOICE_SERVICE_CVP,
	Q6VOICE_SERVICE_CVS,
	Q6VOICE_SERVICE_COUNT
};

struct q6voice_service;

struct q6voice_session {
	struct device *dev;
	struct q6voice_service *svc;
	struct kref refcount;

	u16 port;
	u16 handle;

	wait_queue_head_t wait;

	/* Protect expected_opcode and result */
	spinlock_t lock;
	u32 expected_opcode;
	u32 result;
	/* handle of the last memory region mapped through this session */
	u32 mem_handle;
};

int q6voice_common_probe(struct apr_device *adev, enum q6voice_service_type type);
void q6voice_common_remove(struct apr_device *adev);

int q6voice_common_callback(struct apr_device *adev, const struct apr_resp_pkt *data);
int q6voice_common_send(struct q6voice_session *s, struct apr_hdr *hdr);

struct q6voice_session *q6voice_session_create(enum q6voice_service_type type,
					       enum q6voice_path_type path,
					       struct apr_hdr *hdr);
void q6voice_session_release(struct q6voice_session *s);

#define Q6VOICE_COLUMN_INFO_SIZE	324

/* A calibration table in memory mapped by the MVM and the description of its columns */
struct q6voice_cal_table {
	u64 address;
	u32 size;
	const void *columns;
	u32 columns_size;
};

int q6voice_common_register_cal(struct q6voice_session *s, u32 opcode,
				u32 mem_handle,
				const struct q6voice_cal_table *table);
int q6voice_common_simple_cmd(struct q6voice_session *s, u32 opcode);

#endif /*_Q6_VOICE_COMMON_H */

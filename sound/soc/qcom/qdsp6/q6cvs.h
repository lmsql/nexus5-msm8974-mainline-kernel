/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _Q6_CVS_H
#define _Q6_CVS_H

#include "q6voice.h"

struct q6voice_session;

struct q6voice_session *q6cvs_session_create(enum q6voice_path_type path);
int q6cvs_record(struct q6voice_session *cvs, bool start, u16 port_id);
int q6cvs_mute_tx(struct q6voice_session *cvs, bool mute);

#endif /*_Q6_CVS_H */

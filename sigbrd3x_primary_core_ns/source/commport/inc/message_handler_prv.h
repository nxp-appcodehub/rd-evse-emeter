/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */


#ifndef MESSAGE_HANDLER_PRV_H
#define MESSAGE_HANDLER_PRV_H

#include "stdint.h"
#include "types.pb.h"

#define MAX_PENDING_REQUEST 4

typedef struct {
    uint16_t msg_id;
    void *respond_msg;
    bool in_use;
} request_entry_t;

#endif /* MESSAGE_HANDLER_PRV_H */
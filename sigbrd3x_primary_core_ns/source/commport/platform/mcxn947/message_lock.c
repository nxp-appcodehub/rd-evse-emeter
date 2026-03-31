/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

 
#include "message_core.h"
#include "fsl_common_arm.h"

uint32_t  primask;

status_t MESSAGE_LOCK()
{
	primask = DisableGlobalIRQ();
	return kStatus_Success;
}

status_t MESSAGE_UNLOCK()
{
	EnableGlobalIRQ(primask);
	return kStatus_Success;
}

status_t MESSAGE_LOCKINIT()
{
	primask = 0;
	return kStatus_Success;
}

/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef COMMUNICATION_API_H
#define COMMUNICATION_API_H

#include <stdint.h>
#include "types.pb.h"
#include "message_handler.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes the communication module.
 *
 * This sets up the message handler callbacks and initializes the UART module.
 */
void Communication_Init(void);

/**
 * @brief Sends an asynchronous e-meter command to the host.
 *
 * This function builds and sends a message based on the specified command ID.
 *
 * @param cmd_id The command to send (e.g., COMMAND_ID_SET_METROLOGY_ALL).
 * @return MessageStatus indicating success or failure of the operation.
 */
MessageStatus Emeter_AsyncSend(command_id_t cmd_id);

#ifdef __cplusplus
}
#endif

#endif // COMMUNICATION_API_H

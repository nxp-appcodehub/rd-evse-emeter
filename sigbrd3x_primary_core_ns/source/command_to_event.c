/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "command_to_event.h"
#include "types.pb.h"

typedef struct CmdToEventMap{
	command_id_t cmd_id;
	uint32_t event;
} CmdToEventMap_t;

static CmdToEventMap_t map[] =
{
		{COMMAND_ID_SET_CP_STATE, 0x1},
		{COMMAND_ID_SET_PP_STATE, 0x2},
		{COMMAND_ID_SET_CAR_PLUGGED_IN, 0x4},
		{COMMAND_ID_SET_CAR_POWER_REQUEST, 0x8},
		{COMMAND_ID_SET_GFCI, 0x10},
		{COMMAND_ID_SET_FAULT_VALUE, 0x20},
		{COMMAND_ID_SET_HEARTBEAT, 0x40},
		{COMMAND_ID_SET_EMERGENCY_PRESSED, 0x80}
};

#define MAP_ELEMENTS (sizeof(map) / sizeof(map[0]))

uint32_t command_to_event(command_id_t cmd_id)
{
	for(uint8_t index = 0; index < MAP_ELEMENTS; index++)
	{
		if (map[index].cmd_id == cmd_id)
			return map[index].event;
	}
	
	return 0;
}

command_id_t event_to_command(uint32_t event)
{
	for(uint8_t index = 0; index < MAP_ELEMENTS; index++)
	{
		if (map[index].event == event)
			return map[index].cmd_id;
	}

	return COMMAND_ID_INVALID_COMMAND;
}

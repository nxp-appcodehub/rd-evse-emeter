/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "app.h"
#include "message_builder.h"
#include "message_handler.h"
#include "message_raw.h"
#include "message_transport_pal.h"

#include "message_transport_uart.h"
#include "message_builder_metrology.h"
#include "message_pool.h"

#include "veneer_table_metrology.h"
#include "veneer_table_evse.h"
#include "veneer_table.h"
#include "app.h"

#define DEVICE_TYPE DEVICE_TYPE_DEVICE_EMETER

static void Process_GenerateMetrology(metrology_schema_t *metrology, pb_size_t *which_type, uint32_t metrology_fields)
{
	present_voltage_t *present_voltage = &metrology->voltage;
	present_current_t *present_current = &metrology->current;
	present_power_t *present_power = &metrology->power;
	power_direction_t *power_direction = &metrology->power_direction;
	present_active_power_t *active_power = &metrology->power.active_power;
	present_apparent_power_t *apparent_power = &metrology->power.apparent_power;
	present_reactive_power_t *reactive_power = &metrology->power.reactive_power;
	bool has_current = false, has_voltage = false, has_power_direction = false;
	bool has_active_power = false, has_reactive_power = false, has_apparent_power = false;
	bool has_power = false;

	if (metrology_fields & HAS_METROLOGY_INDEX)
	{
		metrology->has_energy_meter_index = true;
		Metrology_Get_EnergyActiveTotal_NS(&metrology->energy_meter_index.wh_t);
		Metrology_Get_EnergyReactiveTotal_NS(&metrology->energy_meter_index.varh_t);
	}

	if (metrology_fields & HAS_VOLTAGE)
	{
		double VL1, VL2, VL3;
		Metrology_Get_VoltageRMS_NS(&VL1, &VL2, &VL3);
		create_metrology_values(&present_voltage->data, true, (float)VL1, true,(float) VL2, true, (float)VL3);
		create_present_voltage(present_voltage, true, &present_voltage->data);
		has_voltage = true;
	}

	if (metrology_fields & HAS_CURRENT)
	{
		/* TODO */
		double IL1, IL2, IL3;
		Metrology_Get_CurrentRMS_NS(&IL1, &IL2, &IL3);
		create_metrology_values(&present_current->data, true, (float)IL1, true, (float)IL2, true, (float)IL3);
		create_present_current(present_current, true, &present_current->data);
		has_current = true;
	}
	if (metrology_fields & HAS_ACTIVE_POWER)
	{
    	double PAL1, PAL2, PAL3;
    	Metrology_Get_ActivePower_NS(&PAL1, &PAL2, &PAL3);
    	create_metrology_values(&active_power->data, true, (float)PAL1, true, (float)PAL2, true, (float)PAL3);
    	create_present_active_power(active_power, true, &active_power->data);
    	has_active_power = true;
    	has_power = true;
	}
	if (metrology_fields & HAS_APPARENT_POWER)
	{
    	double PAL1, PAL2, PAL3;
    	Metrology_Get_ApparentPower_NS(&PAL1, &PAL2, &PAL3);
    	create_metrology_values(&apparent_power->data, true, (float)PAL1, true, (float)PAL2, true, (float)PAL3);
    	create_present_apparent_power(apparent_power, true, &apparent_power->data);
    	has_power = true;
    	has_apparent_power = true;
	}

	if (metrology_fields & HAS_REACTIVE_POWER)
	{
    	double PAL1, PAL2, PAL3;
    	Metrology_Get_ReactivePower_NS(&PAL1, &PAL2, &PAL3);
    	create_metrology_values(&reactive_power->data, true, (float)PAL1, true, (float)PAL2, true, (float)PAL3);
    	create_present_reactive_power(reactive_power, true, &reactive_power->data);
    	has_power = true;
    	has_reactive_power = true;
	}

    if (has_power)
    {
    	create_present_power(present_power, has_active_power, active_power, has_reactive_power, reactive_power, has_apparent_power, apparent_power);
    }

    if (metrology_fields & HAS_POWER_DIRECTION)
    {
    	Metrology_Get_PowerDirection_NS(power_direction);

    	has_power_direction = true;
    }

    create_metrology_all_message(metrology, true, which_type, has_current, present_current, has_voltage, present_voltage, has_power,
    		present_power, has_power_direction, *power_direction);
}


static void Convert_Status_To_MessageStatus(status_t sdk_status, MessageStatus *status)
{
	switch (sdk_status)
	{
	case kStatus_Success:
		*status = MessageHandler_Success;
		break;
	case kStatus_Fail:
		*status = MessageHandler_Fail;
		break;
	case kStatus_InvalidArgument:
	case kStatus_NoData:
	case kStatus_OutOfRange:
		*status = MessageHandler_InvalidParameter;
		break;
	default:
		*status = MessageHandler_Fail;
	}
}

MessageStatus Emeter_AsyncSend(command_id_t cmd_id)
{
	MessageStatus message_status = MessageHandler_Success;
	status_t status_sdk = kStatus_Success;
	e_meter_message_crc_t *msg_crc = MessagePool_Acquire();
	if (msg_crc == NULL)
	{
		return MessageHandler_Fail;
	}

	request_t *request = &msg_crc->message.request;
	request->command_id = cmd_id;

	switch (cmd_id)
	{
	case COMMAND_ID_SET_METROLOGY_ALL:
		Process_GenerateMetrology(&request->request.metrology, &request->which_request, HAS_ALL);
		break;
	case COMMAND_ID_SET_CP_STATE:
		request->which_request = REQUEST_CP_STATE_TAG;
		request->request.cp_state = EVSE_Get_ControlPilot_NS();
		break;
	case COMMAND_ID_SET_PP_STATE:
		request->which_request = REQUEST_PP_STATE_TAG;
		request->request.pp_state = EVSE_Get_ProximityPilot_NS();
		break;
	case COMMAND_ID_SET_CAR_PLUGGED_IN:
		request->which_request = REQUEST_NO_DATA_TAG;
		break;
	case COMMAND_ID_SET_CAR_POWER_REQUEST:
		request->which_request = REQUEST_NO_DATA_TAG;
		break;
	case COMMAND_ID_SET_HEARTBEAT:
	{
		fault_value_t faults;
		request->which_request = REQUEST_HEARTBEAT_TAG;
		status_sdk = EVSE_Get_FaultNS(&faults);
		if (status_sdk == kStatus_Success)
		{
			if ((faults.class_b_fault != 0) || (faults.app_fault !=0))
			{
				request->request.heartbeat.has_fault_value = true;
				request->request.heartbeat.fault_value = faults;
			}
			else
			{
				request->request.heartbeat.has_fault_value = false;
			}
		}

		Convert_Status_To_MessageStatus(status_sdk, &message_status);
	}
		break;
	case COMMAND_ID_SET_ENTER_LPM:
		request->which_request = REQUEST_LPM_STATE_TAG;
		request->request.lpm_state = LPM_STATE_EXIT_LPM;
		break;
	case COMMAND_ID_SET_GFCI:
		request->which_request = REQUEST_GFCI_STATE_TAG;
    	status_sdk = EVSE_Get_GFCIPresent_NS(&request->request.gfci_state);
    	Convert_Status_To_MessageStatus(status_sdk, &message_status);
		break;
	case COMMAND_ID_SET_FAULT_VALUE:
		request->which_request = REQUEST_FAULT_VALUE_TAG;
    	status_sdk = EVSE_Get_FaultNS(&request->request.fault_value);
    	Convert_Status_To_MessageStatus(status_sdk, &message_status);
		break;
	case COMMAND_ID_SET_BOOT_COMPLET:
		request->which_request = REQUEST_NO_DATA_TAG;
		break;
	case COMMAND_ID_SET_EMERGENCY_PRESSED:
		request->which_request = REQUEST_NO_DATA_TAG;
		break;
	default:
		message_status = MessageHandler_Fail;
		break;
	}

	if (MessageHandler_Success == message_status)
	{
		MessageBuilder_PrepareMessage(msg_crc, PAYLOAD_EMETER_REQUEST, DEVICE_TYPE);
		MessageTransport_Send(msg_crc);
	}

	MessagePool_Release(msg_crc);

	return message_status;
}

static MessageStatus Request_Callback(const uint16_t msg_id, const request_t *req, respond_t *respond)
{
	MessageStatus status = MessageHandler_Success;
	status_t status_sdk = kStatus_Success;

	if ((respond == NULL) || (req == NULL))
	{
		return MessageHandler_InvalidParameter;
	}
	respond->which_respond = RESPOND_NO_DATA_TAG;

	uint32_t metrology_fields = 0;
	switch (req->command_id) {
	    case COMMAND_ID_INVALID_COMMAND:
	        // Handle invalid command
	        break;

	    // Handle metrology commands
	    case COMMAND_ID_GET_ENERGY_INDEX:
	    	metrology_fields = HAS_METROLOGY_INDEX;
	    	break;
	    case COMMAND_ID_GET_METROLOGY_ALL:
	    	metrology_fields = HAS_ALL;
	    	break;
	    case COMMAND_ID_GET_PRESENT_POWER:
	    	metrology_fields = HAS_REACTIVE_POWER | HAS_ACTIVE_POWER | HAS_APPARENT_POWER;
	    	break;
	    case COMMAND_ID_GET_PRESENT_VOLTAGE:
	    	metrology_fields = HAS_VOLTAGE;
	    	break;
	    case COMMAND_ID_GET_PRESENT_CURRENT:
	    	metrology_fields = HAS_CURRENT;
	    	break;
	    case COMMAND_ID_GET_PRESENT_ACTIVE_POWER:
	    	metrology_fields = HAS_ACTIVE_POWER;
			break;
	    case COMMAND_ID_GET_PRESENT_REACTIVE_POWER:
	    	metrology_fields = HAS_REACTIVE_POWER;
			break;
	    case COMMAND_ID_GET_PRESENT_APPARENT_POWER:
	    	metrology_fields = HAS_APPARENT_POWER;
			break;
	    case COMMAND_ID_GET_POWER_DIRECTION:
	    	metrology_fields = HAS_POWER_DIRECTION;
	    	break;
	    // State Commands
	    case COMMAND_ID_GET_PP_STATE:
	    	//TODO
	    	respond->which_respond = RESPOND_PP_STATE_TAG;
	    	respond->respond.pp_state = EVSE_Get_ProximityPilot_NS();
	    	break;
	    case COMMAND_ID_GET_CP_STATE:
	    	respond->which_respond = RESPOND_CP_STATE_TAG;
	    	respond->respond.cp_state = EVSE_Get_ControlPilot_NS();
	    	break;
	    case COMMAND_ID_GET_GFCI_STATE:
	    	respond->which_respond = RESPOND_GFCI_STATE_TAG;
    		status_sdk = EVSE_Get_GFCIPresent_NS(&respond->respond.gfci_state);
    		Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    case COMMAND_ID_GET_CP_VALUE:
	    	respond->which_respond = RESPOND_CP_VALUE_TAG;
	    	respond->respond.cp_value = EVSE_Get_ControlPilotRawValue_NS();
	        break;

	    // PWM and Relay Commands
	    case COMMAND_ID_GET_PWM:
	    	respond->which_respond = RESPOND_PWM_VALUE_TAG;
	    	EVSE_Get_PWM_NS(&respond->respond.pwm_value);
	    	break;
	    case COMMAND_ID_SET_PWM:
	    	if (req->which_request == REQUEST_PWM_VALUE_TAG)
	    	{
	    		status_sdk = EVSE_Set_PWM_NS(req->request.pwm_value);
	    		Convert_Status_To_MessageStatus(status_sdk, &status);
	    	}
	    	respond->which_respond = RESPOND_NO_DATA_TAG;
	    	break;
	    case COMMAND_ID_GET_PWM_MS:
	    	respond->which_respond = RESPOND_PWM_MS_VALUE_TAG;
	    	EVSE_Get_PWM_Ms_NS(&respond->respond.pwm_ms_value);
	    	break;
	    case COMMAND_ID_SET_PWM_MS:
	    	if (req->which_request == REQUEST_PWM_MS_VALUE_TAG)
	    	{
	    		status_sdk = EVSE_Set_PWM_Ms_NS(req->request.pwm_ms_value);
	    		Convert_Status_To_MessageStatus(status_sdk, &status);
	    	}
	    	respond->which_respond = RESPOND_NO_DATA_TAG;
	    	break;
	    case COMMAND_ID_GET_RELAY_STATE:
	    	respond->which_respond = RESPOND_RELAY_STATE_TAG;

    		status_sdk = EVSE_Get_Relay_NS(&respond->respond.relay_state);
    		Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    case COMMAND_ID_SET_RELAY_STATE:
	        // Handle PWM and relay commands
	    	if (req->which_request == REQUEST_RELAY_STATE_TAG)
	    	{
	    		status_sdk = EVSE_Set_Relay_NS(req->request.relay_state);
	    		Convert_Status_To_MessageStatus(status_sdk, &status);
	    	}
	    	respond->which_respond = RESPOND_NO_DATA_TAG;
	        break;

	    // Version Commands
	    case COMMAND_ID_GET_SW_VERSION:
	    	respond->which_respond = RESPOND_SW_VERSION_TAG;
	    	respond->respond.sw_version.hotfix = APP_VERSION_HOTFIX;
	    	respond->respond.sw_version.major = APP_VERSION_MAJOR;
	    	respond->respond.sw_version.minor = APP_VERSION_MINOR;
	    	break;
	    case COMMAND_ID_GET_HW_VERSION:
	    	respond->which_respond = RESPOND_HW_VERSION_TAG;
	    	respond->respond.hw_version.version = BOARD_HW_VERSION;
	    	break;
	    case COMMAND_ID_GET_TIMESTAMP:
	    	respond->which_respond = RESPOND_TIMESTAMP_TAG;
	    	respond->respond.timestamp.unix_time = Get_UnixTimeNS();
	    	respond->respond.timestamp.boot_time = 0;

	    	break;
	    case COMMAND_ID_SET_TIMESTAMP:
	        // Handle version commands
	    	if (req->which_request == REQUEST_UNIX_TIME_TAG)
	    	{
	    		Set_UnixTimeNS(req->request.unix_time);
	    	}
	    	respond->which_respond = RESPOND_NO_DATA_TAG;
	        break;

	    // Enable/Charge Commands
	    case COMMAND_ID_GET_ALLOW_CHARGE:
	    	respond->which_respond = RESPOND_ALLOW_CHARGE_TAG;
	    	status_sdk = EVSE_Get_ChargeReadinessNS(&respond->respond.allow_charge);
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    case COMMAND_ID_SET_ALLOW_CHARGE:
	    	respond->which_respond = RESPOND_NO_DATA_TAG;
	    	status_sdk = EVSE_Set_ChargeReadinessNS(req->request.allow_charge);
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    case COMMAND_ID_GET_CHARGE_STATE:
	    	respond->which_respond = RESPOND_CHARGE_STATE_TAG;
	    	status_sdk = EVSE_Get_ChargeProcessNS(&respond->respond.charge_state);
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    case COMMAND_ID_SET_CHARGE_STATE:
	        // Handle enable/charge commands
	    	respond->which_respond = RESPOND_NO_DATA_TAG;
	    	status_sdk = EVSE_Set_ChargeProcessNS(req->request.charge_state);
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	        break;

	    // Faults and Limits Commands
	    case COMMAND_ID_GET_FAULT_VALUE:
	    	respond->which_respond = RESPOND_FAULT_VALUE_TAG;
	    	status_sdk = EVSE_Get_FaultNS(&respond->respond.fault_value);
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    case COMMAND_ID_GET_POWER_HIGH_LIMIT:
	    case COMMAND_ID_SET_POWER_HIGH_LIMIT:
	    case COMMAND_ID_GET_CURRENT_HIGH_LIMIT:
	    case COMMAND_ID_SET_CURRENT_HIGH_LIMIT:
	    case COMMAND_ID_GET_VOLTAGE_HIGH_LIMIT:
	    case COMMAND_ID_SET_VOLTAGE_HIGH_LIMIT:
	    case COMMAND_ID_GET_VOLTAGE_LOW_LIMIT:
	    case COMMAND_ID_SET_VOLTAGE_LOW_LIMIT:
	    case COMMAND_ID_GET_NOMINAL_CURRENT:
	    case COMMAND_ID_SET_NOMINAL_CURRENT:
	        // Handle faults and limits commands
	    	status = MessageHandler_Fail;
	        break;
	    case COMMAND_ID_GET_FAULT_DETAILED_CLASS_B:
	    	respond->which_respond = RESPOND_CLASS_B_DETAILED_FAULTS_TAG;
	    	status_sdk = EVSE_Get_ClassB_Fault_DetailedNS(&respond->respond.class_b_detailed_faults);
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    case COMMAND_ID_GET_FAULT_DETAILED_APP:
	    	respond->which_respond = RESPOND_APP_DETAILED_FAULTS_TAG;
	    	status_sdk = EVSE_Get_App_Fault_DetailedNS(&respond->respond.app_detailed_faults);
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    case COMMAND_ID_SET_CLEAR_FAULTS:
	    	respond->which_respond = RESPOND_NO_DATA_TAG;
	    	/* This should be called with caution */
	    	status_sdk = EVSE_ClearFaultsNS();
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	    	break;
	    // Control Mode and Advertise Commands
	    case COMMAND_ID_GET_CONTROL_MODE:
	    case COMMAND_ID_SET_CONTROL_MODE:
	    case COMMAND_ID_GET_ENABLE_ADVERTISE:
	    case COMMAND_ID_SET_ENABLE_ADVERTISE:
	    	status = MessageHandler_Fail;
	    	break;
	    case COMMAND_ID_GET_ADVERTISE_FREQ:
	    {
	    	respond->which_respond = RESPOND_ADVERTISE_FREQ_TAG;
	    	respond->respond.advertise_freq = GetHeartBeat_Period();
	    }
	    break;
	    case COMMAND_ID_SET_ADVERTISE_FREQ:
	    {
	    	SetHeartBeat_Period(req->request.advertise_freq);
	    	respond->which_respond = RESPOND_NO_DATA_TAG;
	        // Handle control mode and advertise commands
	    }
	    break;

	    // Temperature Commands
	    case COMMAND_ID_GET_TEMPERATURE:
	        // Handle temperature command
	    	respond->which_respond = RESPOND_TEMPERATURE_TAG;
	    	status_sdk = EVSE_Get_Temperature_NS(&respond->respond.temperature);
	    	Convert_Status_To_MessageStatus(status_sdk, &status);
	        break;

	    // System Commands
	    case COMMAND_ID_RESET:
	    {

	    }
	    case COMMAND_ID_FIRMWARE_UPDATE:
	    case COMMAND_ID_FIRMWARE_DOWNLOAD:
	        // Handle system commands
	        break;

	    default:
	        // Handle unknown command
	    	status = MessageHandler_NotImplemented;
	        break;
	}

	if (req->command_id < COMMAND_ID_GET_METROLOGY_LAST && req->command_id >= COMMAND_ID_GET_METROLOGY_ALL)
	{
		Process_GenerateMetrology(&respond->respond.metrology, &respond->which_respond, metrology_fields);
	}

	return status;
}

static MessageStatus Respond_Callback(const uint16_t msg_id, const uint16_t correlation_id, const respond_t *rsp)
{
	MessageStatus status = MessageHandler_Success;
	/* can handle retransmision */
	return status;
}

void Communication_Init()
{
	MessageHandlerCallbacks communication_callback = {
			.on_request = Request_Callback,
			.on_respond = Respond_Callback,
	};
	MessageHandler_Init(&communication_callback, DEVICE_TYPE);
	Uart_ModuleInit();
}

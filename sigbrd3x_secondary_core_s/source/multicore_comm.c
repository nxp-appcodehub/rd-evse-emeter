/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "app.h"
#include "mcmgr.h"
#include "rpmsg_lite.h"
#include "ClassB_selftests.h"
#include "FuSa_control.h"
#include "multicore_comm.h"
#include "multicore_comm_priv.h"
/*******************************************************************************
 * Defines
 ******************************************************************************/

#define APP_RPMSG_READY_EVENT_DATA    (1U)
#define APP_RPMSG_EP_READY_EVENT_DATA (2U)

/*******************************************************************************
 * Variables
 ******************************************************************************/

struct rpmsg_lite_instance *rpmsg_lite_instance_s;
struct rpmsg_lite_instance rpmsg_lite_ctxt_s;
struct rpmsg_lite_ept_static_context my_ept_context_s;
struct rpmsg_lite_endpoint *my_ept_s;
static uint32_t remote_ept_addr;

EVSE_DATA_PTR evse_data;
/*******************************************************************************
 * Code
 ******************************************************************************/

static void EVSE_Set_RelayStateRequest(const relay_state_t state)
{

	if (RELAY_STATE_RELAY_CLOSED == state)
	{
		App_SetCharge(1);
	}
	else if (RELAY_STATE_RELAY_OPEN == state)
	{
		App_SetCharge(0);
	}
}

static void Init_EVSE_Data(EVSE_DATA_PTR evse_data)
{
	evse_data->control_pilot_raw_value.cp_value = 0;
	evse_data->control_pilot_state = CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_F;
	evse_data->fault_values.app_fault = 0;
	evse_data->fault_values.class_b_fault = 0;
	evse_data->gfci_state.gfci_state = 0;
	evse_data->proximity_pilot_state = PROXIMITY_PILOT_STATE_PROXIMITY_PILOT_UNPLUGGED;
	evse_data->pwm_ms_raw_value.pwm_value = 0;
	evse_data->pwm_raw_value.pwm_value = 0.0f;
	evse_data->relay_state = RELAY_STATE_RELAY_OPEN;
	evse_data->temperature.tmp = 0.0f;
	evse_data->allow_charge = ALLOW_CHARGE_CHARGE_ENABLE;
	evse_data->charge_state = CHARGING_PROCESS_INVALID_CHARGING_PROCESS;
	EVSE_ChargingStateMachine(CHARGING_PROCESS_IDLE);
}

/* Callback for RPMSG received. This happens in the IRQ context */
static int32_t my_ept_read_cb(void *payload, uint32_t payload_len, uint32_t src, void *priv)
{
    multicore_message_ptr_t payload_cast = (multicore_message_ptr_t)payload;

    if (COMMAND_ID_SET_BOOT_COMPLET == payload_cast->cmd_id)
    {
        /* First time the primary core will send the evse_data and
         * then it will send the remote endpoint address
         */

        if (NULL == evse_data)
        {
            evse_data = (EVSE_DATA_PTR)payload_cast->DATA;
        }
        else
        {
            remote_ept_addr = payload_cast->DATA;
        }
    }
    else if (COMMAND_ID_SET_HEARTBEAT == payload_cast->cmd_id)
    {
        FsHeartbeatReset();
    }
    else if (COMMAND_ID_SET_PWM == payload_cast->cmd_id)
    {
        // Do something, you must.
    	uint16_t pwm_ms = ((float)payload_cast->DATA) * 10;
    	EVSE_Set_PWM_Raw_Value((float)payload_cast->DATA);
    	EVSE_Set_PWM_MS_Raw_Value(pwm_ms);
    	AppCP_UpdateDutyCycle(pwm_ms);
    }
    else if (COMMAND_ID_SET_PWM_MS == payload_cast->cmd_id)
    {
        // Handle PWM_MS, you will.
    	EVSE_Set_PWM_Raw_Value(((float)payload_cast->DATA) / 10);
    	EVSE_Set_PWM_MS_Raw_Value((uint16_t)payload_cast->DATA);
    	AppCP_UpdateDutyCycle((uint16_t)payload_cast->DATA);
    }
    else if (COMMAND_ID_SET_RELAY_STATE == payload_cast->cmd_id)
    {
    	relay_state_t relay_state = (relay_state_t)payload_cast->DATA;
    	// Handle Relay State change
    	/* TODO relay stuff */
    	EVSE_Set_Relay_State(relay_state);
    }
    else if (COMMAND_ID_GET_TEMPERATURE == payload_cast->cmd_id)
    {
    	// Handle Temperature Get
    	FsTemperatureReset();
    	SetTemperature((uint16_t)payload_cast->DATA);
    	EVSE_Set_Temperature((uint16_t)payload_cast->DATA);
    }
    else if (COMMAND_ID_SET_ALLOW_CHARGE == payload_cast->cmd_id)
    {
    	allow_charge_t charge_readiness = (allow_charge_t)payload_cast->DATA;
    	EVSE_Set_ChargeReadines(charge_readiness);
    }
    else if (COMMAND_ID_SET_CHARGE_STATE == payload_cast->cmd_id)
    {
    	charging_process_t charging_process = (charging_process_t)payload_cast->DATA;
    	EVSE_ChargingStateMachine(charging_process);
    }
    else if (COMMAND_ID_SET_CLEAR_FAULTS == payload_cast->cmd_id)
    {
    	App_ClearFaults();
    }

    return RL_RELEASE;
}

static void RPMsgRemoteReadyEventHandler(mcmgr_core_t coreNum, uint16_t eventData, void *context)
{
    uint16_t *data = (uint16_t *)context;
    *data = eventData;
}

static void EVSE_Set_AppFaults_Detailed(const uint32_t app_faults)
{
	uint8_t count = 0;
	uint8_t max_faults = sizeof(evse_data->app_faults.faults)/sizeof(app_fault_type_t);
	app_fault_type_t *faults = evse_data->app_faults.faults;

    if ((app_faults & FS_FAULT_OVERCURRENT_PH1) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_OVERCURRENT_PH1;
    if ((app_faults & FS_FAULT_OVERCURRENT_PH2) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_OVERCURRENT_PH2;
    if ((app_faults & FS_FAULT_OVERCURRENT_PH3) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_OVERCURRENT_PH3;
    if ((app_faults & FS_FAULT_THD) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_THD;
    if ((app_faults & FS_FAULT_OVERVOLTAGE_PH1) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_OVERVOLTAGE_PH1;
    if ((app_faults & FS_FAULT_OVERVOLTAGE_PH2) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_OVERVOLTAGE_PH2;
    if ((app_faults & FS_FAULT_OVERVOLTAGE_PH3) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_OVERVOLTAGE_PH3;
    if ((app_faults & FS_FAULT_CMP) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_CMP;
    if ((app_faults & FS_FAULT_UNDERVOLTAGE_PH1) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_UNDERVOLTAGE_PH1;
    if ((app_faults & FS_FAULT_UNDERVOLTAGE_PH2) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_UNDERVOLTAGE_PH2;
    if ((app_faults & FS_FAULT_UNDERVOLTAGE_PH3) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_UNDERVOLTAGE_PH3;
    if ((app_faults & FS_FAULT_EMSTOP) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_EMSTOP;
    if ((app_faults & FS_FAULT_TEMP) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_TEMP;
    if ((app_faults & FS_FAULT_MIRROR) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_MIRROR;
    if ((app_faults & FS_FAULT_12V) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_RELAY_12_V;
    if ((app_faults & FS_FAULT_CLASS_B) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_CLASS_B;
    if ((app_faults & FS_FAULT_TEMP_COM) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_TEMP_COM;
    if ((app_faults & FS_FAULT_GFCI) && count < max_faults)
        faults[count++] = APP_FAULT_TYPE_GFCI_APP;

    evse_data->app_faults.faults_count = count;

}
static void EVSE_Set_ClassBFaults_Detailed(const uint32_t classB_faults)
{
	uint8_t faults_count = 0;
	uint8_t max_faults = sizeof(evse_data->classb_faults.faults)/sizeof(class_b_fault_type_t);
	class_b_fault_type_t *faults = evse_data->classb_faults.faults;

	if ((classB_faults & CPU_TEST_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CPU_TEST;
	if ((classB_faults & FLASH_TEST_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_FLASH_TEST;
	if ((classB_faults & RAM_TEST_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_RAM_TEST;
	if ((classB_faults & STACK_TEST_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_STACK_TEST;
	if ((classB_faults & CLOCK_TEST_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CLOCK_TEST;
	if ((classB_faults & PC_TEST_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_PC_TEST;
	if ((classB_faults & CPU_PRIMASK_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CPU_PRIMASK;
	if ((classB_faults & CPU_REGISTERS_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CPU_REGISTERS;
	if ((classB_faults & CPU_NONSTACKED_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CPU_NONSTACKED;
	if ((classB_faults & CPU_CONTROL_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CPU_CONTROL;
	if ((classB_faults & CPU_SPECIAL_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CPU_SPECIAL;
	if ((classB_faults & CPU_FLOAT_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CPU_FLOAT;
	if ((classB_faults & ADC_FIFO_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_ADC_FIFO;
	if ((classB_faults & ADC_BAND_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_ADC_BAND;
	if ((classB_faults & ADC_RED_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_ADC_RED;
	if ((classB_faults & WDOG_TEST_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_WDOG_TEST;
	if ((classB_faults & CLOCK_FI_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_CLOCK_FI;
	if ((classB_faults & INTM_CTIM_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_INTM_CTIM;
	if ((classB_faults & INTM_ADC_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_INTM_ADC;
	if ((classB_faults & ECC_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_ECC;
	if ((classB_faults & MAIN_FLOW_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_MAIN_FLOW;
	if ((classB_faults & FAST_FLOW_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_FAST_FLOW;
	if ((classB_faults & SLOW_FLOW_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_SLOW_FLOW;
	if ((classB_faults & ISR_TIMING_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_ISR_TIMING;
	if ((classB_faults & PWM_FI_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_PWM_FI;
	if ((classB_faults & HEARTBEAT_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_HEARTBEAT;
	if ((classB_faults & RESET_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_RESET_FAULT;
	if ((classB_faults & FS_APP_ERROR) && faults_count < max_faults)
	    faults[faults_count++] = CLASS_B_FAULT_TYPE_FS_APP;

	evse_data->classb_faults.faults_count = faults_count;
}

void EVSE_ChargingStateMachine(const charging_process_t new_charging_state)
{
 	if ((new_charging_state == evse_data->charge_state) || (new_charging_state == CHARGING_PROCESS_INVALID_CHARGING_PROCESS))
	{
		return;
	}

	if ((new_charging_state == CHARGING_PROCESS_START_CHARGE) && (evse_data->charge_state != CHARGING_PROCESS_CHARGING))
	{
		/* Start charging */
		EVSE_Set_RelayStateRequest(RELAY_STATE_RELAY_CLOSED);
	}
	else if ((new_charging_state == CHARGING_PROCESS_START_DISCHARGE) && (evse_data->charge_state != CHARGING_PROCESS_DISCHARGING))
	{
		/* Start charging */
		EVSE_Set_RelayStateRequest(RELAY_STATE_RELAY_CLOSED);
	}
	else if ((new_charging_state == CHARGING_PROCESS_STOP_CHARGE) && (evse_data->charge_state != CHARGING_PROCESS_IDLE))
	{
		/* Stop charging */
		EVSE_Set_RelayStateRequest(RELAY_STATE_RELAY_OPEN);
	}
	else if ((new_charging_state == CHARGING_PROCESS_STOP_DISCHARGE) && (evse_data->charge_state != CHARGING_PROCESS_IDLE))
	{
		/* Stop charging */
		EVSE_Set_RelayStateRequest(RELAY_STATE_RELAY_OPEN);
	}
	else if (new_charging_state == CHARGING_PROCESS_CHARGING)
	{
		EVSE_Set_Relay_State(RELAY_STATE_RELAY_CLOSED);
	}
	else if (new_charging_state == CHARGING_PROCESS_IDLE)
	{
		EVSE_Set_Relay_State(RELAY_STATE_RELAY_OPEN);
	}
	else if ((evse_data->charge_state == CHARGING_PROCESS_IDLE) || (evse_data->charge_state == CHARGING_PROCESS_START_CHARGE))
	{
	}
	else if (evse_data->charge_state == CHARGING_PROCESS_START_DISCHARGE)
	{

	}
	else
	{
		return;
	}

	evse_data->charge_state = new_charging_state;
}

void EVSE_Set_ChargeReadines(const allow_charge_t charge_readiness)
{
	if (charge_readiness == ALLOW_CHARGE_INVALID_CHARGE_READINESS)
		return;

	evse_data->allow_charge = charge_readiness;
	if (charge_readiness == ALLOW_CHARGE_CHARGE_DISABLE)
	{
		App_SetChargeBlocker(1);
	}
	else if (charge_readiness == ALLOW_CHARGE_CHARGE_ENABLE)
	{
		App_SetChargeBlocker(0);
	}
}

void EVSE_Set_Temperature(const uint16_t tmp)
{
	evse_data->temperature.tmp = 0.0625f * (tmp>>4);
}

void EVSE_Set_GFCI_State(const uint32_t gfci_state)
{
    evse_data->gfci_state.gfci_state = gfci_state;
    Async_SendMulticoreMessage(COMMAND_ID_SET_GFCI, gfci_state);
}

void EVSE_Set_Fault_Values(const uint32_t classB_faults, const uint32_t app_faults)
{
    evse_data->fault_values.class_b_fault = classB_faults;
    evse_data->fault_values.app_fault     = app_faults;
    EVSE_Set_ClassBFaults_Detailed(classB_faults);
    EVSE_Set_AppFaults_Detailed(app_faults);
    Async_SendMulticoreMessage(COMMAND_ID_SET_FAULT_VALUE, 0);
}

void EVSE_Set_PWM_Raw_Value(const float value)
{
    evse_data->pwm_raw_value.pwm_value = value;
}

void EVSE_Set_PWM_MS_Raw_Value(const uint32_t value)
{
    evse_data->pwm_ms_raw_value.pwm_value = value;
}

void EVSE_Set_Relay_State(const relay_state_t state)
{
    evse_data->relay_state = state;
}

void EVSE_Set_CP_Raw(const uint32_t cp_value)
{
	evse_data->control_pilot_raw_value.cp_value = cp_value;
}

void EVSE_Set_CP_State(const control_pilot_state_t cp_state)
{
	evse_data->control_pilot_state = cp_state;
	Async_SendMulticoreMessage(COMMAND_ID_SET_CP_STATE, cp_state);
}

void EVSE_Set_PP_State(const proximity_pilot_state_t pp_state)
{
	evse_data->proximity_pilot_state = pp_state;
	Async_SendMulticoreMessage(COMMAND_ID_SET_PP_STATE, pp_state);
}

void Async_SendMulticoreMessage(command_id_t cmd_id, uint32_t data)
{
	multicore_message_t msg;
	msg.cmd_id =  cmd_id;
	msg.DATA = data;
	if (remote_ept_addr != 0)
	{
		rpmsg_lite_send(rpmsg_lite_instance_s, my_ept_s, REMOTE_EPT_ADDR, (char *)&msg, sizeof(multicore_message_t),
		                         RL_BLOCK);
	}
}

void Init_MulticoreCommunication()
{
	volatile uint16_t RPMsgRemoteReadyEventData = 0;
    uint32_t startupData;
    mcmgr_status_t status;

    /* Initialize MCMGR before calling its API */
    (void)MCMGR_Init();
    /* Get the startup data */
    do
    {
        status = MCMGR_GetStartupData(kMCMGR_Core0, &startupData);
    } while (status != kStatus_MCMGR_Success);

    /* Register the application event before starting the secondary core */
    (void)MCMGR_RegisterEvent(kMCMGR_RemoteApplicationEvent, RPMsgRemoteReadyEventHandler,
                              (void *)&RPMsgRemoteReadyEventData);

    rpmsg_lite_instance_s
		= rpmsg_lite_remote_init((void *)(char *)startupData, RPMSG_LITE_LINK_ID, RL_NO_FLAGS, &rpmsg_lite_ctxt_s);

    /* Signal the other core we are ready by triggering the event and passing the APP_RPMSG_READY_EVENT_DATA */
    (void)MCMGR_TriggerEvent(kMCMGR_Core0, kMCMGR_RemoteApplicationEvent, APP_RPMSG_READY_EVENT_DATA);

    rpmsg_lite_wait_for_link_up(rpmsg_lite_instance_s, RL_BLOCK);

    my_ept_s = rpmsg_lite_create_ept(rpmsg_lite_instance_s, LOCAL_EPT_ADDR, my_ept_read_cb, NULL,
    		&my_ept_context_s);

    /* Signal the other core the endpoint has been created by triggering the event and passing the
     * APP_RPMSG_READY_EP_EVENT_DATA */
    (void)MCMGR_TriggerEvent(kMCMGR_Core0, kMCMGR_RemoteApplicationEvent, APP_RPMSG_EP_READY_EVENT_DATA);
    /* wait to receive the boot messages */
    while ((remote_ept_addr == 0) && (evse_data == NULL));
    Init_EVSE_Data(evse_data);
}

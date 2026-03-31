/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "app.h"
#include "fsl_common.h"
#include "mcmgr.h"
#include "rpmsg_lite.h"
#include "multicore_comm_priv.h"
#include "multicore_comm.h"
#include "types.pb.h"

#include "veneer_table_evse.h"
/*******************************************************************************
 * Defines
 ******************************************************************************/

#define APP_RPMSG_READY_EVENT_DATA    (1U)
#define APP_RPMSG_EP_READY_EVENT_DATA (2U)
#define COMMUNICATION_QUEUE_SIZE 5


#if defined(__ICCARM__) /* IAR Workbench */
#pragma location = "rpmsg_sh_mem_section"
char rpmsg_lite_base[SH_MEM_TOTAL_SIZE];
#elif defined(__GNUC__)
char rpmsg_lite_base[SH_MEM_TOTAL_SIZE] __attribute__((section(".noinit.$rpmsg_sh_mem")));
#elif defined(__CC_ARM) || (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)) /* Keil MDK */
char rpmsg_lite_base[SH_MEM_TOTAL_SIZE] __attribute__((section("rpmsg_sh_mem_section")));
#else
#error "RPMsg: Please provide your definition of rpmsg_lite_base[]!"
#endif

typedef struct comm_queue {
    command_id_t cmd_id;
    uint32_t data;
} comm_queue_element_t;

/*******************************************************************************
 * Variables
 ******************************************************************************/
static volatile const EVSE_DATA_T evse_data __attribute__((section(".bss.$rpmsg_sh_mem")));
static comm_queue_element_t s_CommunicationQueue[COMMUNICATION_QUEUE_SIZE];

struct rpmsg_lite_instance *rpmsg_lite_instance_s;
struct rpmsg_lite_instance rpmsg_lite_ctxt_s;
volatile uint16_t RPMsgRemoteReadyEventData = 0;
struct rpmsg_lite_ept_static_context my_ept_context_s;
struct rpmsg_lite_endpoint *my_ept_s;
static uint8_t queue_count = 0;

/*******************************************************************************
 * Code
 ******************************************************************************/

charging_process_t get_charging_state(void)
{
	return evse_data.charge_state;
}

allow_charge_t get_charge_readiness(void)
{
	return evse_data.allow_charge;
}

temperature_t get_temperature(void)
{
	return evse_data.temperature;
}

control_pilot_state_t get_control_pilot_state(void) {
    return evse_data.control_pilot_state;
}

control_pilot_value_t get_control_pilot_raw_value(void) {
    return evse_data.control_pilot_raw_value;
}

proximity_pilot_state_t get_proximity_pilot_state(void) {
    return evse_data.proximity_pilot_state;
}

gfci_state_t get_gfci_state(void) {
    return evse_data.gfci_state;
}

fault_value_t get_fault_values(void) {
    return evse_data.fault_values;
}

void get_classb_faults(class_b_detailed_faults_t *classb_faults)
{
	if (classb_faults)
	{
		memcpy(classb_faults, (const void*)&evse_data.classb_faults, sizeof(class_b_detailed_faults_t));
	}
}

void get_app_faults(app_detailed_faults_t *app_faults)
{
	if (app_faults)
	{
		memcpy(app_faults, (const void*)&evse_data.app_faults, sizeof(app_detailed_faults_t));
	}
}

pwm_value_t get_pwm_raw_value(void) {
    return evse_data.pwm_raw_value;
}

pwm_ms_value_t get_pwm_ms_raw_value(void) {
    return evse_data.pwm_ms_raw_value;
}

relay_state_t get_relay_state(void) {
    return evse_data.relay_state;
}

// Enqueue function
static int enqueue(command_id_t cmd_id, uint32_t data)
{
	static uint8_t queue_rear = 0;
    if (queue_count == COMMUNICATION_QUEUE_SIZE) {
        // Queue is full
        return -1;
    }
    uint32_t primask = DisableGlobalIRQ();
    s_CommunicationQueue[queue_rear].cmd_id = cmd_id;
    s_CommunicationQueue[queue_rear].data = data;
    queue_rear = (queue_rear + 1) % COMMUNICATION_QUEUE_SIZE;
    queue_count++;
    EnableGlobalIRQ(primask);
    return 0;
}

// Dequeue function
static int dequeue(comm_queue_element_t *out_msg)
{
	static uint8_t queue_front = 0;
	if (out_msg == NULL)
	{
		return -2;
	}

    if (queue_count == 0) {
        // Queue is empty
        return -1;
    }

    uint32_t primask = DisableGlobalIRQ();
    *out_msg = s_CommunicationQueue[queue_front];
    queue_front = (queue_front + 1) % COMMUNICATION_QUEUE_SIZE;
    queue_count--;
    EnableGlobalIRQ(primask);
    return 0;
}

/* This happends in the IRQ context */
static int32_t my_ept_read_cb(void *payload, uint32_t payload_len, uint32_t src, void *priv)
{
    multicore_message_ptr_t payload_cast = (multicore_message_ptr_t)payload;
    switch (payload_cast->cmd_id)
    {
    case COMMAND_ID_SET_CP_STATE:
    case COMMAND_ID_SET_PP_STATE:
    case COMMAND_ID_SET_CAR_PLUGGED_IN:
    case COMMAND_ID_SET_CAR_POWER_REQUEST:
    case COMMAND_ID_SET_HEARTBEAT:
    case COMMAND_ID_SET_GFCI:
    case COMMAND_ID_SET_FAULT_VALUE:
    case COMMAND_ID_SET_BOOT_COMPLET:
    case COMMAND_ID_SET_EMERGENCY_PRESSED:
    	EVSE_Set_EventAsync_S(payload_cast->cmd_id);
    	break;
    default:

    }

    return RL_RELEASE;
}

static void RPMsgRemoteReadyEventHandler(mcmgr_core_t coreNum, uint16_t eventData, void *context)
{
    uint16_t *data = (uint16_t *)context;
    *data = eventData;
}

void Async_SendMulticoreMessage(command_id_t cmd_id, uint32_t data)
{
	multicore_message_t msg;
	msg.cmd_id = cmd_id;
	msg.DATA = data;
	(void)rpmsg_lite_send(rpmsg_lite_instance_s, my_ept_s, REMOTE_EPT_ADDR, (char *)&msg, sizeof(multicore_message_t),
	                         RL_BLOCK);
}

int Async_SendMulticoreMessage_Queue(command_id_t cmd_id, uint32_t data)
{
	return enqueue(cmd_id, data);
}

void MulticoreCommunication_Process()
{
	comm_queue_element_t queue_element;

	while(dequeue(&queue_element) == 0)
	{
		Async_SendMulticoreMessage(queue_element.cmd_id, queue_element.data);
	}
}

void Init_MulticoreCommunication()
{

    /* Initialize MCMGR before calling its API */
    (void)MCMGR_Init();

    /* Register the application event before starting the secondary core */
    (void)MCMGR_RegisterEvent(kMCMGR_RemoteApplicationEvent, RPMsgRemoteReadyEventHandler,
                              (void *)&RPMsgRemoteReadyEventData);

   /* Boot Secondary core application */
   (void)MCMGR_StartCore(kMCMGR_Core1, (void *)(char *)CORE1_BOOT_ADDRESS, (uint32_t)rpmsg_lite_base,
                         kMCMGR_Start_Synchronous);

   /* Print the initial banner */
//    (void)PRINTF("\r\nRPMsg demo starts\r\n");
//    (void)PRINTF("\r\nData exchange in secure domain\r\n");

   /* Wait until the secondary core application signals the rpmsg remote has been initialized and is ready to
    * communicate. */
   while (APP_RPMSG_READY_EVENT_DATA != RPMsgRemoteReadyEventData)
   {
   };

   rpmsg_lite_instance_s =
       rpmsg_lite_master_init(rpmsg_lite_base, SH_MEM_TOTAL_SIZE, RPMSG_LITE_LINK_ID, RL_NO_FLAGS, &rpmsg_lite_ctxt_s);

   my_ept_s = rpmsg_lite_create_ept(rpmsg_lite_instance_s, LOCAL_EPT_ADDR, my_ept_read_cb, NULL,
                                    &my_ept_context_s);

   /* Wait until the secondary core application signals the rpmsg remote endpoint has been created. */
   while (APP_RPMSG_EP_READY_EVENT_DATA != RPMsgRemoteReadyEventData)
   {
   };

   Async_SendMulticoreMessage(COMMAND_ID_SET_BOOT_COMPLET, (uint32_t)&evse_data);
   Async_SendMulticoreMessage(COMMAND_ID_SET_BOOT_COMPLET, LOCAL_EPT_ADDR);

}

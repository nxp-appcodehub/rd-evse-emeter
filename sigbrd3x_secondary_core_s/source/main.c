/*
 * Copyright 2018-2023,2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "app.h"
#include "ClassB_selftests.h"
#include "FuSa_program_flow.h"
#include "FuSa_control.h"
#include "multicore_comm.h"
#include "fsl_lptmr.h"

#include "control_pilot.h"
#include "proximity_pilot.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* NON FUSA VARS */
uint32_t ui32LiveCnt;
/* FUSA VARS */
uint32_t ui32MainNodeCnt		VAR_BSS_LOC;
uint32_t ui32MainFlowFault		VAR_BSS_LOC;
uint32_t ui32MainFlowG			VAR_BSS_LOC;
uint32_t ui32MainFlowFi			VAR_BSS_LOC;


/*******************************************************************************
 * Prototypes
 ******************************************************************************/
extern volatile const sAdc1Result	sAdc1res;
extern volatile const uint32_t      ui32FsAppFaults;
/*******************************************************************************
 * Code
 ******************************************************************************/
static void ConvertFuSaStateToAppState(const uint32_t fusa_state, charging_process_t *app_state)
{
	if ((fusa_state == APP_INIT) || (fusa_state == APP_STOP) || (fusa_state == APP_ERROR))
	{
		*app_state = CHARGING_PROCESS_IDLE;
	}
	else if (fusa_state == APP_CHARGE)
	{
		*app_state = CHARGING_PROCESS_CHARGING;
	}
}

/* Called @1000 Hz */
void LPTMR_APP_HANDLER(void)
{
	LPTMR_ClearStatusFlags(APP_LPTMR_BASE, kLPTMR_TimerCompareFlag);
	static uint32_t ui32FsAPPFault_LocalCopy = 0;
	static uint32_t ui32FusaClassBError_LocalCopy = 0;
	static uint32_t ui32AppState_LocalCopy = 0;
	if ((ui32FsAPPFault_LocalCopy != ui32FsAppFaults) || (ui32FusaClassBError_LocalCopy != sFusaClassBcommon.ui32SafetyErrors))
	{
		/* Rise a general fault message */
		EVSE_Set_Fault_Values(sFusaClassBcommon.ui32SafetyErrors, ui32FsAppFaults);
		Async_SendMulticoreMessage(COMMAND_ID_SET_FAULT_VALUE, ui32FsGlobalFault);
	}

	if (ui32FusaClassBError_LocalCopy != sFusaClassBcommon.ui32SafetyErrors)
	{
		/* Get only new faults */
		ui32FusaClassBError_LocalCopy = sFusaClassBcommon.ui32SafetyErrors & (~ui32FusaClassBError_LocalCopy);
	}

	if (ui32FsAPPFault_LocalCopy != ui32FsAppFaults)
	{
		/* Get the difference errors from the last check */
		ui32FsAPPFault_LocalCopy = ui32FsAppFaults & (~ui32FsAPPFault_LocalCopy);
		if (ui32FsAPPFault_LocalCopy & FS_FAULT_EMSTOP)
		{
			Async_SendMulticoreMessage(COMMAND_ID_SET_EMERGENCY_PRESSED, 1);
		}
		if (ui32FsAPPFault_LocalCopy & FS_FAULT_GFCI)
		{
			EVSE_Set_GFCI_State(1);
			Async_SendMulticoreMessage(COMMAND_ID_SET_GFCI, 1);
		}
	}

	if (!(sFusaClassBcommon.ui32SafetyErrors & ADC_FIFO_ERROR))
	{
		control_pilot_state_t new_state;
		uint32_t info;
		EVSE_Set_CP_Raw((uint32_t)sAdc1res.ui16CpSense);
		CP_Process(sAdc1res.ui16CpSense, &new_state, &info);
		if (info & CP_INFOTYPE_STATE_CHANGED)
		{
			EVSE_Set_CP_State(new_state);
			if (info & CP_INFOTYPE_CAR_PLUGED_IN)
			{
				Async_SendMulticoreMessage(COMMAND_ID_SET_CAR_PLUGGED_IN, 1);
			}
			else if (info & CP_INFOTYPE_CAR_POWER_REQUEST)
			{
				Async_SendMulticoreMessage(COMMAND_ID_SET_CAR_POWER_REQUEST, 1);
			}
			else if (info & CP_INFOTYPE_CAR_REMOVED)
			{
				Async_SendMulticoreMessage(COMMAND_ID_SET_CAR_REMOVED, 1);
			}
		}
	}

	if (!(sFusaClassBcommon.ui32SafetyErrors & ADC_FIFO_ERROR))
	{
		proximity_pilot_state_t  new_state;
		PP_INFOTYPE info;
		PP_Process(sAdc1res.ui16PpSense, &new_state, &info);
		if (info == PP_INFOTYPE_STATE_CHANGED)
		{
			EVSE_Set_PP_State(new_state);
		}
	}

	const uint32_t ui32AppState_Current = App_GetAppState();

	charging_process_t charging_process = CHARGING_PROCESS_INVALID_CHARGING_PROCESS;
	ConvertFuSaStateToAppState(App_GetAppState(), &charging_process);
	EVSE_ChargingStateMachine(charging_process);

	ui32AppState_LocalCopy = ui32AppState_Current;
	ui32FsAPPFault_LocalCopy = ui32FsAppFaults;
	ui32FusaClassBError_LocalCopy = sFusaClassBcommon.ui32SafetyErrors;
}

/*!
 * @brief Main function
 */
int main(void)
{
	FsVarInit();
    FsClearGlobalFault();
    FsWatchdogTest();
    FS_WD_REFRESH;
    FsFlowInit(&ui32MainFlowG, NODE_MAIN_1, &ui32MainNodeCnt);
    /* Skipping NODE_MAIN_2 must cause injected fault */
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_3);
    /* Flow mechanism check */

    FsFlowCheckEnd(&ui32MainFlowFault, MAIN_FLOW_ERROR, &ui32MainFlowFi);
    /* Normal flow check mode */
    FsFlowInit(&ui32MainFlowG, NODE_MAIN_1, &ui32MainNodeCnt);

    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_2);
    FsResetCheck();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_3);
    FsPeriphInit();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_6);
#if PWM_FAULT_FI_ENABLE
    FsPwmFaultTestAr();
#endif
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_9);
#if AR_FUSA_ENABLE
    FsCpuTestAr();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_24);
    FsMemTestAr();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_30);
#endif
    FsPeriphInitArt();
    FS_WD_REFRESH;
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_33);
    FMSTR_Init();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_34);
    FsMemTestRtInit();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_35);
    FsIsrXcheckInit();
#if MAIN_FLOW_ENABLE
    FsFlowCheckEnd(&ui32MainFlowFault, MAIN_FLOW_ERROR,&ui32MainFlowFi);
#endif

    Init_MulticoreCommunication();
    FS_WD_REFRESH;

    FS_START_SLOW_LOOP;
	ADC0->CTRL |= ADC_CTRL_RSTFIFO0_MASK;	/* Reset FIFO 0 */
	ADC0->CTRL |= ADC_CTRL_RSTFIFO1_MASK;	/* Reset FIFO 1 */
	ADC1->CTRL |= ADC_CTRL_RSTFIFO0_MASK;	/* Reset FIFO 0 */
	ADC1->CTRL |= ADC_CTRL_RSTFIFO1_MASK;	/* Reset FIFO 1 */
    PWM1->MCTRL|= PWM_MCTRL_RUN(0xF);		/* Run RLY_ON_PWM */
    AppCP_StartPWM();						/* Run CP_PWM */

	/* Enable at the NVIC LPT*/
	EnableIRQWithPriority(APP_LPTMR_IRQn, 4);

    /* End of the example */
    for (;;)
    {
    	FMSTR_Poll();
    	FsBackground();
    	ui32LiveCnt++;
    }
}

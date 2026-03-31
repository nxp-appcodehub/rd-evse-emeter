/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */


#ifndef APP_H_
#define APP_H_

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define RPMSG_LITE_LINK_ID (RL_PLATFORM_MCXNX4X_M33_M33_LINK_ID)

#define LOCAL_EPT_ADDR                (30U)
#define REMOTE_EPT_ADDR               (remote_ept_addr)


#define APP_LPTMR_BASE     LPTMR1
#define LPTMR_USEC_COUNT   1000
#define APP_LPTMR_IRQn     LPTMR1_IRQn
#define LPTMR_APP_HANDLER  LPTMR1_IRQHandler
#define LPTMR_SOURCE_CLOCK 16000//(CLOCK_GetFreq(kCLOCK_Fro12M))
#define LPTMR_FREQ		   (1000000/LPTMR_USEC_COUNT)

/* The CP-PWM base address */
#define BOARD_CPPWM_BASEADDR      	PWM0
#define CPPWM_SRC_CLK_FREQ          CLOCK_GetFreq(kCLOCK_MainClk)
#define BOARD_CPPWM_FAULT_LEVEL     true
#define APP_DEFAULT_CPPWM_FREQUENCY (1000UL)

#define PP_WAKEUP_GPIO          	GPIO1
#define PP_WAKEUP_GPIO_PIN      	15U
#define PP_WAKEUP_IRQ           	GPIO10_IRQn
#define APP_PP_GPIO_IRQ_HANDLER 	GPIO10_IRQHandler
#define BOARD_PP_WAKEUP_PORT 		1U
#define BOARD_PP_WAKEUP_PIN  		15U
/*${macro:end}*/
/*******************************************************************************
 * Prototypes
 ******************************************************************************/
/*${prototype:start}*/
void BOARD_InitHardware(void);
/*${prototype:end}*/

#endif /* APP_H_ */

/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _APP_H_
#define _APP_H_

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#include "stdint.h"

#define APP_VERSION_MAJOR  0x3
#define APP_VERSION_MINOR  0x0
#define APP_VERSION_HOTFIX 0x2

#define BOARD_HW_VERSION   0x3

/*${macro:start}*/
#define RPMSG_LITE_LINK_ID (RL_PLATFORM_MCXNX4X_M33_M33_LINK_ID)

/* Address of RAM, where the image for core1 should be copied */
#define CORE1_BOOT_ADDRESS 0x2004E000

#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
extern uint32_t Image$$CORE1_REGION$$Base;
extern uint32_t Image$$CORE1_REGION$$Length;
#define CORE1_IMAGE_START &Image$$CORE1_REGION$$Base
#elif defined(__ICCARM__)
extern unsigned char core1_image_start[];
#define CORE1_IMAGE_START core1_image_start
#elif (defined(__GNUC__)) && (!defined(__MCUXPRESSO))
extern const char core1_image_start[];
extern const char *core1_image_end;
extern uint32_t core1_image_size;
#define CORE1_IMAGE_START ((void *)core1_image_start)
#define CORE1_IMAGE_SIZE  ((void *)core1_image_size)
#endif

#define DEMO_LPTMR_BASE    LPTMR0
#define LPTMR_USEC_COUNT   500000
#define DEMO_LPTMR_IRQn    LPTMR0_IRQn
#define LPTMR_APP_HANDLER  LPTMR0_IRQHandler
#define LPTMR_SOURCE_CLOCK (16000)
#define LPTMR_FREQ		   (1000000/LPTMR_USEC_COUNT)

#define PB_UP_WUU_SW_GPIO        GPIO0
#define PB_UP_WUU_SW_PIN   	     4U
#define PB_UP_WUU_SW_IRQ         GPIO00_IRQn
#define PB_UP_WUU_SW_IRQ_HANDLER GPIO00_IRQHandler
#define PB_UP_WUU_SW_NAME        "SW4"

#define MAG_TAMPER_GPIO       	GPIO3
#define MAG_TAMPER_GPIO_PIN   	9U
#define MAG_TAMPER_IRQ         GPIO30_IRQn
#define MAG_TAMPER_IRQ_HANDLER GPIO30_IRQHandler

#define AC_MAINS_ON_GPIO        GPIO4
#define AC_MAINS_ON_PIN   	    0U
#define AC_MAINS_ON_IRQ         GPIO40_IRQn
#define AC_MAINS_ON_IRQ_HANDLER GPIO40_IRQHandler

#define HW_ID0_GPIO       		GPIO0
#define HW_ID0_GPIO_PIN   		2U


#define DEFAULT_HEARTBEAT_PERIOD 2
#define DEFAULT_LCD_REFRESH_PERIOD 2

#define PB_UP_INIT(port, pin, output)                                           \
    GPIO_PinWrite(port, pin, output); \
    port->PDDR |= (1U << pin)                         /*!< Enable target Push button */

#define EXT_WDOG_FEEDER_CTIMER          CTIMER0         /* Timer 0 */
#define EXT_WDOG_FEEDER_CTIMER_MAT1_OUT kCTIMER_Match_1 /* Match output 0 */
#define EXT_WDOG_FEEDER_CTIMER_EMT1_OUT (1u << kCTIMER_Match_1)

#define MCU_WWDT_NSAPP_ENABLE			1U
#define MCU_WWDT_NSAPP          		WWDT1
#define MCU_WWDT_NSAPP_TIMEOUT_SEC		4U
#define MCU_WWDT_NSAPP_REFRESH_TIMEOUT	1000
/*${macro:end}*/
/*******************************************************************************
 * Prototypes
 ******************************************************************************/
/*${prototype:start}*/
void BOARD_InitHardware(void);
uint8_t GetHeartBeat_Period();
void SetHeartBeat_Period(uint8_t new_period);
#ifdef CORE1_IMAGE_COPY_TO_RAM
uint32_t get_core1_image_size(void);
#endif
/*${prototype:end}*/

#endif /* _APP_H_ */

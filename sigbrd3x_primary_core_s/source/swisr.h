/*
 * Copyright 2019,2024-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef SWISR_H_
#define SWISR_H_

#include "fsl_device_registers.h"    /* Device header file */
#include "core_cm33.h"   /* ARM CM0+ macros and definitions */
/******************************************************************************
* Priority level definition
*
*//*! @addtogroup cm0plus_prilvl
* @{
*******************************************************************************/
#define PRI_LVL0 (uint8_t)0x00    /* < Priority level 0 (highest priority) */
#define PRI_LVL1 (uint8_t)0x01    /* < Priority level 1 */
#define PRI_LVL2 (uint8_t)0x02    /* < Priority level 2 */
#define PRI_LVL3 (uint8_t)0x03    /* < Priority level 3 */
#define PRI_LVL4 (uint8_t)0x04    /* < Priority level 4 */
/*! @} End of cm0plus_prilvl
/******************************************************************************
* List of interrupt vectors redefined for use with SWISR driver.
*
*//*! @addtogroup swisr_vectors
* @{
*******************************************************************************/
#define SWISR_VECTOR_0  USB0_FS_IRQn            /* < SWISR driver handler assigned to USB0_IRQn */
#define SWISR_VECTOR_1  USB0_DCD_IRQn           /* < SWISR driver handler assigned to USB0_NEEDCLK_IRQn */
#define SWISR_VECTOR_2  ETHERNET_IRQn           /* < SWISR driver handler assigned to ETHERNET_IRQn */
#define SWISR_VECTOR_3  ETHERNET_PMT_IRQn       /* < SWISR driver handler assigned to ETHERNET_PMT_IRQn */

/******************************************************************************
 * exported definition prototypes                                             *
 ******************************************************************************/
extern uint16_t swisrcnt[];

/***************************************************************************//*!
 * @brief   Calls software interrupt at relative frequency defined by ratio
 *          (<c>base_task_freq</c>/<c>new_task_freq</c>).
 * @details This macro calls software interrupt on given priority level at
 *          relative frequency defined by ratio
 *          (<c>base_task_freq</c>/<c>new_task_freq</c>). If macro is called
 *          from an interrupt routine that executes on the higher interrupt level
 *          then the callback function will execute afterwards.
 * @param   hnd             0,1,2 (interrupt handler).
 * @param   base_task_freq  Frequency of base task calling this macro in Hz.
 * @param   new_task_freq   Frequency of new task called by the macro in Hz.
 * @note    Implemented as an inline macro.
 * @warning Frequency of base task must be integer multiply higher than frequency
 *          of new task being called.
 * @see     @ref SWISR_HandlerCountCall, @ref SWISR_HandlerCall
 ******************************************************************************/
#if defined(__ICCARM__)
  #pragma diag_suppress=Pe186
#endif
#define SWISR_HandlerFreqCall(hnd,base_task_freq,new_task_freq)               \
{                                                                             \
  if (++swisrcnt[hnd] >= (uint16)(base_task_freq/new_task_freq))              \
  {                                                                           \
    swisrcnt[hnd]=0;                                                          \
    NVIC_CallIsr(SWISR_VECTOR_##hnd);                                         \
  }                                                                           \
}

/*! @} End of swisr_vectors                                                   */

/******************************************************************************
* SWISR callback registered by SWISR_HandlerInit() function
*
*//*! @addtogroup swisr_callback
* @{
*******************************************************************************/
/*! @brief SWISR_CALLBACK function declaration                                */
typedef void (*SWISR_CALLBACK)(void);
/*! @} End of swisr_callback                                                  */

/******************************************************************************
 * public function prototypes                                                 *
 ******************************************************************************/
void NVIC_CallIsr(IRQn_Type src);
void NVIC_SetIsr(IRQn_Type src,uint32_t ip);
void ChangeIRQHandler (IRQn_Type irq, uint16_t ip, SWISR_CALLBACK pCallback);

#endif /* SWISR_H_ */

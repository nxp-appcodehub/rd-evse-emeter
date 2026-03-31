/*
 * Copyright 2018, 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _VENEER_TABLE_H_
#define _VENEER_TABLE_H_

#include "fsl_gpio.h"
#include "fsl_ctimer.h"
#include "fsl_wwdt.h"

#if defined(__cplusplus)
extern "C" {
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define MAX_STRING_LENGTH 0x400

/*! \typedef rl_ept_rx_cb_ns_t
    \brief Non-secure receive callback function type.
*/
#if (__ARM_FEATURE_CMSE & 0x2)
#if defined(__IAR_SYSTEMS_ICC__)
typedef __cmse_nonsecure_call int32_t (*rl_ept_rx_cb_ns_t)(void *payload,
                                                           int32_t payload_len,
                                                           uint32_t src,
                                                           void *priv);
#else
typedef int32_t (*rl_ept_rx_cb_ns_t)(void *payload, int32_t payload_len, uint32_t src, void *priv)
    __attribute__((cmse_nonsecure_call));
#endif
#else
typedef int32_t (*rl_ept_rx_cb_ns_t)(void *payload, int32_t payload_len, uint32_t src, void *priv);
#endif
/*!
 * Structure describing endpoint callback data
 */
struct rpmsg_lite_endpoint_callback_data_descr_ns
{
    void *app_data;   /*!< non-secure ISR callback data */
    void *app_buffer; /*!< non-secure application buffer to copy data into */
};

/*!
 * Structure describing endpoint callback properties
 */
struct rpmsg_lite_endpoint_callback_descr_ns
{
    rl_ept_rx_cb_ns_t rx_cb;                                       /*!< non-secure ISR callback function */
    struct rpmsg_lite_endpoint_callback_data_descr_ns *rx_cb_data; /*!< non-secure ISR callback data structure */
};

/*!
 * Structure describing parameters of a message to be sent
 */
struct rpmsg_lite_send_params_ns
{
    uint32_t dst;  /*!< Remote endpoint address */
    char *data;    /*!< Payload buffer pointer */
    uint32_t size; /*!< Size of payload, in bytes */
};

typedef struct i2c_data
{
	LPI2C_Type *base;
	uint8_t deviceAddress;
	uint8_t dpAddress;
	uint8_t bytecount;
	void *Buff;

}i2c_data_t;


/*******************************************************************************
 * API
 ******************************************************************************/

/* Exported API functions */

void Init_LPUART_HOST_NS(void);

int8_t LCD_I2C_InitReg_NSE(i2c_data_t *i2c_info);

int8_t LCD_I2C_Write_NSE(i2c_data_t *i2c_info);

int32_t NVIC_MakeIRQNS(IRQn_Type irq);

void GPIO_PinInitNS(GPIO_Type *base, uint32_t pin, const gpio_pin_config_t *config);

void EnablePinsInterruptNS(GPIO_Type *base, uint32_t pin);

void Update_ACMainsStateNS(bool ac_mains_on_detected);

void Update_ACMainsStateNS(bool ac_mains_on_detected);

uint32_t Get_DateNS(uint16_t *year, uint8_t* month, uint8_t *day);
uint32_t Get_TimeNS(uint8_t *hour, uint8_t* minute, uint8_t* seconds);
uint32_t Get_UnixTimeNS();

uint32_t Get_UnixTimeNS();

void Set_UnixTimeNS(uint32_t unix_time);

void CTIMER_InitNS(CTIMER_Type *base, ctimer_config_t *config);

uint32_t CLOCK_GetCTimerClkFreqNS(uint32_t id);

uint32_t CLOCK_GetWdtClkFreqNS(uint32_t id);

void WWDT_InitNS(WWDT_Type *base, const wwdt_config_t *config);

#if defined(__cplusplus)
}
#endif

#endif /* _VENEER_TABLE_H_ */

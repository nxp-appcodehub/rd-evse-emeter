/*
 * Copyright 2018 - 2021, 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "stdint.h"
#include <arm_cmse.h>
#include "tzm_api.h"
#include "rpmsg_lite.h"
#include "veneer_table.h"
#include "fsl_debug_console.h"
#include "board.h"
#include "fsl_irtc.h"
#include "fsl_ctimer.h"
#include "fsl_wwdt.h"
#include "time.h"
#include "app.h"

#if defined(RL_USE_STATIC_API) && (RL_USE_STATIC_API == 1)
struct rpmsg_lite_ept_static_context ept_context_s;
#endif
extern struct rpmsg_lite_instance *rpmsg_lite_instance_s;

void check_addres_range(void *addr, uint32_t size)
{
    if (cmse_check_address_range(addr, size, CMSE_NONSECURE | CMSE_MPU_READ) == NULL)
    {
        for (;;)
            ;
    }
}
/* This is the endpoint receive callback that is executed in the secure domain. It ensures data is copied from secure
   shared memory to the non-secure memory and then it calls the application user-defined non-secure callback.  */
static int32_t ept_read_cb_s(void *payload, uint32_t payload_len, uint32_t src, void *priv)
{
    struct rpmsg_lite_endpoint_callback_descr_ns *callback_descr = priv;

    env_memcpy((void *)callback_descr->rx_cb_data->app_buffer, payload, payload_len);

    /* Define non-secure callback function pointer with cleared LSB */
    rl_ept_rx_cb_ns_t rx_cb_ns = (rl_ept_rx_cb_ns_t)cmse_nsfptr_create(callback_descr->rx_cb);

    /* Calls the application user-defined non-secure callback */
    return rx_cb_ns(callback_descr->rx_cb_data->app_buffer, payload_len, src, callback_descr->rx_cb_data->app_data);
}

/* strnlen function implementation for arm compiler */
#if defined(__arm__)
size_t strnlen(const char *s, size_t maxLength)
{
    size_t length = 0;
    while ((length <= maxLength) && (*s))
    {
        s++;
        length++;
    }
    return length;
}
#endif

TZM_IS_NOSECURE_ENTRY void Init_LPUART_HOST_NS()
{
	BOARD_InitUARTComm();
}

TZM_IS_NOSECURE_ENTRY int8_t LCD_I2C_InitReg_NSE(i2c_data_t *i2c_info)
{
    /* Check whether string is located in non-secure memory */
    /* Due to the bug in GCC 10 cmse_check_address_range() always fail, do not call it, see GCC Bugzilla - Bug 99157.
       Solved in GCC 10.3 version */
	if (i2c_info == NULL)
		return -1;

#if !((__GNUC__ == 10) && (__GNUC_MINOR__ < 3))
	check_addres_range((void *)i2c_info, sizeof(i2c_data_t));
	check_addres_range((void *)i2c_info->Buff, i2c_info->bytecount);
#endif /* !((__GNUC__ == 10) && (__GNUC_MINOR__ < 3)) */
    return BOARD_LCD_I2C_InitReg(i2c_info->base, i2c_info->deviceAddress, i2c_info->Buff, i2c_info->bytecount);
}

TZM_IS_NOSECURE_ENTRY int8_t LCD_I2C_Write_NSE(i2c_data_t *i2c_info)
{
	/* Check whether string is located in non-secure memory */
	/* Due to the bug in GCC 10 cmse_check_address_range() always fail, do not call it, see GCC Bugzilla - Bug 99157.
	       Solved in GCC 10.3 version */
	if (i2c_info == NULL)
		return -1;

#if !((__GNUC__ == 10) && (__GNUC_MINOR__ < 3))
	check_addres_range((void *)i2c_info, sizeof(i2c_data_t));
	check_addres_range((void *)i2c_info->Buff, i2c_info->bytecount);
#endif /* !((__GNUC__ == 10) && (__GNUC_MINOR__ < 3)) */

	return BOARD_I2C_Write(i2c_info->base, i2c_info->deviceAddress, i2c_info->dpAddress, i2c_info->Buff, i2c_info->bytecount);
}

TZM_IS_NOSECURE_ENTRY int32_t NVIC_MakeIRQNS(IRQn_Type irq)
{
	int32_t status = -1;

	if ((irq == GPIO00_IRQn) || (irq == GPIO30_IRQn) || (irq == GPIO40_IRQn) || (irq == LPTMR0_IRQn) || (irq == LP_FLEXCOMM4_IRQn) || (irq == USB0_FS_IRQn))
	{
		NVIC->ITNS[irq/32] |= 1 << (irq % 32);
		status = 1;
	}

	return status;
}

TZM_IS_NOSECURE_ENTRY void GPIO_PinInitNS(GPIO_Type *base, uint32_t pin, const gpio_pin_config_t *config)
{
	GPIO_PinInit(base, pin, config);
}

TZM_IS_NOSECURE_ENTRY void EnablePinsInterruptNS(GPIO_Type *base, uint32_t pin)
{
	GPIO_Type *secure_base = (GPIO_Type *)(0x10000000 | (uint32_t)base);

	if (((GPIO3 == secure_base) && (pin == 9U)) || ((GPIO0 == secure_base) && (pin == 4U)))
	{
		/* TBD - Put cheeck */
		GPIO_EnablePinControlNonSecure(secure_base, 1 << pin);
		GPIO_EnableInterruptControlNonSecure(secure_base, 0x1);
		GPIO_EnablePinControlNonPrivilege(secure_base, 1 << pin);
	}
}

TZM_IS_NOSECURE_ENTRY uint32_t Get_DateNS(uint16_t *year, uint8_t* month, uint8_t *day)
{
	if ((year == NULL) || (month == NULL) || (day == NULL))
	{
		return 1;
	}

	check_addres_range(year, sizeof(uint16_t));
	check_addres_range(month, sizeof(uint8_t));
	check_addres_range(day, sizeof(uint8_t));

	irtc_datetime_t date_time = {0};
	IRTC_GetDatetime(RTC, &date_time);
	*year = date_time.year;
	*month = date_time.month;
	*day = date_time.day;
	return 0;
}

TZM_IS_NOSECURE_ENTRY uint32_t Get_TimeNS(uint8_t *hour, uint8_t* minute, uint8_t* seconds)
{
	if ((hour == NULL) || (minute == NULL) || (seconds == NULL))
	{
		return 1;
	}

	/* this will check for NULL as well */
	check_addres_range(hour, sizeof(uint8_t));
	check_addres_range(minute, sizeof(uint8_t));
	check_addres_range(seconds, sizeof(uint8_t));

	irtc_datetime_t date_time = {0};
	IRTC_GetDatetime(RTC, &date_time);
	*hour = date_time.hour;
	*minute = date_time.minute;
	*seconds = date_time.second;

	return 0;

}

static uint32_t unix_to_1900_based(uint32_t unix_time)
{
	return unix_time + 2208988800;
}

static uint32_t time1900_to_unix(uint32_t time_1900_based)
{
	return time_1900_based - 2208988800;
}

TZM_IS_NOSECURE_ENTRY uint32_t Get_UnixTimeNS()
{
	irtc_datetime_t date_time = {0};
	IRTC_GetDatetime(RTC, &date_time);
	struct tm clock = {
			.tm_year = date_time.year - 1900,
			.tm_mon = date_time.month - 1,
			.tm_mday = date_time.day,
			.tm_hour = date_time.hour,
			.tm_min = date_time.minute,
			.tm_sec = date_time.second,
			.tm_isdst = -1,

	};

	return (uint32_t) mktime(&clock);
}

TZM_IS_NOSECURE_ENTRY void Set_UnixTimeNS(uint32_t unix_time)
{
//	if (sizeof(uint32_t) < sizeof(time_t))
//	{
//		return;
//	}
	//unix_time = unix_to_1900_based(unix_time);
	time_t unix_time_full = 0;
	unix_time_full = unix_time;
	struct tm clock;
	if (localtime_r((time_t*)&unix_time_full, &clock) != NULL)
	{
		irtc_datetime_t date_time = {0};

		date_time.year   = clock.tm_year + 1900,
		date_time.month  = clock.tm_mon + 1,
		date_time.day    = clock.tm_mday,
		date_time.hour   = clock.tm_hour,
		date_time.minute = clock.tm_min,
		date_time.second = clock.tm_sec,
		IRTC_SetWriteProtection(RTC, false);
		IRTC_SetDatetime(RTC, &date_time);
		IRTC_SetWriteProtection(RTC, true);
	}
}

TZM_IS_NOSECURE_ENTRY void CTIMER_InitNS(CTIMER_Type *base, ctimer_config_t *config)
{
	/* Need to check if the requested CTIMER is allowed for init. but check with the Secured address */
	check_addres_range(base, sizeof(CTIMER_Type));
	check_addres_range(config, sizeof(ctimer_config_t));

	CTIMER_Init(base, config);
}

TZM_IS_NOSECURE_ENTRY uint32_t CLOCK_GetCTimerClkFreqNS(uint32_t id)
{
	/* Need for the allowed Ctimer */
	if(id == 0U)
	{
		return CLOCK_GetCTimerClkFreq(id);
	}

	return 0;
}

TZM_IS_NOSECURE_ENTRY uint32_t CLOCK_GetWdtClkFreqNS(uint32_t id)
{
	/* Need for the allowed WWDT */
	if(id == 1U)
	{
		/* Set clock divider for WWDT clock source. */
		CLOCK_SetClkDiv(kCLOCK_DivWdt1Clk, 1U);

		return CLOCK_GetWdtClkFreq(id);
	}

	return 0;
}

TZM_IS_NOSECURE_ENTRY void WWDT_InitNS(WWDT_Type *base, const wwdt_config_t *config)
{
	/* Need to check if the requested WWDT is allowed for init. but check with the Secured address */
	check_addres_range(base, sizeof(WWDT_Type));
	check_addres_range((void *)config, sizeof(wwdt_config_t));

	WWDT_Init(base, config);
}

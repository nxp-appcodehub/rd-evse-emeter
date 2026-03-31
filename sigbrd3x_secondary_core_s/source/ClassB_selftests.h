/*
 * ClassB_selftests.h
 *
 *  Created on: 11. 2. 2025
 *      Author: nxf42811
 */

#ifndef CLASSB_SELFTESTS_H_
#define CLASSB_SELFTESTS_H_


#include "iec60730b_types.h"
#include "iec60730b_cm33_reg.h"
#include "iec60730b_cm33_flash.h"
#include "iec60730b_invariable_memory.h"
#include "iec60730b_cm33_ram.h"
#include "iec60730b_cm33_stack.h"
#include "ClassB_config.h"

#define CPU_TEST_ERROR                     0x1  /* CPU test fault flag */
#define FLASH_TEST_ERROR                   0x2  /* Flash test fault flag */
#define RAM_TEST_ERROR                     0x4  /* RAM test fault flag */
#define STACK_TEST_ERROR                   0x8  /* Stack test fault flag */
#define CLOCK_TEST_ERROR                  0x10  /* Clock test fault flag */
#define PC_TEST_ERROR                     0x20  /* Program counter test fault flag */
#define CPU_PRIMASK_ERROR                 0x40  /* PRIMASK test fault flag */
#define CPU_REGISTERS_ERROR               0x80  /* CPU registers test fault flag */
#define CPU_NONSTACKED_ERROR             0x100  /* non-stacked CPU test fault flag */
#define CPU_CONTROL_ERROR                0x200  /* CONTROL register test fault flag */
#define CPU_SPECIAL_ERROR                0x400  /* BASEPRI and FAULTMASK test fault flag */
#define CPU_FLOAT_ERROR                  0x800  /* FLOAT test fault flag */
#define ADC_FIFO_ERROR                  0x1000  /* ADC test fault flag */
#define ADC_BAND_ERROR                  0x2000  /* ADC test fault flag */
#define ADC_RED_ERROR                   0x4000  /* ADC test fault flag */
#define WDOG_TEST_ERROR                 0x8000  /* WDOG test fault flag */
#define CLOCK_FI_ERROR                 0x10000  /* Clock Fault injection fault flag */
#define INTM_CTIM_ERROR                0x20000  /* Interrupt monitor fault flag */
#define INTM_ADC_ERROR                 0x40000  /* Interrupt monitor fault flag */
#define ECC_ERROR                 	   0x80000  /* Erm Ecc fault flag */
#define MAIN_FLOW_ERROR            	  0x100000
#define FAST_FLOW_ERROR            	  0x200000
#define SLOW_FLOW_ERROR           	  0x400000
#define ISR_TIMING_ERROR           	  0x800000
#define PWM_FI_ERROR           	  	 0x1000000
#define HEARTBEAT_ERROR           	 0x2000000

#define RESET_ERROR           	  	0x10000000
#define FS_APP_ERROR           	  	0x20000000

#define CLOCK_TEST_NOT_READY          	0x1
#define CLOCK_TEST_GT_FAULT          	0x2
#define CLOCK_TEST_LT_FAULT          	0x4

#define FS_FLASH_RT_PASS     	0x0        /* Flash test pass return */
#define FS_FLASH_RT_FAIL     	0x00000301 /* Flash test fail return */
#define FS_FLASH_RT_PROGRESS 	0x00000302

#define FS_WD_TIMEOUT			0xFFFF

#define FS_WD_TIMEOUT_CNT	    18700000U


#define FS_WD_REFRESH			__asm("CPSID i");\
								WWDT0->FEED = 0xAA;\
								WWDT0->FEED = 0x55;\
								__asm("CPSIE i");\

typedef struct
{
	uint32_t ui32MainFlow;
	uint32_t ui32ClkLt;
	uint32_t ui32ClkGt;
	uint32_t ui32ClkNotReady;
} sFsFailCounters;

/*! @brief Safety tests */
typedef struct _safety_common
{
    uint32_t ui32FastIsrSafetySwitch;
    uint32_t ui32SafetyErrors;
    uint32_t ui32ClkTestResult;
    uint32_t ui32FlashTestResult;
    uint32_t ui32RamTestArResult;
    uint32_t ui32RamTestRtResult;
    uint32_t ui32CpuPrimaskStestResult;
    uint32_t ui32CpuSpecialStestResult;;
    uint32_t ui32CpuRegTestResult;
    uint32_t ui32CpuNonStackedTestResult;
    uint32_t ui32CpuControlStestResult;
    uint32_t ui32CpuControlNStestResult;
    uint32_t ui32StackTestResult;
    uint32_t ui32WdTestResult;
    uint32_t ui32FuSaRunTimeExecError;
    uint16_t ui32AfterResetCrc;
    uint16_t ui32FatalReset;
} safety_common_t;

/* CRC structure containing information for the offline CRC calculation. */
typedef struct _fs_crc
{
    uint16_t ui16StartSig;								/* Start marker for the CRC information table */
    uint32_t ui32StartAddr 	__attribute__((packed));	/* Start address for the CRC calculation */
    uint32_t ui32EndAddr   	__attribute__((packed));	/* End address for the CRC calculation */
    uint32_t ui32OfflineCRC __attribute__((packed));	/* Seed value */
    uint16_t ui16EndSig     __attribute__((packed));	/* End marker for the CRC information table */
} fs_crc_t;

/* Safety Flash test runtime */
typedef struct _flash_runtime_test_parameters
{
    uint32_t ui32BlockSize;         /* size of tested block */
    uint32_t ui32ActualAddress;     /* actual start address for crc module */
    uint32_t ui32PartCrc;           /* seed in begin, particular crc result in process, crc result in final*/
} fs_flash_runtime_params_t;

/* Safety Flash test parameters */
typedef struct _flash_configuration_parameters
{
    uint32_t ui32StartConditionSeed;
    uint32_t ui32StartAddress;
    uint32_t ui32EndAddress;
    uint32_t ui32Size;
    uint32_t ui32BlockSize;
    uint32_t ui32Checksum;
} fs_flash_cfg_params_t;


/*! @brief Safety RAM test */
typedef struct _ram_test
{
    uint32_t ui32RamTestStartAddress;
    uint32_t ui32RamTestEndAddress;
    uint32_t ui32BlockSize;
    uint32_t ui32ActualAddress;
    uint32_t ui32DefaultBlockSize;
    uint32_t ui32BackupAddress;
} fs_ram_test_t;

/*! @brief Reset type */
typedef struct _reset_type
{
    uint32_t ui32Fatal;
	uint32_t ui32ClockGen;
	uint32_t ui32Wd;
    uint32_t ui32Cpu1;
    uint32_t ui32Lockup;
    uint32_t ui32ResetLogic;
    uint32_t ui32Security;
    uint32_t ui32Tamper;
} fs_reset_type_t;


/* Ar - after reset */
/* Rt - realtime */
/* Fs - functional safety */
void FsCpuTestAr(void);
void FsMemTestAr(void);
void FsMemTestRt(void);
void FsFlashTestInit(fs_flash_runtime_params_t *psFlashCrc, fs_flash_cfg_params_t *psFlashConfig, fs_crc_t *psOfflineCrc);
void FsFlashDataTestInit(fs_flash_runtime_params_t *psFlashCrc, fs_flash_cfg_params_t *psFlashConfig);
void FsFlashTestAr(safety_common_t *psSafetyCommon, fs_flash_cfg_params_t *psFlashConfig, uint16_t *pCrcResult);
void FsRamTestInit(fs_ram_test_t *psSafetyRamTest, uint32_t *pSafetyRamStart, uint32_t *pSafetyRamEnd, uint32_t *pSafetyRamTestBackup);
void FsRamTestAr(safety_common_t *psSafetyCommon, fs_ram_test_t *psSafetyRamTest);
void FsStackTest(safety_common_t *psSafetyCommon, uint32_t firstAddress, uint32_t secondAddress, uint32_t blockSize);
void FsClockTestInit(void);
void FsClockTestAr(void);
void FsClockTestFaultInjInit(void);
void FsClockTestFaultInjAr(void);
void FsCpuTestRt(void);
void FsClockTestRt(void);
void FsWatchdogTest(void);
void FsWatchdogDisable(void);

void FsPwmFaultTestAr(void);
void FsIntmAdc0(void);
void FsErmEccRt(void);
void FsFlowCheckEnd(uint32_t *ui32FaultCounter, uint32_t ui32FaultMask, uint32_t *ui32FlowFi);
void FsResetCheck(void);
void FsErmEimAr(void);
uint32_t FsFlashTestRtHandling(fs_flash_runtime_params_t *psFlashCrc, fs_flash_cfg_params_t *psFlashConfig);
void FsMemTestRtInit(void);
void FsFlashTestRt(void);
void FsIsrXcheckFast(void);
void FsIsrXcheckSlow(void);
void FsIsrXcheckInit(void);
void FsIsrTests(void);
void FsRamRuntimeTest(safety_common_t *psSafetyCommon, fs_ram_test_t *psSafetyRamTest);
void FsCpuIsrTest(safety_common_t *psSafetyCommon);
void FsBackground(void);
void FsHeartbeatFast(void);
void FsHeartbeatReset(void);
void FsHeartbeatCheckSlow(void);

void FsTemperatureFast(void);
void FsTemperatureReset(void);
void FsTemperatureCheckSlow(void);

extern fs_flash_runtime_params_t 	g_sFlashCrc;
extern fs_flash_cfg_params_t 		g_sFlashConfig;
extern uint32_t ui32MainFlowFault;
extern safety_common_t				sFusaClassBcommon;
extern uint32_t ui32ItrcStat0;
extern uint32_t ui32ItrcStat1;

#endif /* CLASSB_SELFTESTS_H_ */

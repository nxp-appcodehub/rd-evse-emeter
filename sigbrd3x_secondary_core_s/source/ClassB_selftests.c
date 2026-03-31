/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */


#include "ClassB_selftests.h"
#include "FuSa_control.h"
#include "fsl_freqme.h"
#include "FuSa_primary.h"
#include "fsl_inputmux.h"
#include "FuSa_program_flow.h"
#include "fsl_eim.h"
#include "cmsis_gcc.h"
#include "fsl_wwdt.h"
#include "fsl_common.h"

/* Placing into FuSa location */
safety_common_t				sFusaClassBcommon 	VAR_BSS_LOC;
fs_flash_cfg_params_t 		sFlashConfig 		VAR_BSS_LOC;
fs_flash_runtime_params_t 	sFlashCrc 			VAR_BSS_LOC;
fs_flash_cfg_params_t 		sFlashDataConfig 	VAR_BSS_LOC;
fs_flash_runtime_params_t 	sFlashDataCrc 		VAR_BSS_LOC;
fs_ram_test_t 				sSafetyRamBssTest 	VAR_BSS_LOC;
fs_ram_test_t 				sSafetyRamStackTest VAR_BSS_LOC;
fs_reset_type_t				sReset				VAR_BSS_LOC;

/******************FLASH/CODE/RAM IMAGE TEST VARIABLES*********************************************/
uint32_t ui32FlashErrorAr			VAR_BSS_LOC;
uint16_t ui16AfterResetCrc			VAR_BSS_LOC;
uint16_t ui16CodeCrcResult			VAR_BSS_LOC;
uint16_t ui16RtCodeCrcResult		VAR_BSS_LOC;
uint16_t ui16DataCrcResult			VAR_BSS_LOC;
uint16_t ui32FreqMeasHiLim			VAR_BSS_LOC;
uint16_t ui32FreqMeasLoLim			VAR_BSS_LOC;
uint32_t ui32FreqmeDelayClks		VAR_BSS_LOC;
uint32_t ui32FreqmeStat				VAR_BSS_LOC;
uint32_t ui32FreqmeRes				VAR_BSS_LOC;
uint32_t ui32FreqmeResFi			VAR_BSS_LOC;
uint32_t ui32FreqmeTimeout			VAR_BSS_LOC;
uint32_t ui32FsClockFaultInjection	VAR_BSS_LOC;
uint32_t ui32FsClockTestFaults		VAR_BSS_LOC;

uint32_t ui32Adc0IntmDelay			VAR_BSS_LOC;
uint16_t ui16PartCrcResult			VAR_BSS_LOC;

uint32_t ui32FreqmeHiLim			VAR_BSS_LOC;
uint32_t ui32ResetType				VAR_BSS_LOC;
uint32_t ui32FusaReset				VAR_BSS_LOC;
uint32_t ui32PwmFaults				VAR_BSS_LOC;
uint32_t ui32FuSaIsrFastCnt			VAR_BSS_LOC;
uint32_t ui32FuSaIsrFastCntOld		VAR_BSS_LOC;
uint32_t ui32WdIntDone				VAR_BSS_LOC;
sFsFailCounters	sFsFailCnt			VAR_BSS_LOC;

uint32_t ui32FuSaHeartbeatFastCnt	VAR_BSS_LOC;
uint32_t ui32FuSaTemperatureFastCnt	VAR_BSS_LOC;

uint32_t ui32Adc0IntmDelayMax;
uint32_t ui32Ctim3IntmDelayMax;
uint32_t ui32DestAddrTmp;
uint32_t ui32EndAddrTmp;
uint32_t ui32EimRead;
uint32_t ui32ErmSt0;
uint32_t ui32ErmSt1;
uint32_t ui32IntmCtimErrCnt;
uint32_t ui32IntmAdcErrCnt;
uint32_t ui32WdIntCnt;
uint32_t ui32WdWaitCnt;
uint32_t ui32RamRuntimeDoneCnt;
uint32_t ui32FlashTestRtCnt	VAR_BSS_LOC;
/* Symbol from Linker configuration file */
extern uint32_t link_fusa_code_start;
extern uint32_t link_fusa_code_end;

/* Symbol from Linker configuration file */
extern uint32_t link_fusa_flash_crc_start;
const uint32_t ui32FuSaFlashCrcStartAddr = (uint32_t)&link_fusa_flash_crc_start;

/* Symbol from Linker configuration file */
extern uint32_t link_fusa_flash_crc_end;
const uint32_t ui32FuSaFlashCrcEndAddr = (uint32_t)&link_fusa_flash_crc_end;

/* The safety-related FLASH CRC values from linking and after build CRC phase */
fs_crc_t c_sfsCRC IMAGE_RAM_LOC =
{
    .ui16StartSig  = 0xA55AU,							/* Start marker for search CRC information table */
    .ui32StartAddr = (uint32_t) &link_fusa_code_start, 	/* Rom/ram/image start address */
    .ui32EndAddr   = (uint32_t) &link_fusa_code_end,  	/* Rom/ram/image end address */
    .ui32OfflineCRC= (uint32_t)FS_FLASH_INITAL_VAL,		/* Default CRC value to check if updated CRC was inserted */
    .ui16EndSig    = 0x5AA5U							/* End marker for search CRC information table */
};

/* Symbol from Linker configuration file */
extern uint32_t link_fusa_codedata_start;
extern uint32_t link_fusa_codedata_end;

/* Symbol from Linker configuration file */
extern uint32_t link_fusa_ramdata_start;
const uint32_t ui32FuSaRamdataSectionStartAddr = (uint32_t)&link_fusa_ramdata_start;

/* Symbol from Linker configuration file */
extern uint32_t link_fusa_ramdata_end;
const uint32_t ui32FuSaRamdataSectionEndAddr = (uint32_t)&link_fusa_ramdata_end;

fs_crc_t c_sfsCRC_data IMAGE_RAM_LOC =
{
    .ui16StartSig  = 0xA55AU,
    .ui32StartAddr = (uint32_t) &link_fusa_codedata_start,
    .ui32EndAddr   = (uint32_t) &link_fusa_codedata_end,
    .ui32OfflineCRC= (uint32_t)FS_DATA_INITAL_VAL,
    .ui16EndSig    = 0x5AA5U
};

/******************RAM TEST VARIABLES*********************************************/
/* Symbol from Linker configuration file */
extern uint32_t link_fusa_bss_data_start__;
uint32_t ui32FusaRamBssSectionStartAddr = (uint32_t)&link_fusa_bss_data_start__;

/* Symbol from Linker configuration file */
extern uint32_t link_fusa_bss_data_end__;
uint32_t ui32FusaRamBssSectionEndAddr = (uint32_t)&link_fusa_bss_data_end__;

volatile uint32_t testVarArray[RAM_TEST_BACKUP_SIZE] RAM_BACKUP_LOC;

/* Symbol from Linker configuration file */
extern uint32_t link_fusa_ram_backup_start;
uint32_t ui32FusaRamBackupStartAddr = (uint32_t)&link_fusa_ram_backup_start;

/* Symbol from Linker configuration file */
extern uint32_t link_fusa_ram_backup_end;
uint32_t ui32FusaRamBackupEndAddr = (uint32_t)&link_fusa_ram_backup_end;

/*********************STACK TEST VARIABLES **************************************/
/* Symbol from Linker configuration file */
extern uint32_t link_safety_stack_base;
const uint32_t c_ui32StackTestBaseAddr = (uint32_t)&link_safety_stack_base;

/* Symbol from Linker configuration file */
extern uint32_t link_safety_stack_top;
const uint32_t c_ui32StackTestTopAddr = (uint32_t)&link_safety_stack_top;

/* Symbol from Linker configuration file */
extern uint32_t stack_test_block_size;
#define STACK_TEST_BLOCK_SIZE (uint32_t)&stack_test_block_size


void FsBackground(void)
{
	//FsStackTest(&sFusaClassBcommon, c_ui32StackTestBaseAddr, c_ui32StackTestTopAddr, STACK_TEST_BLOCK_SIZE);

#if 1
    /* Safety test of CPU CONTROL register, it cannot be placed in interrupt, thus interrupts must be disabled for a
     * while */
    /* - see IEC60730 library documentation for CPU errors handling ! */
    __asm("CPSID i");
    sFusaClassBcommon.ui32CpuControlStestResult = FS_CM33_CPU_Control_NFPU();
    if (sFusaClassBcommon.ui32CpuControlStestResult == FS_FAIL_CPU_CONTROL)
    {
    	sFusaClassBcommon.ui32SafetyErrors |= CPU_CONTROL_ERROR;
    	FsSafeState();
    }
    __asm("CPSIE i");

    /* safety test of CPU SP_PROCESS register, it cannot be placed in interrupt, thus interrupts must be disabled
     * for a while */
    /* - see IEC60730 library documentation for CPU errors handling ! */
    __asm("CPSID i");
    FS_CM33_CPU_SPprocess_S();
    __asm("CPSIE i");
#endif
}
/*!
 * @brief   Realtime cpu tests
 *
 * @param   None
 *
 * @return  None
 */
void FsCpuTestRt(void)
{
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_3);
	/* Stacked CPU registers */
	/* Tested registers - R0 - R7, R12, LR: Test patterns: 0x55555555, 0xAAAAAAAA */
	/* APSR: Test pattern: 0x50050000, 0xA80A0000 */
	/* Test can be executed in secure or non-secure modes*/
	/* Test can be interrupted */
	sFusaClassBcommon.ui32CpuRegTestResult = FS_CM33_CPU_Register_NDSP();
	if(FS_FAIL_CPU_REGISTER == sFusaClassBcommon.ui32CpuRegTestResult)
	{
		sFusaClassBcommon.ui32SafetyErrors |= CPU_REGISTERS_ERROR;
		FsSafeState();
	}
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_4);
	/* Non-stacked CPU registers */
	/* Tested registers - R8 - R11: Test patterns: 0x55555555, 0xAAAAAAAA */
	/* Test must be executed in secure or non-secure modes*/
	/* Test can be interrupted */
	sFusaClassBcommon.ui32CpuNonStackedTestResult = FS_CM33_CPU_NonStackedRegister();
	if(FS_FAIL_CPU_NONSTACKED_REGISTER == sFusaClassBcommon.ui32CpuNonStackedTestResult)
	{
		sFusaClassBcommon.ui32SafetyErrors |= CPU_NONSTACKED_ERROR;
		FsSafeState();
	}
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_5);
#if CLOCK_TEST_ENABLE
    /* Execute clock test */
	FsClockTestRt();
#endif
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_6);
}

/*!
 * @brief   After reset cpu tests
 *
 * @param   None
 *
 * @return  None
 */
void  FsCpuTestAr(void)
{
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_10);
	/* Stacked CPU registers */
	/* Tested registers - R0 - R7, R12, LR: Test patterns: 0x55555555, 0xAAAAAAAA */
	/* APSR: Test pattern: 0x50050000, 0xA80A0000 */
	/* Test can be executed in secure or non-secure modes*/
	/* Test can be interrupted */
	sFusaClassBcommon.ui32CpuRegTestResult = FS_CM33_CPU_Register_NDSP();
	if(FS_FAIL_CPU_REGISTER == sFusaClassBcommon.ui32CpuRegTestResult)
	{
		sFusaClassBcommon.ui32SafetyErrors |= CPU_REGISTERS_ERROR;
		FsSafeState();
	}
	FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_11);
    /* Non-stacked CPU registers */
	/* Tested registers - R8 - R11: Test patterns: 0x55555555, 0xAAAAAAAA */
	/* Test must be executed in secure or non-secure modes*/
	/* Test can be interrupted */
	sFusaClassBcommon.ui32CpuNonStackedTestResult = FS_CM33_CPU_NonStackedRegister();
    if(FS_FAIL_CPU_NONSTACKED_REGISTER == sFusaClassBcommon.ui32CpuNonStackedTestResult)
    {
    	sFusaClassBcommon.ui32SafetyErrors |= CPU_NONSTACKED_ERROR;
    	FsSafeState();
    }
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_12);
    /* SP main Secure */
	/* Tested register - MSP (Mains Stack Pointer): Test patterns: 0x55555554, 0xAAAAAAA8 */
	/* Test can be executed in secure mode (the core must be in secure sate) */
	/* Test cannot be interrupted */
    FS_CM33_CPU_SPmain_S();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_13);
    /* SP main limit Secure */
	/* Tested register - MSPLIM (Mains Stack Pointer Limit, secure): Test patterns: 0x55555550, 0xAAAAAAA8 */
	/* Test must be executed in secure mode (the core must be in secure sate) */
	/* Test cannot be interrupted */
    FS_CM33_CPU_SPmain_Limit_S();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_14);
    /* SP process Secure */
	/* Tested register - PSP secure register: Test patterns: 0x55555554, 0xAAAAAAA8 */
	/* Test must be executed in secure mode (the core must be in secure sate) */
	/* Test cannot be interrupted */
    FS_CM33_CPU_SPprocess_S();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_15);
    /* SP process limit Secure */
	/* Tested register - PSPLIM secure register: Test patterns: 0x55555550, 0xAAAAAAA8 */
	/* Test must be executed in secure mode (the core must be in secure sate) */
	/* Test cannot be interrupted */
    FS_CM33_CPU_SPprocess_Limit_S();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_16);
    /* PRIMASK Secure */
	/* Tested register - PRIMASK_S secure register: Test patterns: 0x00000001, 0x00000000 */
	/* Test must be executed in secure mode (the core must be in secure sate) */
	/* Test cannot be interrupted. This function cannot be interrupted by an interrupt where the global interrupts are disabled */
    sFusaClassBcommon.ui32CpuPrimaskStestResult = FS_CM33_CPU_Primask_S();
    if(FS_FAIL_CPU_PRIMASK == sFusaClassBcommon.ui32CpuPrimaskStestResult)
    {
    	sFusaClassBcommon.ui32SafetyErrors |= CPU_PRIMASK_ERROR;
    	FsSafeState();
    }
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_17);
    /* Special Secure */
	/* Tested register - BASEPRI and FAULTMASK (secure) registers: Test patterns: BASEPRI: 0xA0, 0x40
     * FAULTMASK: 0x1, 0x0
     */
    /* For devices with eight priority levels for interrupts */
	/* Test must be executed in secure mode (the core must be in secure sate) */
	/* Test cannot be interrupted */
    sFusaClassBcommon.ui32CpuSpecialStestResult= FS_CM33_CPU_Special8PriorityLevels_S();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_18);
    if(FS_FAIL_CPU_SPECIAL == sFusaClassBcommon.ui32CpuSpecialStestResult)
    {
    	sFusaClassBcommon.ui32SafetyErrors |= CPU_SPECIAL_ERROR;
    	FsSafeState();
    }
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_19);
#if CLOCK_TEST_ENABLE
    /* Setup clock test fault injection */
    FsClockTestFaultInjInit();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_20);
    /* Execute clock test fault injection */
    FsClockTestFaultInjAr();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_21);
    /* Setup clock test */
    FsClockTestInit();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_22);
    /* Execute clock test */
    FsClockTestAr();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_23);
#endif

}

/*!
 * @brief   After reset memory tests
 *
 * @param   None
 *
 * @return  None
 */
void FsMemTestAr(void)
{
    /* Get the addresses for the SEC_BSS section */
	ui32DestAddrTmp = (uint32_t)c_ui32StackTestBaseAddr;
    ui32EndAddrTmp  = (uint32_t)c_ui32StackTestTopAddr;

    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_25);
#if FLASH_TEST_ENABLE
	FsFlashTestInit(&sFlashCrc, &sFlashConfig, &c_sfsCRC);
	FsFlashTestAr(&sFusaClassBcommon, &sFlashConfig, &ui16CodeCrcResult);

	FsFlashTestInit(&sFlashDataCrc, &sFlashDataConfig, &c_sfsCRC_data);
	FsFlashTestAr(&sFusaClassBcommon, &sFlashDataConfig,&ui16DataCrcResult);
#endif
	FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_26);
#if RAM_TEST_ENABLE
	FsRamTestInit(&sSafetyRamBssTest, (uint32_t *)ui32FusaRamBssSectionStartAddr, (uint32_t *)ui32FusaRamBssSectionEndAddr, (uint32_t *)testVarArray);
	FsRamTestAr(&sFusaClassBcommon, &sSafetyRamBssTest);
#endif
	FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_27);
#if RAM_STACK_TEST_ENABLE
	FsRamTestInit(&sSafetyRamStackTest, (uint32_t *)c_ui32StackTestBaseAddr, (uint32_t *)c_ui32StackTestTopAddr, (uint32_t *)testVarArray);
	FsRamTestAr(&sFusaClassBcommon, &sSafetyRamStackTest);
#endif
	FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_28);
#if STACK_TEST_ENABLE
	FS_CM33_STACK_Init(STACK_TEST_PATTERN, c_ui32StackTestBaseAddr, c_ui32StackTestTopAddr, STACK_TEST_BLOCK_SIZE);
	FsStackTest(&sFusaClassBcommon, c_ui32StackTestBaseAddr, c_ui32StackTestTopAddr, STACK_TEST_BLOCK_SIZE);
#endif
	FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_29);
}

void FsMemTestRtInit(void)
{
	sFlashCrc.ui32PartCrc       = sFlashConfig.ui32StartConditionSeed; 	/* set start seed as input for CRC calculation */
	sFlashCrc.ui32ActualAddress = sFlashConfig.ui32StartAddress; 		/* set start address */
	sFlashCrc.ui32BlockSize     = sFlashConfig.ui32BlockSize;    		/* size of block for CRC testing */
}

void FsFlashTestRt(void)
{

	sFlashCrc.ui32PartCrc = FS_CM33_FLASH_SW16(sFlashCrc.ui32ActualAddress, sFlashCrc.ui32BlockSize, (uint32_t)CRC0, sFlashCrc.ui32PartCrc);

	sFlashCrc.ui32ActualAddress += sFlashCrc.ui32BlockSize;
    if (sFlashCrc.ui32ActualAddress >= sFlashConfig.ui32EndAddress) /* if all the addresses were tested... */
    {
        if (sFlashCrc.ui32PartCrc != sFlashConfig.ui32Checksum) 			/* checksum must be same as calculated in linker */
        {
        	/* Flash test not OK */
        	sFusaClassBcommon.ui32SafetyErrors |= FLASH_TEST_ERROR;
            FsSafeState();
        }
        else
        {
        	/* Flash test done */
        	ui16RtCodeCrcResult 		= sFlashCrc.ui32PartCrc;
        	ui32FlashTestRtCnt++;
        	sFlashCrc.ui32PartCrc       = sFlashConfig.ui32StartConditionSeed; 	/* set start seed as input for CRC calculation */
        	sFlashCrc.ui32ActualAddress = sFlashConfig.ui32StartAddress; 		/* set start address */
        	sFlashCrc.ui32BlockSize     = sFlashConfig.ui32BlockSize;    		/* size of block for CRC testing */
        }
    }
    else
    {
    	/* Calc rest of block size if needed */
    	if((sFlashConfig.ui32EndAddress - sFlashCrc.ui32ActualAddress) < sFlashCrc.ui32BlockSize)
    	{
    		sFlashCrc.ui32BlockSize = sFlashConfig.ui32EndAddress - sFlashCrc.ui32ActualAddress;
    	}
    }
}

/*!
 * @brief   Handling of the safety functions that must be called in interrupt routine.
 *
 *          This function switches between safety functions that are called in interrupt
 *
 * @param   psSafetyCommon       - The pointer of the Common Safety structure
 * @param   psSafetyRamTest      - The pointer of the Safety RAM test structure.
 * @param   psSafetyRamStackTest - The pointer of the Safety RAM test structure for Stack area.
 *
 * @return  None
 */
void FsIsrTests()
{
#if FLASH_TEST_ENABLE
	FsFlashTestRt();
#endif
#if STACK_TEST_ENABLE
	FsStackTest(&sFusaClassBcommon, c_ui32StackTestBaseAddr, c_ui32StackTestTopAddr, STACK_TEST_BLOCK_SIZE);
#endif
    switch (sFusaClassBcommon.ui32FastIsrSafetySwitch)
    {
        case 0: /* CPU registers test that cannot be interrupted */
            FsCpuIsrTest(&sFusaClassBcommon);
            break;
        case 1: /* RAM March test for safety related RAM space */
#if RAM_TEST_ENABLE
            FsRamRuntimeTest(&sFusaClassBcommon, &sSafetyRamBssTest);
#endif
            break;
        case 2: /* RAM March test for memory occupied by the Stack */
#if RAM_STACK_TEST_ENABLE
            FsRamRuntimeTest(&sFusaClassBcommon, &sSafetyRamStackTest);
#endif
            break;
        default:
        	/* Something wrong with ui32FastIsrSafetySwitch counter */
            FsSafeState();
            break;
    }

    sFusaClassBcommon.ui32FastIsrSafetySwitch++;
    if (sFusaClassBcommon.ui32FastIsrSafetySwitch >= 3)
    {
    	sFusaClassBcommon.ui32FastIsrSafetySwitch = 0;
    }
}

/*!
 * @brief   Uninterruptible test of CPU registers.
 *
 *          This function calls the CPU test functions from IEC60730 library.
 *          The function must be called from an interrupt with highest priority.
 *          In case of incorrect flash test result, it updates the safetyErrors variable accordingly.
 *          See IEC60730 library documentation for CPU errors handling !
 *
 * @param   psSafetyCommon - The pointer of the Common Safety structure
 *
 * @return  None
 */
void FsCpuIsrTest(safety_common_t *psSafetyCommon)
{

    /* PRIMASK Secure */
    psSafetyCommon->ui32CpuPrimaskStestResult = FS_CM33_CPU_Primask_S();
    if (psSafetyCommon->ui32CpuPrimaskStestResult == FS_FAIL_CPU_PRIMASK)
    {
        psSafetyCommon->ui32SafetyErrors |= CPU_PRIMASK_ERROR;
        FsSafeState();
    }

    /* Special Secure */

    psSafetyCommon->ui32CpuSpecialStestResult = FS_CM33_CPU_Special8PriorityLevels_S();
    if (psSafetyCommon->ui32CpuSpecialStestResult == FS_FAIL_CPU_SPECIAL)
    {
        psSafetyCommon->ui32SafetyErrors |= CPU_SPECIAL_ERROR;
        FsSafeState();
    }

    /* SP main Secure */
    FS_CM33_CPU_SPmain_S();

    /* SP main limit Secure */
    FS_CM33_CPU_SPmain_Limit_S();

}

/*!
 * @brief   Runtime RAM test.
 *
 *          This function calls the RAM test function from IEC60730 library.
 *          Safety-related part of the RAM is tested in sequence.
 *          Calls SafetyFlashTestHandling function.
 *          In case of incorrect RAM test result, it updates the safetyErrors variable accordingly.
 *
 * @param   psSafetyCommon  - The pointer of the Common Safety structure
 * @param   psSafetyRamTest - The pointer of the Safety RAM test structure.
 *
 * @return  None
 */
void FsRamRuntimeTest(safety_common_t *psSafetyCommon, fs_ram_test_t *psSafetyRamTest)
{
    psSafetyCommon->ui32RamTestRtResult =
    FS_CM33_RAM_Runtime(psSafetyRamTest->ui32RamTestStartAddress, psSafetyRamTest->ui32RamTestEndAddress,
                       (uint32_t *)&psSafetyRamTest->ui32ActualAddress, psSafetyRamTest->ui32BlockSize,
                        psSafetyRamTest->ui32BackupAddress, FS_CM33_RAM_SegmentMarchX);

    if (psSafetyCommon->ui32RamTestRtResult == FS_FAIL_RAM)
    {
        psSafetyCommon->ui32SafetyErrors |= RAM_TEST_ERROR;
        FsSafeState();
    }

    /* Test if whole RAM was tested, only for example validation */
    if (psSafetyRamTest->ui32RamTestStartAddress == psSafetyRamTest->ui32ActualAddress)
    {
    	ui32RamRuntimeDoneCnt++;
    }

}

/*!
 * @brief   Initialization of Safety Flash test.
 *
 *          Inits the Flash test variables, In case of secondary core, this test is performed in
 *          RAM area dedicated for code an data.
 *
 * @param   psFlashCrc    - The pointer of the Flash CRC structure.
 * @param   psFlashConfig - The pointer of the Safety Flash test configuration structure.
 *
 * @return  None
 */
void FsFlashTestInit(fs_flash_runtime_params_t *psFlashCrc, fs_flash_cfg_params_t *psFlashConfig, fs_crc_t *psOfflineCrc)
{
    psFlashConfig->ui32StartAddress = psOfflineCrc->ui32StartAddr;
    psFlashConfig->ui32EndAddress 	= psOfflineCrc->ui32EndAddr;
    psFlashConfig->ui32Checksum 	= psOfflineCrc->ui32OfflineCRC;

    psFlashConfig->ui32Size               = psFlashConfig->ui32EndAddress - psFlashConfig->ui32StartAddress;
    psFlashConfig->ui32BlockSize          = FLASH_TEST_BLOCK_SIZE;
    psFlashConfig->ui32StartConditionSeed = (uint32_t)FLASH_TEST_CONDITION_SEED;

    psFlashCrc->ui32ActualAddress = psFlashConfig->ui32StartAddress;    /* start address */
    psFlashCrc->ui32PartCrc       = psFlashConfig->ui32StartConditionSeed;    /* initial seed */
    psFlashCrc->ui32BlockSize     = (psFlashConfig->ui32Size < psFlashConfig->ui32BlockSize) ? psFlashConfig->ui32Size : psFlashConfig->ui32BlockSize;
}

/*!
 * @brief   Initialization of Safety Flash data test.
 *
 *          Inits the Flash test variables, In case of secondary core, this test is performed in
 *          RAM area dedicated for code an data.
 *
 * @param   psFlashCrc    - The pointer of the Flash CRC structure.
 * @param   psFlashConfig - The pointer of the Safety Flash test configuration structure.
 *
 * @return  None
 */
void FsFlashDataTestInit(fs_flash_runtime_params_t *psFlashCrc, fs_flash_cfg_params_t *psFlashConfig)
{
    psFlashConfig->ui32StartAddress = c_sfsCRC_data.ui32StartAddr;
    psFlashConfig->ui32EndAddress	= c_sfsCRC_data.ui32EndAddr;
    psFlashConfig->ui32Checksum 	= c_sfsCRC_data.ui32OfflineCRC;

    psFlashConfig->ui32Size = psFlashConfig->ui32EndAddress - psFlashConfig->ui32StartAddress;
    psFlashConfig->ui32BlockSize = FLASH_TEST_BLOCK_SIZE;
    psFlashConfig->ui32StartConditionSeed = (uint32_t)FLASH_TEST_CONDITION_SEED;

    psFlashCrc->ui32ActualAddress  = psFlashConfig->ui32StartAddress;    /* start address */
    psFlashCrc->ui32PartCrc = psFlashConfig->ui32StartConditionSeed;     /* initial seed for realtime crc */
    psFlashCrc->ui32BlockSize = (psFlashConfig->ui32Size < psFlashConfig->ui32BlockSize) ? psFlashConfig->ui32Size : psFlashConfig->ui32BlockSize;
}

/*!
 * @brief   After-reset Flash test.
 *
 *          This function calls the flash test function from IEC60730 library.
 *          Safety-related part of the flash is tested at once.
 *          In case of incorrect flash test result, it updates the safetyErrors variable accordingly.
 *
 * @param   psSafetyCommon - The pointer of the Common Safety structure
 * @param   psFlashConfig  - The pointer of the Safety Flash test configuration structure.
 *
 * @return  None
 */

void FsFlashTestAr(safety_common_t *psSafetyCommon, fs_flash_cfg_params_t *psFlashConfig, uint16_t *pCrcResult)
{
	/* Copy start condition seed */
	*pCrcResult = (uint16_t)psFlashConfig->ui32StartConditionSeed;
	/* Do CRC */
    psSafetyCommon->ui32FlashTestResult = FS_CM33_FLASH_SW16(psFlashConfig->ui32StartAddress, psFlashConfig->ui32Size, (uint32_t)CRC0, psFlashConfig->ui32StartConditionSeed);

    *pCrcResult = psSafetyCommon->ui32FlashTestResult;

    if (psFlashConfig->ui32Checksum != psSafetyCommon->ui32FlashTestResult)
    {
        psSafetyCommon->ui32SafetyErrors |= FLASH_TEST_ERROR;
        FsSafeState();
    }
}


/*!
 * @brief   Initialization of Safety RAM test.
 *
 *          Inits the RAM test variables
 *
 * @param   psSafetyRamTest - The pointer of the RAM test structure.
 * @param   pSafetyRamStart - The pointer of the RAM test start address.
 * @param   pSafetyRamEnd   - The pointer of the RAM test end address.
 *
 * @return  None
 */

void FsRamTestInit(fs_ram_test_t *psSafetyRamTest, uint32_t *pSafetyRamStart, uint32_t *pSafetyRamEnd, uint32_t *pSafetyRamTestBackup)
{
    psSafetyRamTest->ui32RamTestStartAddress = (uint32_t)pSafetyRamStart;
    psSafetyRamTest->ui32RamTestEndAddress   = (uint32_t)pSafetyRamEnd;
    psSafetyRamTest->ui32DefaultBlockSize 	 = RAM_TEST_BACKUP_SIZE;
    psSafetyRamTest->ui32BlockSize 			 = RAM_TEST_BLOCK_SIZE;
    psSafetyRamTest->ui32ActualAddress 		 = psSafetyRamTest->ui32RamTestStartAddress;
    psSafetyRamTest->ui32BackupAddress 		 = (uint32_t)pSafetyRamTestBackup;
}

/*!
 * @brief   After-reset RAM test.
 *
 *          This function calls the RAM test function from IEC60730 library.
 *          Safety-related part of the RAM is tested at once.
 *          In case of incorrect RAM test result, it updates the safetyErrors variable accordingly.
 *
 * @param   psSafetyCommon  - The pointer of the Common Safety structure
 * @param   psSafetyRamTest - The pointer of the Safety RAM test structure.
 *
 * @return  None
 */
void FsRamTestAr(safety_common_t *psSafetyCommon, fs_ram_test_t *psSafetyRamTest)
{
    psSafetyCommon->ui32RamTestArResult = FS_CM33_RAM_AfterReset(psSafetyRamTest->ui32RamTestStartAddress, \
                                                             psSafetyRamTest->ui32RamTestEndAddress,   \
                                                             psSafetyRamTest->ui32DefaultBlockSize,    \
                                                             psSafetyRamTest->ui32BackupAddress,       \
                                                             FS_CM33_RAM_SegmentMarchC);

    if (psSafetyCommon->ui32RamTestArResult == FS_FAIL_RAM)
    {
        psSafetyCommon->ui32SafetyErrors |= RAM_TEST_ERROR;
        FsSafeState();
    }
}

/*!
 * @brief   Stack test.
 *
 *          This function calls the STACK test function from IEC60730 library
 *          Stack is tested for underflow and overflow condition.
 *          In case of incorrect Stack test result, it updates the safetyErrors variable accordingly.
 *
 * @param   psSafetyCommon - The pointer of the Common Safety structure
 *
 * @return  None
 */
void FsStackTest(safety_common_t *psSafetyCommon, uint32_t firstAddress, uint32_t secondAddress, uint32_t blockSize)
{
    psSafetyCommon->ui32StackTestResult = FS_CM33_STACK_Test(STACK_TEST_PATTERN, firstAddress, secondAddress, blockSize);

    if(psSafetyCommon->ui32StackTestResult == FS_FAIL_STACK)
    {
        psSafetyCommon->ui32SafetyErrors |= STACK_TEST_ERROR;
        FsSafeState();
    }
}

/*!
 * @brief   Initialization of Clock test
 *
 *          Attach the source clocks to FREQME module. Sets detection limits.
 *			Initialize ui32FreqmeDelayClks for timeout detection.
 * @param   None
 *
 * @return  None
 */
void FsClockTestInit()
{
	ui32FreqmeDelayClks = 0;
	/* Attach correct clocks */
    INPUTMUX_AttachSignal(INPUTMUX0, 0UL, kINPUTMUX_Fro12MToFreqmeasRef);
    INPUTMUX_AttachSignal(INPUTMUX0, 0UL, kINPUTMUX_CpuAhbClkToFreqmeasTar);

    FREQME_SetMinExpectedValue(FREQME0,CLOCK_TEST_LO_LIM);
    FREQME_SetMaxExpectedValue(FREQME0,CLOCK_TEST_HI_LIM);
    ui32FreqmeHiLim = CLOCK_TEST_HI_LIM;
}

/*!
 * @brief  Performs a after reset clock test using the FREQME module to ensure clock integrity.
 *
 * This function checks the status and result of the FREQME hardware module to verify that the system clock
 * is operating within expected limits. It handles various fault conditions such as:
 * - Result not ready
 * - Frequency above maximum threshold
 * - Frequency below minimum threshold
 *
 * If any fault is detected, it logs the error, updates fault counters, and transitions the system to a safe state.
 * It also performs software-level boundary checks using FuSaCheckLevelHi and FuSaCheckLevelLo functions.
 * After the test, it resets the FREQME status and restarts the measurement cycle.
 *
 * @return None.
 */
void FsClockTestAr()
{
	/* Start measurement */
	FREQME_StartMeasurementCycle(FREQME0);
	/* Initialize status var */
	ui32FreqmeStat = 0;
	/* Wait until result ready or timeout */
	while ((ui32FreqmeStat&FREQME_CTRLSTAT_RESULT_READY_STAT_MASK)==0)
	{
		/* Read status reg */
		ui32FreqmeStat = FREQME0->CTRLSTAT;
		/* Increment timeout */
		ui32FreqmeDelayClks++;
		/* Timeout test */
		if (ui32FreqmeDelayClks > FS_FREQME_TIMEOUT)
		{
			sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
			FsSafeState();
		}
	}
	/* Check out of range flag */
	if (ui32FreqmeStat&FREQME_CTRLSTAT_GT_MAX_STAT_MASK)
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
		FsSafeState();
	}
	/* Check out of range flag */
	if (ui32FreqmeStat&FREQME_CTRLSTAT_LT_MIN_STAT_MASK)
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
		FsSafeState();
	}
	/* Get result */
	ui32FreqmeRes = (FREQME0->CTRL_R & FREQME_CTRL_R_RESULT_MASK);
	/* Do SW checks */
	if(FuSaCheckLevelHi((uint16_t)ui32FreqmeRes, CLOCK_TEST_HI_LIM, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
	}
	if(FuSaCheckLevelLo((uint16_t)ui32FreqmeRes, CLOCK_TEST_LO_LIM, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
	}
	/* Check global fault value */
	FsCheckGlobalFault();
	/* Clear status reg */
	FREQME0->CTRLSTAT = FREQME_CTRLSTAT_RESULT_READY_STAT_MASK;
	/* For debug only */
	ui32FreqmeStat = FREQME0->CTRLSTAT;

	/* Start measurement for runtime */
	FREQME_StartMeasurementCycle(FREQME0);
}

/*!
 * @brief   FREQME module fault injection init
 *
 * @param   None
 *
 * @return  None
 */
void FsClockTestFaultInjInit()
{
	/* Clear timeout var */
	ui32FreqmeDelayClks = 0;
	/* Attach incorrect clocks */
    INPUTMUX_AttachSignal(INPUTMUX0, 0UL, kINPUTMUX_CpuAhbClkToFreqmeasRef);
    INPUTMUX_AttachSignal(INPUTMUX0, 0UL, kINPUTMUX_CpuAhbClkToFreqmeasTar);
	FREQME_SetMinExpectedValue(FREQME0,CLOCK_TEST_LO_LIM);
    FREQME_SetMaxExpectedValue(FREQME0,CLOCK_TEST_HI_LIM);	
}

/*!
 * @brief  Performs an asynchronous fault injection test on the system clock using the FREQME module.
 *
 * This function initiates a clock measurement cycle and waits for the result to become ready.
 * If the result is not ready within a defined timeout, it logs a clock test error and transitions
 * the system to a safe state. Once the result is available, it checks for out-of-range flags
 * (greater than max or less than min). If no fault is detected when one is expected, it logs a
 * fault injection error and triggers a safe state transition.
 *
 * This test is used to validate the system's ability to detect clock faults under fault injection conditions.
 *
 * @return None.
 */
void FsClockTestFaultInjAr()
{
	/* Clear variables */
	ui32FsClockFaultInjection = 0;
	ui32FreqmeStat = 0;
	/* Start measurement */
	FREQME_StartMeasurementCycle(FREQME0);
	/* Wait until result ready or timeout */
	while ((ui32FreqmeStat&FREQME_CTRLSTAT_RESULT_READY_STAT_MASK)==0)
	{
		/* Read status */
		ui32FreqmeStat = FREQME0->CTRLSTAT;
		/* Inc timeout counter */
		ui32FreqmeDelayClks++;
		/* Check timeout */
		if (ui32FreqmeDelayClks > FS_FREQME_TIMEOUT)
		{
			/* Result no ready until timeout, something wrong with FREQME module */
			ui32FreqmeTimeout++;
			sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
			FsSafeState();
		}
	}

	/* Read result just for debug */
	ui32FreqmeResFi = (FREQME0->CTRL_R & FREQME_CTRL_R_RESULT_MASK);

	/* Out of range flag is needed */
	if (ui32FreqmeStat&FREQME_CTRLSTAT_GT_MAX_STAT_MASK)
	{
		ui32FsClockFaultInjection++;
	}
	/* Out of range flag is needed */
	if (ui32FreqmeStat&FREQME_CTRLSTAT_LT_MIN_STAT_MASK)
	{
		ui32FsClockFaultInjection++;
	}

	/* Is FREQME module invalid */
	if(ui32FsClockFaultInjection == 0)
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_FI_ERROR;
		FsSafeState();
	}

	/* Clear status reg */
	FREQME0->CTRLSTAT = (FREQME_CTRLSTAT_RESULT_READY_STAT_MASK | FREQME_CTRLSTAT_GT_MAX_STAT_MASK | FREQME_CTRLSTAT_LT_MIN_STAT_MASK);
	/* Prepare for runtime test */
	FREQME_StartMeasurementCycle(FREQME0);
}

/*!
 * @brief  Performs a runtime clock test using the FREQME module to ensure clock integrity.
 *
 * This function checks the status and result of the FREQME hardware module to verify that the system clock
 * is operating within expected limits. It handles various fault conditions such as:
 * - Result not ready
 * - Frequency above maximum threshold
 * - Frequency below minimum threshold
 *
 * If any fault is detected, it logs the error, updates fault counters, and transitions the system to a safe state.
 * It also performs software-level boundary checks using FuSaCheckLevelHi and FuSaCheckLevelLo functions.
 * After the test, it resets the FREQME status and restarts the measurement cycle.
 *
 * @return None.
 */
void FsClockTestRt()
{
	/* Get status */
	ui32FreqmeStat = FREQME0->CTRLSTAT;

	/* Result not ready, something is wrong with FREQME module */
	if(!(ui32FreqmeStat&FREQME_CTRLSTAT_RESULT_READY_STAT_MASK))
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
		ui32FsClockTestFaults |= CLOCK_TEST_NOT_READY;
		sFsFailCnt.ui32ClkNotReady++;
		FsSafeState();
	}

	/* Out of range flag */
	if (ui32FreqmeStat&FREQME_CTRLSTAT_GT_MAX_STAT_MASK)
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
		ui32FsClockTestFaults |= CLOCK_TEST_GT_FAULT;
		sFsFailCnt.ui32ClkGt++;
		FsSafeState();
	}
	/* Out of range flag */
	if (ui32FreqmeStat&FREQME_CTRLSTAT_LT_MIN_STAT_MASK)
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
		ui32FsClockTestFaults |= CLOCK_TEST_LT_FAULT;
		sFsFailCnt.ui32ClkLt++;
		FsSafeState();
	}

	/* Get result */
	ui32FreqmeRes = (FREQME0->CTRL_R & FREQME_CTRL_R_RESULT_MASK);
	/* Do SW checks */
	if(FuSaCheckLevelHi((uint16_t)ui32FreqmeRes, CLOCK_TEST_HI_LIM, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
	}
	if(FuSaCheckLevelLo((uint16_t)ui32FreqmeRes, CLOCK_TEST_LO_LIM, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= CLOCK_TEST_ERROR;
	}
	/* Check global fault var */
	FsCheckGlobalFault();
	/* Debug FREQME->ITRC */
	FREQME_SetMaxExpectedValue(FREQME0,ui32FreqmeHiLim);
	/* Clear status reg */
	FREQME0->CTRLSTAT = FREQME_CTRLSTAT_RESULT_READY_STAT_MASK;
	/* Start measurement */
	FREQME_StartMeasurementCycle(FREQME0);
}

/*!
 * @brief  Performs interrupt latency monitoring by INTM (interrupt monitor)
 *
 * This function is called in ADC0 interrupt and performs several safety checks and actions
 * - Acknowledges the interrupt manually via the INTM interface.
 * - Captures and stores the interrupt latency.
 * - Updates the maximum observed latency if the current one exceeds it.
 * - Checks the interrupt monitor status for errors and logs them if present.
 * - Clears the interrupt timer counter to prepare for the next measurement.
 *
 * If an ADC-related interrupt monitor error is detected, the function sets the global fault flag
 * and increments the ADC error counter.
 *
 * @note This function is part of a safety monitoring mechanism and contributes to functional safety diagnostics.
 */
void FsIntmAdc0(void)
{
	/* Acknowledge vector manually */
	INTM0->INTM_IACK = ADC0_IRQn;
	/* Store actual latency */
	ui32Adc0IntmDelay = INTM0->MON[0].INTM_TIMER;
	if(ui32Adc0IntmDelay > ui32Adc0IntmDelayMax)
	{
		ui32Adc0IntmDelayMax = ui32Adc0IntmDelay;
	}
	/* Read the status before clear the counter */
	if (INTM0->MON[0].INTM_STATUS & INTM_MON_INTM_STATUS_STATUS_MASK)
	{
		sFusaClassBcommon.ui32SafetyErrors |= INTM_ADC_ERROR;
		ui32FsGlobalFault = FS_GLOBAL_FAULT;
		ui32IntmAdcErrCnt++;
	}
	/* Clear counter */
	INTM0->MON[0].INTM_TIMER = 0;
}

void FsIsrXcheckInit(void)
{
	ui32FuSaIsrFastCnt = 0;
}

void FsIsrXcheckFast(void)
{
	ui32FuSaIsrFastCnt++;
}

/**
 * @brief Performs periodic safety checks on the fast ISR execution rate.
 *
 * This function is called slower periodic ISR to verify that the fast interrupt
 * service routine (ISR) is executing within expected bounds.
 *
 * The function performs the following actions:
 * - Updates the safety flow monitor at multiple checkpoints.
 * - Checks if the fast ISR counter exceeds the high limit threshold.
 * - Checks if the fast ISR counter falls below the low limit threshold.
 * - Logs ISR timing errors if any threshold is violated.
 * - Stores the current fast ISR count for debugging.
 * - Resets the fast ISR counter for the next monitoring cycle.
 *
 * @note This function is part of the functional safety framework and helps detect timing anomalies
 *       in the fast ISR execution.
 */
void FsIsrXcheckSlow(void)
{
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_8);

	/* Check fast loop counter */
	if(FuSaCheckLevelHi(ui32FuSaIsrFastCnt,FUSA_ISR_X_CHECK_HI_LIM, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ISR_TIMING_ERROR;
	}
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_9);
	/* Check fast loop counter */
	if(FuSaCheckLevelLo(ui32FuSaIsrFastCnt,FUSA_ISR_X_CHECK_LO_LIM, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ISR_TIMING_ERROR;
	}
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_10);
	 /* For debug */
	ui32FuSaIsrFastCntOld = ui32FuSaIsrFastCnt;
	/* Clear counter */
	ui32FuSaIsrFastCnt = 0;
}

void FsHeartbeatFast(void)
{
	/* Keep the define to maximum */
	if (ui32FuSaHeartbeatFastCnt != UINT32_MAX)
	{
		ui32FuSaHeartbeatFastCnt++;
	}
}

void FsHeartbeatReset(void)
{
	ui32FuSaHeartbeatFastCnt = 0;
}

void FsHeartbeatCheckSlow(void)
{
	/* Check fast loop counter */
	if(FuSaCheckLevelHi32(ui32FuSaHeartbeatFastCnt, HEARTBEAT_TIMEOUT_HI_LIM, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= HEARTBEAT_ERROR;
	}
}

void FsTemperatureFast(void)
{
	/* Keep the define to maximum */
	if (ui32FuSaTemperatureFastCnt != UINT32_MAX)
	{
		ui32FuSaTemperatureFastCnt++;
	}
}

void FsTemperatureReset(void)
{
	ui32FuSaTemperatureFastCnt = 0;
}

void FsTemperatureCheckSlow(void)
{
	/* Check fast loop counter */
	if(FuSaCheckLevelHi32(ui32FuSaTemperatureFastCnt, TEMP_TIMEOUT_HI_LIM, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= HEARTBEAT_ERROR;
	}
}

/* Not implemented */
void FsErmEimAr(void)
{
	uint32_t ui32EimRamTemp;
	/* Inject databit mask. */
	EIM_InjectDataBitError(EIM0, kEIM_MemoryChannelRAME, 0x01UL);
	/* Enable error injection channel. */
	EIM_EnableErrorInjectionChannels(EIM0, kEIM_MemoryChannelRAMEEnable);
	/* Enable global error injection. */
	EIM_EnableGlobalErrorInjection(EIM0, true);
	ui32EimRamTemp = ui32EimRead;
	while (1)
	{
		ui32ErmSt0 = ERM0->SR0;
		ui32ErmSt1 = ERM0->SR1;
		if (ui32ErmSt0 > 0)
		{
			break;
		}
		if (ui32ErmSt1 > 0)
		{
			break;
		}
	}
	ERM0->SR0 = 0xFFFFFFFF;
	ERM0->SR1 = 0xFFFFFFFF;
	EIM_DisableErrorInjectionChannels(EIM0, kEIM_MemoryChannelRAMFEnable);
	EIM_EnableGlobalErrorInjection(EIM0, false);
}

void FsErmEccRt(void)
{
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_12);
	/* Check error recording module status */
	if(ERM0->SR0 > 0)
	{
		sFusaClassBcommon.ui32SafetyErrors |= ECC_ERROR;
		ui32FsGlobalFault = FS_GLOBAL_FAULT;
		FsSafeState();
	}
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_13);
	if(ERM0->SR1 > 0)
	{
		sFusaClassBcommon.ui32SafetyErrors |= ECC_ERROR;
		ui32FsGlobalFault = FS_GLOBAL_FAULT;
		FsSafeState();
	}
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_14);
}

/*!
 * @brief  Finalizes and validates the functional safety flow check.
 *
 * This function determines whether the flow has completed correctly or if a fault has occurred.
 * It uses a fault injection flag to distinguish between normal and test modes. If a fault is detected
 * when not expected, or not detected when expected, it sets a global fault, logs the error, and transitions
 * the system to a safe state. The fault injection flag is toggled accordingly.
 *
 * @param[in,out] ui32FaultCounter Pointer to the fault counter variable.
 * @param[in]     ui32FaultMask    Bitmask representing the specific fault to log.
 * @param[in,out] ui32FlowFi       Pointer to the fault injection mode flag (0 = normal, 1 = test).
 *
 * @return None.
 */
void FsFlowCheckEnd(uint32_t *ui32FaultCounter, uint32_t ui32FaultMask, uint32_t *ui32FlowFi)
{
	if(*ui32FlowFi)
	{
		/* Flow fault expected */
		if (*ui32FaultCounter > 0)
		{
			*ui32FaultCounter = 0;
		}
		else
		{
			sFusaClassBcommon.ui32SafetyErrors |= ui32FaultMask;
			ui32FsGlobalFault = FS_GLOBAL_FAULT;
			FsSafeState();
		}
		/* Set normal mode */
		*ui32FlowFi = 0;
	}
	else
	{
		/* Flow fault */
		if (*ui32FaultCounter > 0)
		{
			sFusaClassBcommon.ui32SafetyErrors |= ui32FaultMask;
			ui32FsGlobalFault = FS_GLOBAL_FAULT;
			FsSafeState();
		}
		/* Set fault injection mode */
		*ui32FlowFi = 1;
	}
}

/*!
 * @brief  Checks the cause of the last system reset and handles safety-related reset conditions.
 *
 * This function reads the system reset status register to determine the cause of the last reset.
 * It sets corresponding flags in the reset status structure and, if any functional safety-related
 * reset condition is detected, it logs a safety error and transitions the system to a safe state.
 *
 * @note This function clears previous safety errors and reset flags before performing the check.
 *
 * @return None.
 */
void FsResetCheck(void)
{
	/* Init, clear errors */
	sFusaClassBcommon.ui32SafetyErrors = 0;
	ui32FusaReset = 0;
	ui32ResetType = CMC0->SRS;
	if (ui32ResetType&CMC_SRS_FATAL_MASK)
	{
		sReset.ui32Fatal = 1;
		ui32FusaReset = 1;
	}
	if (ui32ResetType&CMC_SRS_SCG_MASK)
	{
		sReset.ui32ClockGen = 1;
		ui32FusaReset = 1;
	}
	if (ui32ResetType&CMC_SRS_WWDT0_MASK)
	{
		sReset.ui32Wd = 1;
		ui32FusaReset = 1;
	}
	if (ui32ResetType&CMC_SRS_CPU1_MASK)
	{
		sReset.ui32Cpu1 = 1;
		ui32FusaReset = 1;
	}
	if (ui32ResetType&CMC_SRS_LOCKUP_MASK)
	{
		sReset.ui32Lockup = 1;
		ui32FusaReset = 1;
	}
	if (ui32ResetType&CMC_SRS_RSTACK_MASK)
	{
		sReset.ui32ResetLogic = 1;
		ui32FusaReset = 1;
	}
	if (ui32ResetType&CMC_SRS_SECVIO_MASK)
	{
		sReset.ui32Security = 1;
		ui32FusaReset = 1;
	}
	if (ui32ResetType&CMC_SRS_TAMPER_MASK)
	{
		sReset.ui32Tamper = 1;
		ui32FusaReset = 1;
	}

	if(ui32FusaReset)
	{
		sFusaClassBcommon.ui32SafetyErrors |= RESET_ERROR;
		FsSafeState();
	}
}

/*!
 * @brief  Performs watchdog test to ensure watchdog functionality.
 *
 * This function enables watchdog module and wait for a SW flag which is set in watchdog interrupt below.
 *
 * If any fault is detected, it logs the error, updates fault counters, and transitions the system to a safe state.
 * It also performs software-level boundary checks using FuSaCheckLevelHi and FuSaCheckLevelLo functions.
 * After the test, it resets the FREQME status and restarts the measurement cycle.
 *
 * @return None.
 */
void FsWatchdogTest()
{
	ui32WdIntDone = 0;
	SYSCON->CLOCK_CTRL |= SYSCON_CLOCK_CTRL_FRO1MHZ_CLK_ENA_MASK;   /* Enable FRO_1MHz */
	SYSCON->WDT0CLKDIV = 0;                                         /* WD clock 1MHz */

	CLOCK_EnableClock(kCLOCK_Wwdt0);

	WWDT0->TC     = WWDT_TC_COUNT(FS_WD_TIMEOUT);
	WWDT0->MOD    = WWDT_MOD_WDRESET(0)  	/* Interrupt mode */
			      | WWDT_MOD_WDEN(1);		/* Enable */
	WWDT0->WINDOW = FS_WD_TIMEOUT; 				/* Disable Window mode */

	WWDT0->WARNINT = WWDT_WARNINT_WARNINT(0xFF);

	FS_WD_REFRESH;
	NVIC_SetPriority(WWDT0_IRQn, 0U);
	NVIC_EnableIRQ(WWDT0_IRQn);

	while(1)
	{
		ui32WdWaitCnt++;
		ui32ItrcStat0 = ITRC0->STATUS;
		ui32ItrcStat1 = ITRC0->STATUS1;
		/* wait for interrupt */
		if(ui32WdIntDone)
		{
			break;
		}

		if (FuSaCheckLevelHi32(ui32WdWaitCnt, FS_WD_TIMEOUT_CNT, &ui32FsGlobalFault))
		{
			sFusaClassBcommon.ui32SafetyErrors |= WDOG_TEST_ERROR;
			FsSafeState();
		}
	}
#if WD_RESET_ENABLE
	WWDT0->MOD |= WWDT_MOD_WDRESET_MASK; 	/* Reset mode */
#endif
}

/*!
 * @brief  Performs watchdog interrupt routine to ensure watchdog functionality.
 *
 * This function reads watchdog status, clear flags, increments interrupt counter,
 * sets software flag and refresh counter.
 *
 * @return None.
 */
void WWDT0_IRQHandler()
{
	ui32WdIntCnt++;
	ui32WdIntDone = 1;

	uint32_t wdtStatus = WWDT_GetStatusFlags(WWDT0);

	/* The chip will reset before this happens */
	if (wdtStatus & kWWDT_TimeoutFlag)
	{
		WWDT_ClearStatusFlags(WWDT0, kWWDT_TimeoutFlag);
	}

	/* Handle warning interrupt */
	if (wdtStatus & kWWDT_WarningFlag)
	{
		/* A watchdog feed didn't occur prior to warning timeout */
		WWDT_ClearStatusFlags(WWDT0, kWWDT_WarningFlag);

	}
	FS_WD_REFRESH;
}

void FsWatchdogDisable()
{

	/* Cutoff input clock */
	SYSCON->CLOCK_CTRL &= ~SYSCON_CLOCK_CTRL_FRO1MHZ_CLK_ENA_MASK;   /* Enable FRO_1MHz */
}

/**
 * @brief Performs a fault injection test on the PWM1 module and verifies fault handling.
 *
 * This function simulates a fault condition on the PWM1 module by setting the fault test bit.
 * It waits for a short duration to allow the fault to register, then clears the fault test bit.
 * After another short delay, it reads the fault status register to determine if the expected
 * fault was triggered. If the expected fault is detected, it clears the fault flags. If not,
 * it sets a global safety error and transitions the system to a safe state.
 *
 * @note This function assumes a system clock of 150 MHz for delay calculations.
 *       It modifies global variables and hardware registers directly.
 *
 * @global ui32PwmFaults Used to store the current PWM fault status.
 * @global sFusaClassBcommon.ui32SafetyErrors Updated with PWM fault error if unexpected behavior occurs.
 *
 * @warning This function may trigger a system safe state if fault behavior is not as expected.
 */
void FsPwmFaultTestAr()
{
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_7);
	/* Start inject fault */
    PWM_SET_INJ_FAULT(PWM1);
	SDK_DelayAtLeastUs(100U,150000000U);
	/* Stop inject fault */
	PWM_CLR_INJ_FAULT(PWM1);
	SDK_DelayAtLeastUs(100U,150000000U);
	/* Read PWM fault registers */
	ui32PwmFaults = PWM1->FSTS & PWM_FSTS_FFLAG_MASK;

	/* We need to see either 0x1 or 0x3 */
	if((ui32PwmFaults == 0x1) || (ui32PwmFaults == 0x3))
	{
		/* Expected behavior, clear injected faults */
		PWM1->FSTS = (PWM1->FSTS & ~PWM_FSTS_FFLAG_MASK) | PWM_FSTS_FFLAG(0xF);
	}
	else
	{
		/* Unexpected behavior, set global fault */
		sFusaClassBcommon.ui32SafetyErrors |= PWM_FI_ERROR;
		FsSafeState();
	}
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_8);
}

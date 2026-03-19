/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_common.h"
#include "idd_test_helper.h"
#include "fsl_debug_console.h"
#include "coremark_helper.h"

#include "fsl_pm_core.h"
#include "app.h"
#include "fsl_ce.h"
#include "fsl_ce_if.h"
#include "fsl_ce_cmd.h"
#include "fsl_mu.h"
#include "ce_support.h"
#include "fsl_cmc.h"
#include "fsl_spc.h"
#include "fsl_ccm32k.h"
#include "core_cm33.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

 /*******************************************************************************
 * Prototype
 ******************************************************************************/
static uint32_t Get_ClockOutOptions(void);

/*******************************************************************************
 * Variables
 ******************************************************************************/

AT_ALWAYS_ON_DATA(uint32_t g_irqMask);

volatile uint32_t calcualte_time_start;
volatile uint32_t calcualte_time_end;
volatile uint32_t secs_ret;

const spc_active_mode_regulators_config_t kDCDCLowSYSNormalCoreMid =
{
    .bandgapMode                        = kSPC_BandgapEnabledBufferDisabled, 
    .lpBuff                             = false,
    .DCDCOption.DCDCVoltage             = kSPC_DCDC_LowUnderVoltage, /* DCDC regulate to 0.95V. */
    .DCDCOption.DCDCDriveStrength       = kSPC_DCDC_NormalDriveStrength,
    .SysLDOOption.SysLDOVoltage         = kSPC_SysLDO_NormalVoltage,     /*SYS LDO regulate to 1.8V */
    .SysLDOOption.SysLDODriveStrength   = kSPC_SysLDO_NormalDriveStrength,
    .CoreLDOOption.CoreLDOVoltage       = kSPC_CoreLDO_MidDriveVoltage, /* Core LDO regulate to 1.05V. */
    .CoreLDOOption.CoreLDODriveStrength = kSPC_CoreLDO_NormalDriveStrength,
};

const spc_active_mode_regulators_config_t kDCDCLowDSLowSYSNormalCoreMid =
{
    .bandgapMode                        = kSPC_BandgapEnabledBufferDisabled, 
    .lpBuff                             = false,
    .DCDCOption.DCDCVoltage             = kSPC_DCDC_MidVoltage,          /* DCDC regulate to 1.25V. */
    .DCDCOption.DCDCDriveStrength       = kSPC_DCDC_LowDriveStrength,
    .SysLDOOption.SysLDOVoltage         = kSPC_SysLDO_NormalVoltage,     /*SYS LDO regulate to 1.8V */
    .SysLDOOption.SysLDODriveStrength   = kSPC_SysLDO_NormalDriveStrength,
    .CoreLDOOption.CoreLDOVoltage       = kSPC_CoreLDO_MidDriveVoltage, /* Core LDO regulate to 1.05V. */
    .CoreLDOOption.CoreLDODriveStrength = kSPC_CoreLDO_NormalDriveStrength,
};

const spc_active_mode_regulators_config_t kDCDCSafeSYSNormalCoreNormal =
{
    .bandgapMode                        = kSPC_BandgapEnabledBufferDisabled, 
    .lpBuff                             = false,
    .DCDCOption.DCDCVoltage             = kSPC_DCDC_SafeModeVoltage, /* DCDC safe mode voltage 1.8 */
    .DCDCOption.DCDCDriveStrength       = kSPC_DCDC_NormalDriveStrength,
    .SysLDOOption.SysLDOVoltage         = kSPC_SysLDO_NormalVoltage,     /*SYS LDO regulate to 1.8V */
    .SysLDOOption.SysLDODriveStrength   = kSPC_SysLDO_NormalDriveStrength,
    .CoreLDOOption.CoreLDOVoltage       = kSPC_CoreLDO_NormalVoltage, /* Core LDO regulate to 1.1V. */
    .CoreLDOOption.CoreLDODriveStrength = kSPC_CoreLDO_NormalDriveStrength,      
};

/*******************************************************************************
 * Code
 ******************************************************************************/
/*
 * @brief Check if clockout is enabled
 *
 * @param None
 * @retval clock out state
 */
static uint32_t Get_ClockOutOptions(void)
{
    uint32_t perip_clockout;

    perip_clockout = (CCM32K->CGC32K & CCM32K_CGC32K_CLK_OE_32K_MASK);

    return(perip_clockout);
}

/*
 * @brief Preapare and send MCU to Low Power
 *
 * @param selected low power mode
 * @retval None
 */
void cpu_to_lowpower(uint8_t lowpower_mode)
{
      uint32_t timeoutUs = 10000UL;
  
      if(Get_ClockOutOptions() != false)
      {
        timeoutUs = APP_GetWakeupTimeout();
      }
      else
      {
         APP_start_low_power();
      }
      APP_SetConstraints(lowpower_mode);
      g_irqMask = DisableGlobalIRQ();
      PM_EnablePowerManager(true);            
      PM_EnterLowPower(timeoutUs);
      PM_EnablePowerManager(false);
      EnableGlobalIRQ(g_irqMask);
      APP_ReleaseConstraints(lowpower_mode);   
}


/*
 * @brief Start running coremank in a loop for the selected time in the terminal
 *
 * @param None
 * @retval None
 */
void cpu_coremark_loop(void)
{
      uint8_t timeoutSec = 0UL;      
      
      timeoutSec = APP_Get_timeout();
      calcualte_time_start = CMHELPER_TimerGetCount();
      secs_ret = 0;  
            
      while(secs_ret < timeoutSec)
      {                    
          /* Start Coremark iterations */
          CMHELPER_RunCoremark(); 
          /* Calculate time to stop the test */
          calcualte_time_end = CMHELPER_TimerGetCount();                
          secs_ret =((calcualte_time_end-calcualte_time_start) / CMHELPER_TimerGetClockFreq());
      }
}

/*
 * @brief Start running coremank and LCE Matrix multiplication in a loop for 
 *         the selected time in the terminal
 *
 * @param None
 * @retval None
 */
void cpu_coremark_lce_loop(void)
{
      uint8_t timeoutSec = 0UL;
  
       /* LCE Init */
      PRINTF("Coremark and LCE Init\n");
      BOARD_CE_Init();
      
      timeoutSec = APP_Get_timeout();
      calcualte_time_start = CMHELPER_TimerGetCount();
      secs_ret = 0;
      
      /* Config the Matrix multiplication */
      CE_config_MatrixMul_F32();
            
      while(secs_ret < timeoutSec)
      {    
        
          /* Start MatrixF32 with LCE */
          CE_execute_MatrixMul_F32();
        
          /* Start Coremark iterations */
          CMHELPER_RunCoremark(); 
          /* Calculate time to stop the test */
          calcualte_time_end = CMHELPER_TimerGetCount();                
          secs_ret =((calcualte_time_end-calcualte_time_start) / CMHELPER_TimerGetClockFreq());
      }
}

/*
 * @brief This function will request to user the test legnth time, in seconds from 1 to 9. 
 *
 * @param None
 * @retval Selected time as an ASCII simbol
 */
uint8_t APP_Get_timeout(void)
{
  uint8_t timeout = '3';
  
        PRINTF("\r\n\r\nSelect the wake up timeout in seconds.\r\n");
        PRINTF("The allowed range is 1s ~ 9s.\r\n");
        PRINTF("Eg. enter 5 to wake up in 5 seconds.\r\n");
        PRINTF("\r\nWaiting for input timeout value...\r\n");

        timeout = GETCHAR();
        
        if(timeout < '1' || timeout > '9')
        {
          PRINTF("Wrong value selected, retur 3 seconds as default .\r\n");
        }
        else
        {
          PRINTF("Selected time was %c seconds.\r\n", timeout);

        }
        
        return (timeout-'0');
}  

/*
 * @brief This function will request to user the test legnth time, in seconds from 1 to 9. 
 *
 * @param None
 * @retval Selected time as an ASCII simbol
 */
void APP_start_low_power(void)
{
    
    PRINTF("\r\n\r\n     Write any key to enter low power.\r\n");
    PRINTF("NOTE: In this test case the only return option is a Power down cycle\r\n");

    GETCHAR();              
}   

/*
 * @brief General peripheral configuration to set up test cases 
 *
 * @param SPC configuration as spc_active_mode_regulators_config_t variable type
 * @retval None
 */
void APP_operation_mode_general_config(spc_active_mode_regulators_config_t activeModeRegulatorOption)
{

    spc_lowpower_mode_regulators_config_t lowPowerRegulatorOption;


    /* CMC0_PMPROT  Allow PM control to be configure as Sleep, Deep Sleep, Power Down, Deep Power Down*/
    CMC_SetPowerModeProtection(CMC0, CMC0_PMPROT_ALL_LP_MODES_ALLOWED);
    /* CMC0_CKCTRL Core, platform, and peripheral clocks are off, and core enters Low-Power mode */
    CMC_SetClockMode(CMC0, CMC0_CKCTRL_CLOCKS_OFF_CORE_IN_LP_MODE);
    /* CMC0_FLASHCR = Flash wake = False, Flash doze = True, Flash Dis = False */
    CMC_ConfigFlashMode(CMC0, (bool)false, (bool)true, (bool)false);
    /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
    CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);
    /* CMC0_SRAMDIS  Write 1 to SRAMDIS[i] to always power gate system SRAM power partition "i" */
    CMC_PowerOffSRAMAllMode(CMC0, CMC0_SRAMDIS_ALL_RAM_ENABLED);
    /* CMC0_DBGCTL  false = Debug is disable when code is sleep */
    CMC_EnableDebugOperation(CMC0, (bool)false);

    /* SGC0 SIRCCSR Disable SCG slow IRC */
    CLOCK_DeinitSirc();
    /* System OSC is enabled in SLEEP mode */
    CLOCK_REG(&SCG0->SOSCCSR) = ((SCG0->SOSCCSR & ~(SCG_SOSCCSR_SOSCSTEN_MASK | SCG_SOSCCSR_SOSCEN_MASK)) | 
            ((SCG0_SOSCCSR_SOSCEN_DISABLED << SCG_SOSCCSR_SOSCEN_SHIFT)|(SCG0_SOSCCSR_SOSCSTEN_DISABLED << SCG_SOSCCSR_SOSCSTEN_SHIFT)));

    /* CCM32K_CGC32K all gates enabled */        
    CCM32K_EnableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_ALL_GATES_MASK);


    /* Configure Flash access wait states */
    FMU0->FCTRL = (FMU0->FCTRL & ~((uint32_t)FMU_FCTRL_RWSC_MASK)) | (FMU_FCTRL_RWSC(FMU_FCTRL_RWSC_WAIT_STATE_1));

    /* SRAM operation voltage 1.0V */
    SPC_SetSRAMOperateVoltage(SPC0, kSPC_SRAM_OperatVoltage1P0V);

    /* Disable LVDs and HVDs in Active mode. */
    SPC_EnableActiveModeCoreHighVoltageDetect(SPC0, false);
    SPC_EnableActiveModeCoreLowVoltageDetect(SPC0, false);
    SPC_EnableActiveModeSystemHighVoltageDetect(SPC0, false);
    SPC_EnableActiveModeSystemLowVoltageDetect(SPC0, false);
    SPC_EnableActiveModeIOHighVoltageDetect(SPC0, false);
    SPC_EnableActiveModeIOLowVoltageDetect(SPC0, false);

    while (SPC_GetBusyStatusFlag(SPC0))
    {
    }


    if (SPC_SetActiveModeDCDCRegulatorConfig(SPC0, &activeModeRegulatorOption.DCDCOption) != kStatus_Success)
    {
        PRINTF("Fail to set DCDC in Active Mode!\r\n");
    }
    while (SPC_GetBusyStatusFlag(SPC0))
    {
    }
    if (SPC_SetActiveModeSystemLDORegulatorConfig(SPC0, &activeModeRegulatorOption.SysLDOOption) != kStatus_Success)
    {
        PRINTF("Fail to set System LDO in Active Mode!\r\n ");
    }
    if (SPC_SetActiveModeBandgapModeConfig(SPC0, activeModeRegulatorOption.bandgapMode) != kStatus_Success)
    {
        PRINTF("Fail to set bandgap mode in Active Mode!\r\n");
    }

    if (SPC_SetActiveModeCoreLDORegulatorConfig(SPC0, &activeModeRegulatorOption.CoreLDOOption) != kStatus_Success)
    {
        PRINTF("Fail to set Core LDO in Active mode!\r\n");
    }

    SPC_EnableActiveModeCMPBandgapBuffer(SPC0, activeModeRegulatorOption.lpBuff);

    while (SPC_GetBusyStatusFlag(SPC0))
    {
    }

    lowPowerRegulatorOption.lpIREF                             = false;
    lowPowerRegulatorOption.bandgapMode                        = kSPC_BandgapDisabled;
    lowPowerRegulatorOption.lpBuff                             = false;
    lowPowerRegulatorOption.CoreIVS                            = false;
    lowPowerRegulatorOption.DCDCOption.DCDCVoltage             = kSPC_DCDC_LowUnderVoltage;       /* DCDC regulate to 1.25V. */
    lowPowerRegulatorOption.DCDCOption.DCDCDriveStrength       = kSPC_DCDC_LowDriveStrength;      /* Drive Strength Low */ 
    lowPowerRegulatorOption.SysLDOOption.SysLDODriveStrength   = kSPC_SysLDO_LowDriveStrength;    /* Sys LDO Low drive strength */
    lowPowerRegulatorOption.CoreLDOOption.CoreLDOVoltage       = kSPC_CoreLDO_MidDriveVoltage;    /* Core LDO regulate to 1.05V. */ 
    lowPowerRegulatorOption.CoreLDOOption.CoreLDODriveStrength = kSPC_CoreLDO_LowDriveStrength;   /* Core LDO Drive Strength Low */ 

    if (SPC_SetLowPowerModeRegulatorsConfig(SPC0, &lowPowerRegulatorOption) != kStatus_Success)
    {
        PRINTF("Fail to set regulators in Low Power Mode.");
        return;
    }

    SPC_SetLowPowerWakeUpDelay(SPC0, 0xFFFFU);

    /* Isolate some external power domain to save power. */
    SPC_SetExternalVoltageDomainsConfig(SPC0, 0x5U, 0x0U);

    /* Enable CORE VDD Voltage scaling. */
    SPC_EnableLowPowerModeCoreVDDInternalVoltageScaling(SPC0, true);

}

/*
 * @brief This function set the configured power mode constrains 
 *
 * @param Power mode to be configured 
 * @retval None
 */
void APP_SetConstraints(uint8_t powerMode)
{
    switch (powerMode)
    {
        case TEST_PM_LP_STATE_SLEEP:
        {
            PM_SetConstraints(PM_LP_STATE_SLEEP, APP_SLEEP_CONSTRAINTS);
            break;
        }

        case TEST_PM_LP_STATE_DEEP_SLEEP:
        {
            PM_SetConstraints(PM_LP_STATE_DEEP_SLEEP, APP_DEEP_SLEEP_CONSTRAINTS);
            break;
        }
        
        case TEST_PM_LP_STATE_DEEP_SLEEP_2:
        {
            PM_SetConstraints(PM_LP_STATE_DEEP_SLEEP, APP_DEEP_SLEEP_CONSTRAINTS_2);
            break;
        }

        case TEST_PM_LP_STATE_POWER_DOWN:
        {
            PM_SetConstraints(PM_LP_STATE_POWER_DOWN, APP_POWER_DOWN_CONSTRAINTS);
            break;
        }
        
        case TEST_PM_LP_STATE_POWER_DOWN_2:
        {
            PM_SetConstraints(PM_LP_STATE_POWER_DOWN, APP_POWER_DOWN_CONSTRAINTS_2);
            break;
        }

        case TEST_PM_LP_STATE_DEEP_POWER_DOWN:
        {
            PM_SetConstraints(PM_LP_STATE_DEEP_POWER_DOWN, APP_DEEP_POWER_DOWN_CONSTRAINTS);
            break;
        }

        default:
        {
            /* This branch will never be hit. */
            break;
        }
    }
}

/*
 * @brief This function release power mode constrains 
 *
 * @param Power mode to be released 
 * @retval None
 */
void APP_ReleaseConstraints(uint8_t powerMode)
{
    switch (powerMode)
    {
        case TEST_PM_LP_STATE_SLEEP:
        {
            PM_ReleaseConstraints(PM_LP_STATE_SLEEP, APP_SLEEP_CONSTRAINTS);
            break;
        }
        case TEST_PM_LP_STATE_DEEP_SLEEP:
        {
            PM_ReleaseConstraints(PM_LP_STATE_DEEP_SLEEP, APP_DEEP_SLEEP_CONSTRAINTS);
            break;
        }
        case TEST_PM_LP_STATE_POWER_DOWN:
        {
            PM_ReleaseConstraints(PM_LP_STATE_POWER_DOWN, APP_POWER_DOWN_CONSTRAINTS);
            break;
        }
        case TEST_PM_LP_STATE_DEEP_POWER_DOWN:
        {
            PM_ReleaseConstraints(PM_LP_STATE_DEEP_POWER_DOWN, APP_DEEP_POWER_DOWN_CONSTRAINTS);
            break;
        }
        default:
        {
            /* This branch should never be hit. */
            break;
        }
    }
}

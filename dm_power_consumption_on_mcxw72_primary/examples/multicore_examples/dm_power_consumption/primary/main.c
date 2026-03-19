/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_common.h"
#include "fsl_pm_core.h"
#include "fsl_pm_device.h"

#include "fsl_debug_console.h"
#include "app.h"
#include "board.h"
#include "nbu_power_manager.h"

#include "coremark_helper.h"
#include "fsl_ce.h"
#include "fsl_ce_if.h"
#include "fsl_ce_cmd.h"
#include "fsl_mu.h"
#include "fsl_spc.h"
#include "ce_support.h"

#include "idd_dcdc_test_cases.h"
#include "idd_ldo_test_cases.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/


/******************* Precompilation Test Conditions ***************************/

/* MCU POWER SUPPLY SELECTION
 *
 * NOTE: Make sure to also modify the hardware to obtain correct power configuration.
 */
#define IDD_TEST_DCDC_POWER_SUPPLY    (0U)
#define IDD_TEST_LDO_POWER_SUPPLY     (1U)

#define IDD_TEST_POWER_SELECTION      IDD_TEST_DCDC_POWER_SUPPLY

/* MCU CLOCK FREQUENCY  SELECTION
 *
 * Selec the MCU Clock frequency. The available test cases are different accordingly 
 * with the frequency selection. 
 *
 * CORE_96MHZ_BUS_96MHZ_SLOW_24MHZ   (0U)
 * CORE_48MHZ_BUS_48MHZ_SLOW_16MHZ   (1U)
 */
#define CORE_CLOCK_CONFIG            CORE_96MHZ_BUS_96MHZ_SLOW_24MHZ  

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/**
 * Function use to display and select the available use cases accondigly with the
 * selected precompilation options
 *
 **/   
static uint8_t APP_GetTestCase(void);

/*******************************************************************************
 * Variables
 ******************************************************************************/
AT_ALWAYS_ON_DATA(pm_handle_t g_pmHandle);
AT_ALWAYS_ON_DATA(uint8_t g_targetPowerMode);

#if(IDD_TEST_POWER_SELECTION == IDD_TEST_DCDC_POWER_SUPPLY)
  #if(CORE_CLOCK_CONFIG == CORE_96MHZ_BUS_96MHZ_SLOW_24MHZ)
static const char *const g_targetTestCasesArray[] = DCDC_96MHZ_TEST_CASES_NAME;
static const uint8_t gtargetTestCasesNum = DCDC_96MHZ_TEST_CASE_NUM;
  #else /*(CORE_CLOCK_CONFIG == CORE_48MHZ_BUS_48MHZ_SLOW_16MHZ)*/
static const char *const g_targetTestCasesArray[] = DCDC_48MHZ_TEST_CASES_NAME;
static const uint8_t gtargetTestCasesNum = DCDC_48MHZ_TEST_CASE_NUM;
  #endif
#else /*(IDD_TEST_POWER_SELECTION == IDD_TEST_LDO_POWER_SUPPLY) */
  #if(CORE_CLOCK_CONFIG == CORE_96MHZ_BUS_96MHZ_SLOW_24MHZ)
static const char *const g_targetTestCasesArray[] = LDO_96MHZ_TEST_CASES_NAME;
static const uint8_t gtargetTestCasesNum = LDO_96MHZ_TEST_CASES_NUM;
  #else  /*(CORE_CLOCK_CONFIG == CORE_48MHZ_BUS_48MHZ_SLOW_16MHZ)*/
static const char *const g_targetTestCasesArray[] = LDO_48MHZ_TEST_CASES_NAME;
static const uint8_t gtargetTestCasesNum = LDO_48MHZ_TEST_CASES_NUM;
  #endif
#endif

/*******************************************************************************
 * Code
 ******************************************************************************/
int main(void)
{

#if(IDD_TEST_POWER_SELECTION == IDD_TEST_DCDC_POWER_SUPPLY) 
    SPC_EnableCoreLDORegulator(SPC0, true);
    SPC_EnableSystemLDORegulator(SPC0, true);
    SPC_EnableDCDCRegulator(SPC0, true);
#else
    SPC_EnableCoreLDORegulator(SPC0, true);
    SPC_EnableSystemLDORegulator(SPC0, true);
    SPC_EnableDCDCRegulator(SPC0, false);    
#endif
    BOARD_GetClock_Config(CORE_CLOCK_CONFIG);
    BOARD_InitHardware();
    PRINTF("\r\nPower Manager Test.\r\n");
    PM_CreateHandle(&g_pmHandle);

    APP_RegisterNotify();
    APP_InitWakeupSource();

    /* Relese NBU from Reset */
    /*NOTE: if this function is not called Core1 could not be debug or Flash with IAR */
    nbu_release_from_reset();


    while (1)
    {

        g_targetPowerMode = APP_GetTestCase();
        PRINTF(" Test case %d  selected.\r\n", g_targetPowerMode);
    
        /* Run the selected test case */  
#if(IDD_TEST_POWER_SELECTION == IDD_TEST_DCDC_POWER_SUPPLY)
  #if(CORE_CLOCK_CONFIG == CORE_96MHZ_BUS_96MHZ_SLOW_24MHZ)
        idd_dcdc_96mhz_test_cases(g_targetPowerMode);
        
  #else /*(CORE_CLOCK_CONFIG == CORE_48MHZ_BUS_48MHZ_SLOW_16MHZ)*/
        idd_dcdc_48mhz_test_cases(g_targetPowerMode);
        
  #endif
#else /*(IDD_TEST_POWER_SELECTION == IDD_TEST_LDO_POWER_SUPPLY) */
  #if(CORE_CLOCK_CONFIG == CORE_96MHZ_BUS_96MHZ_SLOW_24MHZ)
        idd_ldo_96mhz_test_cases(g_targetPowerMode);
        
  #else  /*(CORE_CLOCK_CONFIG == CORE_48MHZ_BUS_48MHZ_SLOW_16MHZ)*/
        idd_ldo_48mhz_test_cases(g_targetPowerMode);
        
  #endif
#endif        

        PRINTF("\r\nNext Loop\r\n");

    }
        
}


/**
 * Function use to display and select the available use cases accondigly with the
 * selected precompilation options
 **/  
static uint8_t APP_GetTestCase(void)
{
    uint32_t i;
    uint8_t ch[2];
    uint8_t g_targetPowerModeIndex;

    PRINTF("\r\nPlease select the desired test case using two digits ID:\r\n");
    for (i = 0UL; i < gtargetTestCasesNum; i++)
    {
        PRINTF("\t %s\r\n", g_targetTestCasesArray[i]);
    }

    PRINTF("\r\nWaiting for test case\r\n");

    /* MAXIMUM ID DIGITS is 2 */
    for(i = 0UL; i < 2; i++)
    {
       ch[i] = GETCHAR();
    }
    /* Convert ASCII number into numerical */
    g_targetPowerModeIndex = ((ch[0] - '0') * 10) + (ch[1] - '0');

    return g_targetPowerModeIndex;
}

/*end*/

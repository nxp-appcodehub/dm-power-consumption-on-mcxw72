/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

 /*******************************************************************************
 * Includes
 ******************************************************************************/
#include "idd_test_helper.h"
#include "idd_dcdc_test_cases.h"
#include "fsl_pm_core.h"
#include "nbu_power_manager.h"
#include "fsl_pm_device.h"
#include "fsl_debug_console.h"
#include "fsl_cmc.h"
#include "fsl_spc.h"
#include "fsl_ccm32k.h"
#include "core_cm33.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Code
 ******************************************************************************/

 /*
 * @brief Fucntion use to select an run the spedified test case at 48MHz
 *
 * @param Selected test case from DCDC_48MHZ_TEST_CASES_NAME options 
 * @retval None
 */
void idd_dcdc_48mhz_test_cases(uint8_t test_case)
{
    nbu_config_type nbu_config;
  
    switch(test_case)
    {
       
      case IDD_ACT_CM2:

        /*************** NBU Configuration ***********************/
            /* Initialize NBU */
            nbu_configuration(NBU_CLK_32MHZ);
        
        /**************** CPU Configuration **********************/            
           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

           /* Specicifc configuration for this test case */
 
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);

                /* CCM32K_CGC32K all gates enabled */        
                CCM32K_EnableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_ALL_GATES_MASK);

                /* System OSC sleep config */
                CLOCK_REG(&SCG0->SOSCCSR) = ((SCG0->SOSCCSR & ~(SCG_SOSCCSR_SOSCSTEN_MASK | SCG_SOSCCSR_SOSCEN_MASK)) | 
                    ((SCG0_SOSCCSR_SOSCEN_ENABLED << SCG_SOSCCSR_SOSCEN_SHIFT)|(SCG0_SOSCCSR_SOSCSTEN_DISABLED << SCG_SOSCCSR_SOSCSTEN_SHIFT)));

            /* Syncronize with NBU */
            nbu_sync_cmd();
            
            /* Start NBU While loop */
            nbu_start_while_cmd();
            
            /* Coramark loop */
            cpu_coremark_loop();
            
            /* Stop NBU While Loop */
            nbu_stop_while_cmd();

            /* Reset */
            __NVIC_SystemReset();
        
        break;
        
      case IDD_ACT_CM_DS2:

        /*************** NBU Configuration ***********************/
            nbu_config.power_mode    = NBU_DEEP_SLEEP_MODE;
        
        /**************** CPU Configuration **********************/            
           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

            /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);

                /* CCM32K_CGC32K all gates enabled */        
                CCM32K_EnableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_ALL_GATES_MASK);

            /* NBU to low power */
            PRINTF("\r\nSend NBU to low power.\r\n");
            nbu_low_power_config(nbu_config);
            
            /* Coramark loop */
            cpu_coremark_loop();
                    
            /* Reset */
            __NVIC_SystemReset();

        break;
      
    }
        
}

/*
 * @brief Fucntion use to select an run the spedified test case at 96MHz
 *
 * @param Selected test case from DCDC_96MHZ_TEST_CASES_NAME options
 * @retval None
 */
void idd_dcdc_96mhz_test_cases(uint8_t test_case)
{
    AT_ALWAYS_ON_DATA(uint8_t cpu_lp_mode);
    nbu_config_type nbu_config; 
  
    switch(test_case)
    {

      case IDD_ACT_DS_CM2:
        
        /*************** NBU Configuration ***********************/
            /* Initialize NBU */
            nbu_configuration(NBU_CLK_32MHZ);
        
        /**************** CPU Configuration **********************/
            
            /* Select low power mode contrains */
            /*  CMC0->PMCTRLMAIN[LPMODE] = 0x3;
             *  CMC0->PMCTRLWAKE[LPMODE] = 0x3;
             */
            cpu_lp_mode = TEST_PM_LP_STATE_DEEP_SLEEP;

           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);

                /* CCM32K_CGC32K all gates enabled */        
                CCM32K_EnableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_ALL_GATES_MASK);

                /* System OSC is enabled in SLEEP mode */
                CLOCK_REG(&SCG0->SOSCCSR) = ((SCG0->SOSCCSR & ~(SCG_SOSCCSR_SOSCSTEN_MASK | SCG_SOSCCSR_SOSCEN_MASK)) | 
                    ((SCG0_SOSCCSR_SOSCEN_ENABLED << SCG_SOSCCSR_SOSCEN_SHIFT)|(SCG0_SOSCCSR_SOSCSTEN_DISABLED << SCG_SOSCCSR_SOSCSTEN_SHIFT)));
                          
        /**************** Test Execution *************************/     
            
            /* Syncronize with NBU */
            nbu_sync_cmd();
            
            /* Start NBU While loop */
            nbu_start_while_cmd();
            
            /* Enter in low power mode */
            cpu_to_lowpower(cpu_lp_mode);
            
            /* Stop NBU While Loop */
            nbu_stop_while_cmd();

            /* Reset */
            __NVIC_SystemReset();
          
        break;
 
      case IDD_ACT_DS_CM1:

        /*************** NBU Configuration ***********************/
            /* Initialize NBU */
            nbu_configuration(NBU_CLK_64MHZ);
        
        /**************** CPU Configuration **********************/            
            
            /* Select low power mode contrains */
            /*  CMC0->PMCTRLMAIN[LPMODE] = 0x3;
             *  CMC0->PMCTRLWAKE[LPMODE] = 0x3;
             */
            cpu_lp_mode = TEST_PM_LP_STATE_DEEP_SLEEP;
 

           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCSafeSYSNormalCoreNormal);
 

           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);

                /* CCM32K_CGC32K all gates enabled */        
                CCM32K_EnableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_ALL_GATES_MASK);

        /**************** Test Execution *************************/ 
           
            /* Syncronize with NBU */
            nbu_sync_cmd();
            
            /* Start NBU coremark */
            nbu_start_coremark_cmd();
            
            /* Enter in low power mode */
            cpu_to_lowpower(cpu_lp_mode);
            
            /* Stop NBU coremark */
            nbu_stop_coremark_cmd();

            /* Reset */
            __NVIC_SystemReset();
                
        break;
        
      case IDD_ACT_CM_DS1:

        /*************** NBU Configuration ***********************/
                    
            nbu_config.power_mode  = NBU_DEEP_SLEEP_MODE_NO_RET;
        
        /**************** CPU Configuration **********************/            
            
            /* Select low power mode contrains */
            /*  cmc0_pmctrlmain_lpmode = 0x3;
             *  cmc0_pmctrlwake_lpmode = 0x3;
             */
            cpu_lp_mode = TEST_PM_LP_STATE_DEEP_SLEEP;
           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCSafeSYSNormalCoreNormal);

           /* Specicifc configuration for this test case */

                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);

                /* CCM32K_CGC32K all gates enabled */        
                CCM32K_EnableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_ALL_GATES_MASK);

                /* Configure Flash access wait states */
                FMU0->FCTRL = (FMU0->FCTRL & ~((uint32_t)FMU_FCTRL_RWSC_MASK)) | (FMU_FCTRL_RWSC(FMU_FCTRL_RWSC_WAIT_STATE_2));

                
            /* NBU to low power */
            PRINTF("\r\nSend NBU to low power.\r\n");
            nbu_low_power_config(nbu_config);
            
            /* Coremark loop */
            cpu_coremark_loop();
            
            /* Reset */
            __NVIC_SystemReset();
        
        break;

      case IDD_ACT_CM1:

        /*************** NBU Configuration ***********************/
            /* Initialize NBU */
            nbu_configuration(NBU_CLK_64MHZ);
        
        /**************** CPU Configuration **********************/           
           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCSafeSYSNormalCoreNormal);
  
           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);
 
                /* CCM32K_CGC32K all gates enabled */        
                CCM32K_EnableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_ALL_GATES_MASK);

                /* Configure Flash access wait states */
                FMU0->FCTRL = (FMU0->FCTRL & ~((uint32_t)FMU_FCTRL_RWSC_MASK)) | (FMU_FCTRL_RWSC(FMU_FCTRL_RWSC_WAIT_STATE_2));

            /* Syncronize with NBU */
            nbu_sync_cmd();
            
            /* Start NBU coremark loop */
            nbu_start_coremark_cmd();
         
            /* Coremark loop plus LCE*/
            cpu_coremark_lce_loop();
            
            /* Stop NBU coremark loop */
            nbu_stop_coremark_cmd();  

            /* Reset */
            __NVIC_SystemReset();
                           
        break;

      case IDD_SLEEP:
     
        /*************** NBU Configuration ***********************/
            nbu_config.power_mode    = NBU_DEEP_SLEEP_MODE;
        
        /**************** CPU Configuration **********************/            
            
            /* Select low power mode contrains */
            /*  cmc0_pmctrlmain_lpmode = 0x1;
             *  cmc0_pmctrlwake_lpmode = 0x1;
             */
            cpu_lp_mode = TEST_PM_LP_STATE_SLEEP;
           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);

                /* CCM32K_CGC32K all gates disabled */        
                CCM32K_DisableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_EABLE_ONLY_WUU);//CCM32K_CGC32K_ALL_GATES_MASK);

            /* NBU to low power */
            PRINTF("\r\nSend NBU to low power.\r\n");
            nbu_low_power_config(nbu_config);
            
            /* Enter in low power mode */
            cpu_to_lowpower(cpu_lp_mode);

            /* Reset */
            __NVIC_SystemReset();
        
        break;

      case IDD_DS2:

        /*************** NBU Configuration ***********************/
            nbu_config.power_mode    = NBU_DEEP_SLEEP_MODE;
        
        /**************** CPU Configuration **********************/            
            
            /* Select low power mode contrains */
            /*  cmc0_pmctrlmain_lpmode = 0x3;
             *  cmc0_pmctrlwake_lpmode = 0x3;
             */
            cpu_lp_mode = TEST_PM_LP_STATE_DEEP_SLEEP_2;
           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);

                /* CCM32K_CGC32K all gates disabled */        
                CCM32K_DisableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_EABLE_ONLY_WUU);

            /* NBU to low power */
            PRINTF("\r\nSend NBU to low power.\r\n");
            nbu_low_power_config(nbu_config);
            
            /* Enter in low power mode */
            cpu_to_lowpower(cpu_lp_mode);        

            /* Reset */
            __NVIC_SystemReset();
        
        break;

      case IDD_DS1:

        /*************** NBU Configuration ***********************/
            nbu_config.power_mode    = NBU_DEEP_SLEEP_MODE;
        
        /**************** CPU Configuration **********************/            
            
            /* Select low power mode contrains */
            /*  cmc0_pmctrlmain_lpmode = 0x3;
             *  cmc0_pmctrlwake_lpmode = 0x1;
             */
            cpu_lp_mode = TEST_PM_LP_STATE_DEEP_SLEEP;
           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_RETAINED);

                /* CCM32K_CGC32K all gates disabled */        
                CCM32K_DisableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_EABLE_ONLY_WUU);

            /* NBU to low power */
            PRINTF("\r\nSend NBU to low power.\r\n");
            nbu_low_power_config(nbu_config);
            
            /* Enter in low power mode */
            cpu_to_lowpower(cpu_lp_mode);   
            
            /* Reset */
            __NVIC_SystemReset();
        
        break;

      case IDD_PD_DS1:

        /*************** NBU Configuration ***********************/
            nbu_config.power_mode    = NBU_DEEP_SLEEP_MODE_NO_RET;
        
        /**************** CPU Configuration **********************/            
            
            /* Select low power mode contrains */
            /*  cmc0_pmctrlmain_lpmode = 0x7;
             *  cmc0_pmctrlwake_lpmode = 0x7;
             */
            cpu_lp_mode = TEST_PM_LP_STATE_POWER_DOWN;

           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_DISABLED);

                /* CCM32K_CGC32K all gates disabled */        
                CCM32K_DisableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_EABLE_ONLY_WUU);

            /* NBU to low power */
            PRINTF("\r\nSend NBU to low power.\r\n");
            nbu_low_power_config(nbu_config);
            
            /* Enter in low power mode */
            cpu_to_lowpower(cpu_lp_mode); 
            
            /* Reset */
            __NVIC_SystemReset();
        
        break;

      case IDD_PD_DS2:

        /*************** NBU Configuration ***********************/
            nbu_config.power_mode    = NBU_DEEP_SLEEP_MODE;
        
        /**************** CPU Configuration **********************/            
            
            /* Select low power mode contrains */
            /*  cmc0_pmctrlmain_lpmode = 0x7;
             *  cmc0_pmctrlwake_lpmode = 0x1;
             */
            cpu_lp_mode = TEST_PM_LP_STATE_POWER_DOWN_2;

           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_48K_RETAINED);

                /* CCM32K_CGC32K all gates disabled */        
                CCM32K_DisableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_EABLE_ONLY_WUU);

            /* NBU to low power */
            PRINTF("\r\nSend NBU to low power.\r\n");
            nbu_low_power_config(nbu_config);
            
            /* Enter in low power mode */
            cpu_to_lowpower(cpu_lp_mode); 

            /* Reset */
            __NVIC_SystemReset();
        
        break;  

      case IDD_DPD1:

        /*************** NBU Configuration ***********************/
            nbu_config.power_mode    = NBU_DEEP_POWER_DOWN_MODE;
        
        /**************** CPU Configuration **********************/            
            
            /* Select low power mode contrains */
            /*  cmc0_pmctrlmain_lpmode = 0xF;
             *  cmc0_pmctrlwake_lpmode = 0xF;
             */
            cpu_lp_mode = PM_LP_STATE_DEEP_POWER_DOWN;
           /* Baseline configuration for all test cases */
           APP_operation_mode_general_config(kDCDCLowSYSNormalCoreMid); 

           /* Specicifc configuration for this test case */
                /* CMCO_SRAMRET Write 1 to SRAMRET[i] to power gate system SRAM power partition "i" during a low-power mode only */
                CMC_PowerOffSRAMLowPowerOnly(CMC0, CMC0_SRAMRET_ALL_RAM_DISABLED);

                /* CCM32K_CGC32K all gates disabled */        
                CCM32K_DisableCLKOutToPeripherals(CCM32K, CCM32K_CGC32K_EABLE_ONLY_WUU);
           
            /* NBU to low power */
            PRINTF("\r\nSend NBU to low power.\r\n");
            nbu_low_power_config(nbu_config);
            
            /* Enter in low power mode */
            cpu_to_lowpower(cpu_lp_mode);  
            
            /* Reset */
            __NVIC_SystemReset();
        
        break;  
    }
                
}
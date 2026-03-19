/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef IDD_TEST_HELPER_H_
#define IDD_TEST_HELPER_H_

#include <stdint.h>
#include "fsl_pm_device.h"
#include "fsl_spc.h"

/*******************************************************************************
 * DEFINITION
 ******************************************************************************/

/* Test cases ID number */
#define  IDD_ACT_DS_CM2    (1U)
#define  IDD_ACT_CM2       (2U)
#define  IDD_ACT_DS_CM1    (3U)
#define  IDD_ACT_CM_DS1    (4U)
#define  IDD_ACT_CM1       (5U)
#define  IDD_ACT_CM_DS2    (6U)
#define  IDD_SLEEP         (7U)
#define  IDD_DS2           (8U)
#define  IDD_DS1           (9U)
#define  IDD_PD_DS1        (10U)
#define  IDD_PD_DS2        (11U)
#define  IDD_DPD1          (12U)

/* Test cases Active or Low power mode */
#define ACTIVE_MODE        (0U)
#define LOW_POWER_MODE     (1U)
    
/* Power Mode Index */
#define TEST_PM_LP_STATE_SLEEP           (0U)
#define TEST_PM_LP_STATE_DEEP_SLEEP      (1U)
#define TEST_PM_LP_STATE_POWER_DOWN      (2U)
#define TEST_PM_LP_STATE_DEEP_POWER_DOWN (3U)
#define TEST_PM_LP_STATE_DEEP_SLEEP_2    (4U) 
#define TEST_PM_LP_STATE_POWER_DOWN_2    (5U)
#define TEST_PM_LP_STATE_NO_CONSTRAINT   (0xFFU)

/* Low power modes constrains */
#define APP_SLEEP_CONSTRAINTS          \
    2U, PM_RESC_MAIN_PD_PERI_OPERATIONAL, PM_RESC_WAKE_PD_PERI_OPERATIONAL

#define APP_DEEP_SLEEP_CONSTRAINTS     \
    2U, PM_RESC_MAIN_PD_PERI_STATE_RETENTION, PM_RESC_WAKE_PD_PERI_OPERATIONAL
      
#define APP_DEEP_SLEEP_CONSTRAINTS_2     \
    2U, PM_RESC_MAIN_PD_PERI_STATE_RETENTION, PM_RESC_WAKE_PD_PERI_STATE_RETENTION      

#define APP_POWER_DOWN_CONSTRAINTS     \
    1U, PM_RESC_WAKE_PD_PERI_STATE_RETENTION
      
#define APP_POWER_DOWN_CONSTRAINTS_2     \
    2U, PM_RESC_WAKE_PD_PERI_STATE_RETENTION, PM_RESC_WAKE_PD_PERI_OPERATIONAL

#define APP_DEEP_POWER_DOWN_CONSTRAINTS 0U

/* MCU peripheral configuration defines options for test cases */
#define CMC0_PMPROT_ALL_LP_MODES_ALLOWED        (0xFU)
#define CMC0_CKCTRL_CLOCKS_OFF_CORE_IN_LP_MODE  (0xFU) 
#define CMC0_SRAMRET_ALL_RAM_RETAINED           (0x000U)
#define CMC0_SRAMRET_ALL_RAM_DISABLED           (0x7FFU)
#define CMC0_SRAMRET_48K_RETAINED               (0x7E7)
#define CMC0_SRAMDIS_ALL_RAM_ENABLED            (0x000U)

#define SCG0_SOSCCSR_SOSCEN_ENABLED             (0x1U)
#define SCG0_SOSCCSR_SOSCSTEN_ENABLED           (0x1U)
#define SCG0_SOSCCSR_SOSCEN_DISABLED            (0x0U)
#define SCG0_SOSCCSR_SOSCSTEN_DISABLED          (0x0U)

#define CCM32K_CGC32K_ALL_GATES_MASK            (0x1FU)
#define CCM32K_CGC32K_EABLE_ONLY_WUU            (0x08U)

#define FMU_FCTRL_RWSC_WAIT_STATE_1             (0x1U)
#define FMU_FCTRL_RWSC_WAIT_STATE_2             (0x2U)

/* share the configuration to DCDC and LDO files */
extern const spc_active_mode_regulators_config_t kDCDCLowSYSNormalCoreMid;
extern const spc_active_mode_regulators_config_t kDCDCLowDSLowSYSNormalCoreMid;
extern const spc_active_mode_regulators_config_t kDCDCSafeSYSNormalCoreNormal;

/*******************************************************************************
 * API
 ******************************************************************************/
/*
 * @brief Preapare and send MCU to Low Power
 *
 * @param selected low power mode
 * @retval None
 */
void cpu_to_lowpower(uint8_t lowpower_mode);

/*
 * @brief Start running coremank in a loop for the selected time in the terminal
 *
 * @param None
 * @retval None
 */
void cpu_coremark_loop(void);

/*
 * @brief Start running coremank and LCE Matrix multiplication in a loop for 
 *         the selected time in the terminal
 *
 * @param None
 * @retval None
 */
void cpu_coremark_lce_loop(void);

/*
 * @brief This function will request to user the test legnth time, in seconds from 1 to 9. 
 *
 * @param None
 * @retval Selected time as an ASCII simbol
 */
uint8_t APP_Get_timeout(void);

/*
 * @brief This function will request to user the test legnth time, in seconds from 1 to 9. 
 *
 * @param None
 * @retval Selected time as an ASCII simbol
 */
void APP_start_low_power(void);

/*
 * @brief This function release power mode constrains 
 *
 * @param Power mode to be released 
 * @retval None
 */
void APP_ReleaseConstraints(uint8_t powerMode);

/*
 * @brief This function set the configured power mode constrains 
 *
 * @param Power mode to be configured 
 * @retval None
 */
void APP_SetConstraints(uint8_t powerMode);

/*
 * @brief General peripheral configuration to set up test cases 
 *
 * @param SPC configuration as spc_active_mode_regulators_config_t variable type
 * @retval None
 */
void APP_operation_mode_general_config(spc_active_mode_regulators_config_t activeModeRegulatorOption);


#endif /* IDD_TEST_HELPER_H_ */

/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef IDD_DCDC_TEST_CASES_H_
#define IDD_DCDC_TEST_CASES_H_

#include <stdint.h>

/*******************************************************************************
 * DEFINITION
 ******************************************************************************/

/* Define use to show 96MHz test cases options in terminal */
#define DCDC_96MHZ_TEST_CASES_NAME   \
    {                                \
         "01 -> IDD_ACT_DS_CM2",     \
         "03 -> IDD_ACT_DS_CM1",     \
         "04 -> IDD_ACT_CM_DS1",     \
         "05 -> IDD_ACT_CM1",        \
         "07 -> IDD_SLEEP",          \
         "08 -> IDD_DS2",            \
         "09 -> IDD_DS1",            \
         "10 -> IDD_PD_DS1",         \
         "11 -> IDD_PD_DS2",         \
         "12 -> IDD_DPD1",           \
    }

/* Number of 96MHz test cases */    
#define DCDC_96MHZ_TEST_CASE_NUM (10U)   

/* Define use to show 48MHz test cases options in terminal */
#define DCDC_48MHZ_TEST_CASES_NAME   \
    {                                \
         "02 -> IDD_ACT_CM2",        \
         "06 -> IDD_ACT_CM_DS2",     \
    }

/* Number of 48MHz test cases */       
#define DCDC_48MHZ_TEST_CASE_NUM (2U)  
   
/*******************************************************************************
 * API
 ******************************************************************************/

/*
 * @brief Fucntion use to select an run the spedified test case at 48MHz
 *
 * @param Selected test case from DCDC_48MHZ_TEST_CASES_NAME options 
 * @retval None
 */
void idd_dcdc_48mhz_test_cases(uint8_t test_case);

/*
 * @brief Fucntion use to select an run the spedified test case at 96MHz
 *
 * @param Selected test case from DCDC_96MHZ_TEST_CASES_NAME options
 * @retval None
 */
void idd_dcdc_96mhz_test_cases(uint8_t test_case);

#endif /* IDD_TEST_CASES_H_ */

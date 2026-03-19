/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __COREMARK_HELPER__
#define __COREMARK_HELPER__

#include <stddef.h>
#include "fsl_debug_console.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/     
#define DEVICE_TESTED     "KW47B42ZB7" 

#define RAM_MEMORY  "RAM"   
#define FLASH_MEMORY  "FLASH" 
   
#define RAM_START_ADDRESS (0x04000000)


#define POWER_MEASURE_EN      0
#define ITERATIONS            3 

#define ACTIVE_PRINT          0   

#if(ACTIVE_PRINT==1)
    #if (defined(POWER_MEASURE_EN) && (POWER_MEASURE_EN==1))
        #define HAS_PRINTF        0
    #else
        #define HAS_PRINTF        1
    #endif

    #if HAS_PRINTF
    #define ee_printf PRINTF
    #endif
#else
    #define HAS_PRINTF        0  
    #define ee_printf(...)    /*(__VA_ARGS__)*/     
#endif
   
/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*
 * @brief Gets raw timer count (number of ticks) 
 *
 * @param None
 * @retval Timer counts
 */
uint32_t CMHELPER_TimerGetCount(void);

/*
 * @brief Get the frequency of the Timer clock
 *
 * @param None
 * @retval Timer clock frequency
 */
uint32_t CMHELPER_TimerGetClockFreq(void);

/*
 * @brief Run coremark operations
 *
 * @param None
 * @retval None
 */
void CMHELPER_RunCoremark(void); 

#endif // __COREMARK_HELPER__
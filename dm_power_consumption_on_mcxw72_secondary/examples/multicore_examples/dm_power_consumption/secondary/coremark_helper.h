/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef __COREMARK_HELPER__
#define __COREMARK_HELPER__

#include <stddef.h>
#include <stdint.h>

/*******************************************************************************
 * Definitions
 ******************************************************************************/     
#define DEVICE_TESTED     "KW47B42ZB7" 

#define RAM_MEMORY  "RAM"   
#define FLASH_MEMORY  "FLASH" 
   
#define RAM_START_ADDRESS (0x04000000)

#define POWER_MEASURE_EN      1
#define ITERATIONS            100 

     
#if (defined(POWER_MEASURE_EN) && (POWER_MEASURE_EN==1))
    #define HAS_PRINTF        0
#else
    #define HAS_PRINTF        1
#endif
/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/* Gets raw timer count (number of ticks) */
uint32_t CMHELPER_TimerGetCount(void);

/* Get the frequency of the Timer clock*/
uint32_t CMHELPER_TimerGetClockFreq(void);

/* Function to avoid compile problems when printf is disabled */
int ee_printf(const char *fmt, ...);

/* Run coremark*/
void CMHELPER_RunCoremark(void); 

#endif // __COREMARK_HELPER__
/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

 /*******************************************************************************
* Includes
*******************************************************************************/
#include "coremark_helper.h"
#include "fsl_device_registers.h"
#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_tstmr.h"

/*******************************************************************************
* Definitions
*******************************************************************************/
/* The timer used for coremark */
#define CMHELPER_TIMER_BASE            TSTMR0
#define CMHELPER_TIMER_NUM             0

/* The UART used for debug console */
#define CMHELPER_DEBUG_UART_TYPE       kSerialPort_Uart
#define CMHELPER_DEBUG_UART_INSTANCE   0U
#define CMHELPER_DEBUG_UART_CLK_FREQ   CLOCK_GetFlexcommClkFreq(CMHELPER_DEBUG_UART_INSTANCE)
#define CMHELPER_DEBUG_UART_CLK_ATTACH kFRO48M_to_FLEXCOMM0
#define CMHELPER_DEBUG_UART_BAUDRATE   115200

/*******************************************************************************
* Local Prototypes
*******************************************************************************/
extern void coremark_main(void);

#if (defined(POWER_MEASURE_EN) && (POWER_MEASURE_EN==0))
static void CMHELPER_TimerInit(void);
static void CMHELPER_PrintDebugInfo(void);
#endif  // (POWER_MEASURE_EN==0)

/*******************************************************************************
* Variables
*******************************************************************************/

char device_string[] = DEVICE_TESTED;
char flash_memory[] = FLASH_MEMORY;
char ram_memory[] = RAM_MEMORY;
uint32_t sys_freq = 0;

/*******************************************************************************
* Code
*******************************************************************************/

/*
 * @brief Run coremark operations
 *
 * @param None
 * @retval None
 */
void CMHELPER_RunCoremark(void) {    

      /* Core Mark Info */
      CMHELPER_PrintDebugInfo();
  
#if (defined(POWER_MEASURE_EN) && (POWER_MEASURE_EN==0))
        /* Start timer for coremark */
        CMHELPER_TimerInit();
#endif  // (POWER_MEASURE_EN==0)
        coremark_main();    

}


#if (defined(POWER_MEASURE_EN) && (POWER_MEASURE_EN==0))

/*
 * @brief Configures the timer for coremark.
 *
 * @param None
 * @retval None
 */
static void CMHELPER_TimerInit(void) {

      /* Board pin, clock, debug console init */
     CLOCK_EnableClock(kCLOCK_Tstmr0);
  
}

/*
 * @brief Print debug information regarding MCU settings.
 *
 * @param None
 * @retval None
 */
static void CMHELPER_PrintDebugInfo(void) {

    volatile uint32_t func_address = (uint32_t)&CMHELPER_PrintDebugInfo;
    
    ee_printf("\r\n\n%s CoreMark Test Program Start.\r\n", device_string);

    sys_freq = CLOCK_GetSysClkFreq(kSCG_SysClkCore);
    ee_printf("System core clock: %d\r\n", sys_freq);
   
    if(func_address < RAM_START_ADDRESS)
    {
        ee_printf("System running on: %s\r\n", flash_memory); 
    }
    else
    {
        ee_printf("System running on: %s\r\n", ram_memory); 
    }
    
}
#endif // (POWER_MEASURE_EN==0)

/*
 * @brief Gets raw timer count (number of ticks) 
 *
 * @param None
 * @retval Timer counts
 */
uint32_t CMHELPER_TimerGetCount(void) {
#if (defined(POWER_MEASURE_EN) && (POWER_MEASURE_EN==0))
    return (uint32_t)(TSTMR_ReadTimeStamp(CMHELPER_TIMER_BASE));
#else
    return 0;
#endif  // (POWER_MEASURE_EN==0)
}

/*
 * @brief Get the frequency of the Timer clock
 *
 * @param None
 * @retval Timer clock frequency
 */
uint32_t CMHELPER_TimerGetClockFreq(void) {
#if (defined(POWER_MEASURE_EN) && (POWER_MEASURE_EN==0))
    return (uint32_t)(TSTMR_CLOCK_FREQUENCY_MHZ*1000000); //Multiply to 1000000 to obtain the frequency in Hz
#else
    return 1;
#endif  // (POWER_MEASURE_EN==0)
}

#if(ACTIVE_PRINT==1)
/*
 * This is here so that code can compile and avoid hard faults
 * when debug console is disabled.
 */
int ee_printf(const char *fmt, ...) {
    return 0;
}
#endif 

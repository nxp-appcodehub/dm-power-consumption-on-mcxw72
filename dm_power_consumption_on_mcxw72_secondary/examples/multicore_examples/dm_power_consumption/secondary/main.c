/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "board.h"
#include "app.h"
#include "mcmgr.h"
#include "coremark_helper.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/***************************** NBU command set ********************************/

#define NBU_WFI_START_CMD                       (0xBB)
#define NBU_WFI_START_ACK                       (0xCC) 
#define NBU_WHILE_LOOP_START_CMD                (0x55)
#define NBU_WHILE_LOOP_START_ACK                (0x66)
#define NBU_WHILE_LOOP_STOP_CMD                 (0x77)
#define NBU_WHILE_LOOP_STOP_ACK                 (0x88)
#define NBU_SYNC_CMD                            (0x99)
#define NBU_SYNC_ACK                            (0xAA)

#define NBU_CMK_START_CMD                       (0x11)
#define NBU_CMK_START_ACK                       (0x22)
#define NBU_CMK_STOP_CMD                        (0x33)
#define NBU_CMK_STOP_ACK                        (0x44)

#define FLUSH                                   (0xFF)
/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/* SMU_Messsage_Buffer_NBU_RX buffer is the data sent from CPU0 to NBU */
uint8_t *SMU2_Message_Buffer_NBU_RX = (uint8_t*)0xB0000000U;
/* SMU_Messsage_Buffer_NBU_TX buffer is the data sent from NBU to CPU0 */
uint8_t *SMU2_Message_Buffer_NBU_TX = (uint8_t*)0xB0000001U;
/*******************************************************************************
 * Code
 ******************************************************************************/
/*!
 * @brief Main function
 */
int main(void)
{

    while(1)
    {
      
      switch(*SMU2_Message_Buffer_NBU_RX)
      {
        /* NBU_SYNC_CMD command received from CPU0 for synchronization */ 
        case NBU_SYNC_CMD:
                /* Send NBU_SYNC_ACK acknowledge to CPU0 */  
                *SMU2_Message_Buffer_NBU_TX = NBU_SYNC_ACK;
                /* Wait for buffer flush from CPU0 */
                while (*SMU2_Message_Buffer_NBU_RX != FLUSH && 
                *SMU2_Message_Buffer_NBU_TX != FLUSH);
          break;
          
        /* NBU_CMK_START_CMD command received from CPU0 */   
        case NBU_CMK_START_CMD:
              /* Send NBU_CMK_START_ACK acknowledge to CPU0 */  
              *SMU2_Message_Buffer_NBU_TX = NBU_CMK_START_ACK;
              /* Wait for buffer flush from CPU0 */
              while (*SMU2_Message_Buffer_NBU_RX != FLUSH && 
                     *SMU2_Message_Buffer_NBU_TX != FLUSH);
         
              while(*SMU2_Message_Buffer_NBU_RX != NBU_CMK_STOP_CMD)
              {
                  /* Execute coremark */
                  CMHELPER_RunCoremark();
              }
              
              /* Send NBU_CMK_STOP_ACK acknowledge to CPU0 */  
              *SMU2_Message_Buffer_NBU_TX = NBU_CMK_STOP_ACK;
              /* Wait for buffer flush from CPU0 */
              while (*SMU2_Message_Buffer_NBU_RX != FLUSH && 
                     *SMU2_Message_Buffer_NBU_TX != FLUSH);          
          break;
       
        /* NBU_WHILE_LOOP_START_CMD command received from CPU0 */  
        case NBU_WHILE_LOOP_START_CMD:
        
              /* Send NBU_CMK_START_ACK acknowledge to CPU0 */  
              *SMU2_Message_Buffer_NBU_TX = NBU_WHILE_LOOP_START_ACK;
              /* Wait for buffer flush from CPU0 */
              while (*SMU2_Message_Buffer_NBU_RX != FLUSH && 
                     *SMU2_Message_Buffer_NBU_TX != FLUSH);          
            
              /* Empty while*/
              while(*SMU2_Message_Buffer_NBU_RX != NBU_WHILE_LOOP_STOP_CMD)
              {
                  /* Do Nothing */
              }
              
              /* Send NBU_WHILE_LOOP_ACK acknowledge to CPU0 */  
              *SMU2_Message_Buffer_NBU_TX = NBU_WHILE_LOOP_STOP_ACK;
              /* Wait for buffer flush from CPU0 */
              while (*SMU2_Message_Buffer_NBU_RX != FLUSH && 
                     *SMU2_Message_Buffer_NBU_TX != FLUSH);         
          break;
        
        /* NBU_WFI_START_CMD command received from CPU0 */   
        case NBU_WFI_START_CMD:
            /* Send NBU_CMK_START_ACK acknowledge to CPU0 */  
            *SMU2_Message_Buffer_NBU_TX = NBU_WFI_START_ACK;
            /* Wait for buffer flush from CPU0 */
            while (*SMU2_Message_Buffer_NBU_RX != FLUSH && 
                   *SMU2_Message_Buffer_NBU_TX != FLUSH);          
          
            /* Eneter to Wait for Interrupt*/
            __DSB();
            __WFI();
            __ISB();        
          break;
          
      default:
          /*Do nothing, Keep waiting*/
        break;
        
      }

    }
}

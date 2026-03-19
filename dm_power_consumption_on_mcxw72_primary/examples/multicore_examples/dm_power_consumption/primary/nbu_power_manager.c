/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_device_registers.h"
#include "board.h"
#include "nbu_power_manager.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*** Sleep mode configuration ***/   
#define SM_RFMC_LP_MODE                       (1U)
#define SM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE    (0U)
#define SM_RF_CMC_BG_TRIM                     (4U)
#define SM_RF_CMC_RAM_PWR_DS_EN_TXRAM         (1U)
#define SM_RF_CMC_RAM_PWR_DS_EN_RXRAM         (1U)
#define SM_RF_CMC_RAM_PWR_DS_EN_IRAM          (1U)
#define SM_RF_CMC_RAM_PWR_DS_EN_DRAM          (1U)
#define SM_RF_CMC_RAM_PWR_DS_EN_SMU2RAM       (1U)
#define SM_RF_CMC_RAM_PWR_DS_EN_EBRAM         (1U)
#define SM_RF_CMC_RAM_PWR_SD_EN_TXRAM         (0U)
#define SM_RF_CMC_RAM_PWR_SD_EN_RXRAM         (0U)
#define SM_RF_CMC_RAM_PWR_SD_EN_IRAM          (0U)
#define SM_RF_CMC_RAM_PWR_SD_EN_DRAM          (0U)
#define SM_RF_CMC_RAM_PWR_SD_EN_SMU2RAM       (0U)
#define SM_RF_CMC_RAM_PWR_SD_EN_EBRAM         (0U)  

/*** Deep Sleep mode configuration ***/  
#define DSM_RFMC_LP_MODE                      (3U)
#define DSM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE   (0U)
#define DSM_RF_CMC_BG_TRIM                    (7U)
#define DSM_RF_CMC_RAM_PWR_DS_EN_TXRAM        (1U)
#define DSM_RF_CMC_RAM_PWR_DS_EN_RXRAM        (1U)
#define DSM_RF_CMC_RAM_PWR_DS_EN_IRAM         (1U)
#define DSM_RF_CMC_RAM_PWR_DS_EN_DRAM         (1U)
#define DSM_RF_CMC_RAM_PWR_DS_EN_SMU2RAM      (1U)
#define DSM_RF_CMC_RAM_PWR_DS_EN_EBRAM        (1U)
#define DSM_RF_CMC_RAM_PWR_SD_EN_TXRAM        (0U)
#define DSM_RF_CMC_RAM_PWR_SD_EN_RXRAM        (0U)
#define DSM_RF_CMC_RAM_PWR_SD_EN_IRAM         (0U)
#define DSM_RF_CMC_RAM_PWR_SD_EN_DRAM         (0U)
#define DSM_RF_CMC_RAM_PWR_SD_EN_SMU2RAM      (0U)
#define DSM_RF_CMC_RAM_PWR_SD_EN_EBRAM        (0U)

/*** Power down mode configuration ***/  
#define PDM_RFMC_LP_MODE                      (7U)
#define PDM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE   (0U)
#define PDM_RF_CMC_BG_TRIM                    (4U)
#define PDM_RF_CMC_RAM_PWR_DS_EN_TXRAM        (0U)
#define PDM_RF_CMC_RAM_PWR_DS_EN_RXRAM        (0U)
#define PDM_RF_CMC_RAM_PWR_DS_EN_IRAM         (0U)
#define PDM_RF_CMC_RAM_PWR_DS_EN_DRAM         (0U)
#define PDM_RF_CMC_RAM_PWR_DS_EN_SMU2RAM      (0U)
#define PDM_RF_CMC_RAM_PWR_DS_EN_EBRAM        (0U)
#define PDM_RF_CMC_RAM_PWR_SD_EN_TXRAM        (1U)
#define PDM_RF_CMC_RAM_PWR_SD_EN_RXRAM        (1U)
#define PDM_RF_CMC_RAM_PWR_SD_EN_IRAM         (1U)
#define PDM_RF_CMC_RAM_PWR_SD_EN_DRAM         (1U)
#define PDM_RF_CMC_RAM_PWR_SD_EN_SMU2RAM      (1U)
#define PDM_RF_CMC_RAM_PWR_SD_EN_EBRAM        (1U)

/*** Deep power down mode configuration ***/  
#define DPDM_RFMC_LP_MODE                     (15U)
#define DPDM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE  (0U)
#define DPDM_RF_CMC_BG_TRIM                   (7U)
#define DPDM_RF_CMC_RAM_PWR_DS_EN_TXRAM       (1U)
#define DPDM_RF_CMC_RAM_PWR_DS_EN_RXRAM       (0U)
#define DPDM_RF_CMC_RAM_PWR_DS_EN_IRAM        (0U)
#define DPDM_RF_CMC_RAM_PWR_DS_EN_DRAM        (0U)
#define DPDM_RF_CMC_RAM_PWR_DS_EN_SMU2RAM     (0U)
#define DPDM_RF_CMC_RAM_PWR_DS_EN_EBRAM       (0U)
#define DPDM_RF_CMC_RAM_PWR_SD_EN_TXRAM       (1U)
#define DPDM_RF_CMC_RAM_PWR_SD_EN_RXRAM       (1U)
#define DPDM_RF_CMC_RAM_PWR_SD_EN_IRAM        (1U)
#define DPDM_RF_CMC_RAM_PWR_SD_EN_DRAM        (1U)
#define DPDM_RF_CMC_RAM_PWR_SD_EN_SMU2RAM     (1U)
#define DPDM_RF_CMC_RAM_PWR_SD_EN_EBRAM       (1U) 
      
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
static void nbu_to_sleep_mode(void);
static void nbu_to_deep_sleep_mode(void);
static void nbu_to_deep_sleep_mode_no_ret(void);
static void nbu_to_power_down_mode(void);
static void nbu_to_deep_power_down_mode(void);

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t RFMC_RF2P4GHZ_CTRL = 0;
uint32_t RF_CMC1_RAM_PWR = 0;
uint32_t RF_CMC1_RADIO_TRIM = 0;

/* CPU messaging buffers */
/* SMU2_Message_Buffer_CPU_TX buffer is the data sent from CPU0 to NBU */
uint8_t *SMU2_Message_Buffer_CPU_TX = (uint8_t*)0x489C0000U;
/* SMU2_Message_Buffer_CPU_RX buffer is the data sent from NBU to CPU0 */
uint8_t *SMU2_Message_Buffer_CPU_RX = (uint8_t*)0x489C0001U;
/*******************************************************************************
 * Code
 ******************************************************************************/

/*
 * @brief configure NBU to enter sleep mode
 *
 * @param None
 * @retval None
 */
static void nbu_to_sleep_mode(void)
{
  uint32_t RAM_PWR_DS_EN = 0;
  uint32_t RAM_PWR_SD_EN = 0;
  
  /* RF2P4GHZ_CTRL Register to defualt state */
  RFMC->RF2P4GHZ_CTRL = RFMC_RF2P4GHZ_CTRL_CPU_RST_MASK | RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK;  
    
  while((RFMC->RF2P4GHZ_STAT & RFMC_RF2P4GHZ_STAT_BLE_STATE_MASK) != RFMC_RF2P4GHZ_STAT_BLE_STATE(0));     

  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE(SM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE);
  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_MODE(SM_RFMC_LP_MODE);

  RAM_PWR_DS_EN =    ((SM_RF_CMC_RAM_PWR_DS_EN_EBRAM << 26) |
                       ((SM_RF_CMC_RAM_PWR_DS_EN_SMU2RAM & 0x7) << 23) |
                           ((SM_RF_CMC_RAM_PWR_DS_EN_DRAM & 0xF) << 19) |
                       (SM_RF_CMC_RAM_PWR_DS_EN_IRAM << 18) |
                         (SM_RF_CMC_RAM_PWR_DS_EN_RXRAM << 17) |
                           (SM_RF_CMC_RAM_PWR_DS_EN_TXRAM << 16)) >> 16;

  RAM_PWR_SD_EN = (SM_RF_CMC_RAM_PWR_SD_EN_EBRAM << 10) |
                       ((SM_RF_CMC_RAM_PWR_SD_EN_SMU2RAM & 0x7) << 7) |
                           ((SM_RF_CMC_RAM_PWR_SD_EN_DRAM & 0xF) << 3) |
                       (SM_RF_CMC_RAM_PWR_SD_EN_IRAM << 2) |
                         (SM_RF_CMC_RAM_PWR_SD_EN_RXRAM << 1) |
                           (SM_RF_CMC_RAM_PWR_SD_EN_TXRAM);

  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_DS_EN_MASK) | RF_CMC1_RAM_PWR_DS_EN(RAM_PWR_DS_EN);
  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_SD_EN_MASK) | RF_CMC1_RAM_PWR_SD_EN(RAM_PWR_SD_EN);
  RF_CMC1->RADIO_TRIM = (RF_CMC1->RADIO_TRIM&~RF_CMC1_RADIO_TRIM_BG_TRIM_MASK) | RF_CMC1_RADIO_TRIM_BG_TRIM(SM_RF_CMC_BG_TRIM);

  RF_CMC1_RAM_PWR =  RF_CMC1->RAM_PWR;//save to globals now bc reg space could be inaccessable when reg_dump is called
  RF_CMC1_RADIO_TRIM = RF_CMC1->RADIO_TRIM;

  RFMC->RF2P4GHZ_CTRL &= ~RFMC_RF2P4GHZ_CTRL_XO_EN_MASK;
  RFMC->RF2P4GHZ_CTRL |= RFMC_RF2P4GHZ_CTRL_LP_ENTER_MASK; //as soon as this executes do not try to access RF_CMC1 domain while debugging or IAR it will crash
  RFMC_RF2P4GHZ_CTRL = RFMC->RF2P4GHZ_CTRL; //save reg in global now bc reg space could be inaccessable when reg_dump is called  
}

/*
 * @brief configure NBU to enter deep sleep mode
 *
 * @param None
 * @retval None
 */
static void nbu_to_deep_sleep_mode(void)
{
  uint32_t RAM_PWR_DS_EN = 0;
  uint32_t RAM_PWR_SD_EN = 0;
  
  /* RF2P4GHZ_CTRL Register to defualt state */
  RFMC->RF2P4GHZ_CTRL = RFMC_RF2P4GHZ_CTRL_CPU_RST_MASK | RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK;   
    
  while((RFMC->RF2P4GHZ_STAT & RFMC_RF2P4GHZ_STAT_BLE_STATE_MASK) != RFMC_RF2P4GHZ_STAT_BLE_STATE(0));  

  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE(DSM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE);
  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_MODE(DSM_RFMC_LP_MODE);

  RAM_PWR_DS_EN = RF_CMC1_RAM_PWR_SD_EN_MASK;

  RAM_PWR_SD_EN = (DSM_RF_CMC_RAM_PWR_SD_EN_EBRAM << 10) |
                       ((DSM_RF_CMC_RAM_PWR_SD_EN_SMU2RAM & 0x7) << 7) |
                           ((DSM_RF_CMC_RAM_PWR_SD_EN_DRAM & 0xF) << 3) |
                       (DSM_RF_CMC_RAM_PWR_SD_EN_IRAM << 2) |
                         (DSM_RF_CMC_RAM_PWR_SD_EN_RXRAM << 1) |
                           (DSM_RF_CMC_RAM_PWR_SD_EN_TXRAM);

  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_DS_EN_MASK) | RF_CMC1_RAM_PWR_DS_EN(RAM_PWR_DS_EN);
  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_SD_EN_MASK) | RF_CMC1_RAM_PWR_SD_EN(RAM_PWR_SD_EN);
  RF_CMC1->RADIO_TRIM = (RF_CMC1->RADIO_TRIM&~RF_CMC1_RADIO_TRIM_BG_TRIM_MASK) | RF_CMC1_RADIO_TRIM_BG_TRIM(DSM_RF_CMC_BG_TRIM);

  RF_CMC1_RAM_PWR =  RF_CMC1->RAM_PWR;//save to globals now bc reg space could be inaccessable when reg_dump is called
  RF_CMC1_RADIO_TRIM = RF_CMC1->RADIO_TRIM;

  RFMC->RF2P4GHZ_CTRL &= ~RFMC_RF2P4GHZ_CTRL_XO_EN_MASK;
  RFMC->RF2P4GHZ_CTRL |= RFMC_RF2P4GHZ_CTRL_LP_ENTER_MASK; //as soon as this executes do not try to access RF_CMC1 domain while debugging or IAR it will crash
  RFMC_RF2P4GHZ_CTRL = RFMC->RF2P4GHZ_CTRL; //save reg in global now bc reg space could be inaccessable when reg_dump is called    
}

/*
 * @brief configure NBU to enter sleep mode with no memory retention 
 *
 * @param None
 * @retval None
 */
static void nbu_to_deep_sleep_mode_no_ret(void)
{
  uint32_t RAM_PWR_DS_EN = 0;
  uint32_t RAM_PWR_SD_EN = 0;

  /* RF2P4GHZ_CTRL Register to defualt state */
  RFMC->RF2P4GHZ_CTRL = RFMC_RF2P4GHZ_CTRL_CPU_RST_MASK | RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK;  
    
  while((RFMC->RF2P4GHZ_STAT & RFMC_RF2P4GHZ_STAT_BLE_STATE_MASK) != RFMC_RF2P4GHZ_STAT_BLE_STATE(0));  
  
  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE(DSM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE);
  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_MODE(DSM_RFMC_LP_MODE);

  RAM_PWR_DS_EN = 0x0;

  RAM_PWR_SD_EN = (DSM_RF_CMC_RAM_PWR_SD_EN_EBRAM << 10) |
                       ((DSM_RF_CMC_RAM_PWR_SD_EN_SMU2RAM & 0x7) << 7) |
                           ((DSM_RF_CMC_RAM_PWR_SD_EN_DRAM & 0xF) << 3) |
                       (DSM_RF_CMC_RAM_PWR_SD_EN_IRAM << 2) |
                         (DSM_RF_CMC_RAM_PWR_SD_EN_RXRAM << 1) |
                           (DSM_RF_CMC_RAM_PWR_SD_EN_TXRAM);

  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_DS_EN_MASK) | RF_CMC1_RAM_PWR_DS_EN(RAM_PWR_DS_EN);
  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_SD_EN_MASK) | RF_CMC1_RAM_PWR_SD_EN(RAM_PWR_SD_EN);
  RF_CMC1->RADIO_TRIM = (RF_CMC1->RADIO_TRIM&~RF_CMC1_RADIO_TRIM_BG_TRIM_MASK) | RF_CMC1_RADIO_TRIM_BG_TRIM(DSM_RF_CMC_BG_TRIM);

  RF_CMC1_RAM_PWR =  RF_CMC1->RAM_PWR;//save to globals now bc reg space could be inaccessable when reg_dump is called
  RF_CMC1_RADIO_TRIM = RF_CMC1->RADIO_TRIM;

  RFMC->RF2P4GHZ_CTRL &= ~RFMC_RF2P4GHZ_CTRL_XO_EN_MASK;
  RFMC->RF2P4GHZ_CTRL |= RFMC_RF2P4GHZ_CTRL_LP_ENTER_MASK; //as soon as this executes do not try to access RF_CMC1 domain while debugging or IAR it will crash
  RFMC_RF2P4GHZ_CTRL = RFMC->RF2P4GHZ_CTRL; //save reg in global now bc reg space could be inaccessable when reg_dump is called    
  
  
  
}

/*
 * @brief configure NBU to enter power down mode
 *
 * @param None
 * @retval None
 */
static void nbu_to_power_down_mode(void)
{
  uint32_t RAM_PWR_DS_EN = 0;
  uint32_t RAM_PWR_SD_EN = 0;

  /* RF2P4GHZ_CTRL Register to defualt state */
  RFMC->RF2P4GHZ_CTRL = RFMC_RF2P4GHZ_CTRL_CPU_RST_MASK | RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK;  
    
  while((RFMC->RF2P4GHZ_STAT & RFMC_RF2P4GHZ_STAT_BLE_STATE_MASK) != RFMC_RF2P4GHZ_STAT_BLE_STATE(0));   
  
  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE(PDM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE);
  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_MODE(PDM_RFMC_LP_MODE);

  RAM_PWR_DS_EN = ((PDM_RF_CMC_RAM_PWR_DS_EN_EBRAM << 26) |
                       ((PDM_RF_CMC_RAM_PWR_DS_EN_SMU2RAM & 0x7) << 23) |
                           ((PDM_RF_CMC_RAM_PWR_DS_EN_DRAM & 0xF) << 19) |
                       (PDM_RF_CMC_RAM_PWR_DS_EN_IRAM << 18) |
                         (PDM_RF_CMC_RAM_PWR_DS_EN_RXRAM << 17) |
                           (PDM_RF_CMC_RAM_PWR_DS_EN_TXRAM << 16)) >> 16;

  RAM_PWR_SD_EN = (PDM_RF_CMC_RAM_PWR_SD_EN_EBRAM << 10) |
                       ((PDM_RF_CMC_RAM_PWR_SD_EN_SMU2RAM & 0x7) << 7) |
                           ((PDM_RF_CMC_RAM_PWR_SD_EN_DRAM & 0xF) << 3) |
                       (PDM_RF_CMC_RAM_PWR_SD_EN_IRAM << 2) |
                         (PDM_RF_CMC_RAM_PWR_SD_EN_RXRAM << 1) |
                           (PDM_RF_CMC_RAM_PWR_SD_EN_TXRAM);

  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_DS_EN_MASK) | RF_CMC1_RAM_PWR_DS_EN(RAM_PWR_DS_EN);
  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_SD_EN_MASK) | RF_CMC1_RAM_PWR_SD_EN(RAM_PWR_SD_EN);
  RF_CMC1->RADIO_TRIM = (RF_CMC1->RADIO_TRIM&~RF_CMC1_RADIO_TRIM_BG_TRIM_MASK) | RF_CMC1_RADIO_TRIM_BG_TRIM(PDM_RF_CMC_BG_TRIM);

  RF_CMC1_RAM_PWR =  RF_CMC1->RAM_PWR;//save to globals now bc reg space could be inaccessable when reg_dump is called
  RF_CMC1_RADIO_TRIM = RF_CMC1->RADIO_TRIM;

  RFMC->RF2P4GHZ_CTRL &= ~RFMC_RF2P4GHZ_CTRL_XO_EN_MASK;
  RFMC->RF2P4GHZ_CTRL |= RFMC_RF2P4GHZ_CTRL_LP_ENTER_MASK; //as soon as this executes do not try to access RF_CMC1 domain while debugging or IAR it will crash
  RFMC_RF2P4GHZ_CTRL = RFMC->RF2P4GHZ_CTRL; //save reg in global now bc reg space could be inaccessable when reg_dump is called  
}

/*
 * @brief configure NBU to enter deep power down mode
 *
 * @param None
 * @retval None
 */
static void nbu_to_deep_power_down_mode(void)
{
  uint32_t RAM_PWR_DS_EN = 0;
  uint32_t RAM_PWR_SD_EN = 0;

  /* RF2P4GHZ_CTRL Register to defualt state */
  RFMC->RF2P4GHZ_CTRL = RFMC_RF2P4GHZ_CTRL_CPU_RST_MASK | RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK;  
    
  while((RFMC->RF2P4GHZ_STAT & RFMC_RF2P4GHZ_STAT_BLE_STATE_MASK) != RFMC_RF2P4GHZ_STAT_BLE_STATE(0));   
  
  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_WKUP_IE(DPDM_RFMC_RF2p4GHz_CTRL_LP_WAKEUP_IE);
  RFMC->RF2P4GHZ_CTRL = (RFMC->RF2P4GHZ_CTRL&~RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK) | RFMC_RF2P4GHZ_CTRL_LP_MODE(DPDM_RFMC_LP_MODE);

  RAM_PWR_DS_EN = 0;

  RAM_PWR_SD_EN = 0;

  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_DS_EN_MASK) | RF_CMC1_RAM_PWR_DS_EN(RAM_PWR_DS_EN);
  RF_CMC1->RAM_PWR = (RF_CMC1->RAM_PWR&~RF_CMC1_RAM_PWR_SD_EN_MASK) | RF_CMC1_RAM_PWR_SD_EN(RAM_PWR_SD_EN);
  RF_CMC1->RADIO_TRIM = (RF_CMC1->RADIO_TRIM&~RF_CMC1_RADIO_TRIM_BG_TRIM_MASK) | RF_CMC1_RADIO_TRIM_BG_TRIM(DPDM_RF_CMC_BG_TRIM);

  RF_CMC1_RAM_PWR =  RF_CMC1->RAM_PWR;//save to globals now bc reg space could be inaccessable when reg_dump is called
  RF_CMC1_RADIO_TRIM = RF_CMC1->RADIO_TRIM;

  RFMC->RF2P4GHZ_CTRL &= ~RFMC_RF2P4GHZ_CTRL_XO_EN_MASK;
  RFMC->RF2P4GHZ_CTRL |= RFMC_RF2P4GHZ_CTRL_LP_ENTER_MASK; //as soon as this executes do not try to access RF_CMC1 domain while debugging or IAR it will crash
  RFMC_RF2P4GHZ_CTRL = RFMC->RF2P4GHZ_CTRL; //save reg in global now bc reg space could be inaccessable when reg_dump is called   
}


/*
 * @brief Select the NBU power mode
 *
 * @param Low power mode selected for NBU
 * @retval None
 */
void nbu_low_power_config(nbu_config_type nbu_lp_config)
{
  
   PLATFORM_EnableLdoForce();
  
    switch(nbu_lp_config.power_mode)
    {
      
        case NBU_SLEEP_MODE:
          
          nbu_to_sleep_mode();
          
          break;
          
        case NBU_DEEP_SLEEP_MODE:
          
          nbu_to_deep_sleep_mode();
          
          break;
          
        case NBU_POWER_DOWN_MODE:

          nbu_to_power_down_mode();
          
          break;
            
        case NBU_DEEP_POWER_DOWN_MODE: 

          nbu_to_deep_power_down_mode();
          
          break; 
          
        case NBU_DEEP_SLEEP_MODE_NO_RET: 

          nbu_to_deep_sleep_mode_no_ret();
          
          break;  
         
     
    }
  
}

/*
 * @brief Configure NBU when is required to be in active mode 
 *
 * @param clock configuration
 * @retval None
 */
void nbu_configuration( uint8_t clock_config)
{
    fro192m_rf_clk_config_t fro192m_config;
    uint32_t delay = 8000;
      
    if(clock_config == NBU_CLK_32MHZ)
    {   
        fro192m_config.range = kFro192M_Range32M;
        fro192m_config.apb_rfcmc_div = kFro192M_ClkDivBy2;
    }else
    {
        fro192m_config.range = kFro192M_Range64M;
        fro192m_config.apb_rfcmc_div = kFro192M_ClkDivBy4;      
    }
    
    CLOCK_InitRfFro192M(&fro192m_config);

    /* Configuration for Radio subdomain reset and clock gating */
    
    /* Flush CPU0-NBU messaging buffers before radio initialization */
    *SMU2_Message_Buffer_CPU_TX = FLUSH;
    *SMU2_Message_Buffer_CPU_RX = FLUSH;
  
    /* Enable XO analog domain */
    RFMC->XO_CTRL |= RFMC_XO_CTRL_XO_ANA_EN_MASK;
  
    /* Eanble 32MHz clock to the radio subdomain */
    RFMC->RF2P4GHZ_CTRL |= RFMC_RF2P4GHZ_CTRL_XO_EN_MASK;
    while(((RFMC->XO_STAT & RFMC_XO_STAT_XO_EN_MASK) == 0) && ((RFMC->XO_STAT & RFMC_XO_STAT_XTAL_RDY_MASK) == 0));
    
    /* Release the NBU CPU from reset state, keep in active mode */
    RFMC->RF2P4GHZ_CTRL &= ~(RFMC_RF2P4GHZ_CTRL_RST_MASK | 
                             RFMC_RF2P4GHZ_CTRL_RF_POR_MASK | 
                             RFMC_RF2P4GHZ_CTRL_CPU_RST_MASK | 
                             RFMC_RF2P4GHZ_CTRL_LP_MODE_MASK);


    
    /* Release the NBU RAM from reset state */
    CIU2->CIU2_CPU_CPU2_CTRL = 0x1;

   while(delay--)
   {
      /* Do nothing */
   }
        
    PLATFORM_EnableLdoForce();
      
}

/*
 * @brief Release NBU from reset 
 *
 * @param None
 * @retval None
 */
void nbu_release_from_reset(void)
{

    /* Release the NBU CPU from reset state, keep in active mode */
    RFMC->RF2P4GHZ_CTRL &= ~(RFMC_RF2P4GHZ_CTRL_RST_MASK | 
                             RFMC_RF2P4GHZ_CTRL_RF_POR_MASK | 
                             RFMC_RF2P4GHZ_CTRL_CPU_RST_MASK);
 
    /* Release the NBU RAM from reset state */
    CIU2->CIU2_CPU_CPU2_CTRL = 0x1;  
}

/*
 * @brief Send Command to NBU to Sync
 *
 * @param None
 * @retval None
 */
void nbu_sync_cmd(void)
{
    /* Send NBU_SYNC CMD command to the NBU to start coremark */
    *SMU2_Message_Buffer_CPU_TX = NBU_SYNC_CMD;
    /* Wait to receive NBU_SYNC_ACK acknowledge from the NBU */
    while(*SMU2_Message_Buffer_CPU_RX != NBU_SYNC_ACK);
    /* Flush buffers */
    *SMU2_Message_Buffer_CPU_TX = FLUSH;
    *SMU2_Message_Buffer_CPU_RX = FLUSH;
     
}

/*
 * @brief Send Command to NBU to start running coremark on NBU
 *
 * @param None
 * @retval None
 */
void nbu_start_coremark_cmd(void)
{
   /* Send NBU_CMK_START_CMD command to the NBU to start coremark */
    *SMU2_Message_Buffer_CPU_TX = NBU_CMK_START_CMD;
    /* Wait to receive NBU_CMK_START_ACK acknowledge from the NBU */
    while(*SMU2_Message_Buffer_CPU_RX != NBU_CMK_START_ACK);
    /* Flush buffers */
    *SMU2_Message_Buffer_CPU_TX = FLUSH;
    *SMU2_Message_Buffer_CPU_RX = FLUSH;

}

/*
 * @brief Send Command to NBU to stop running coremark on NBU
 *
 * @param None
 * @retval None
 */
void nbu_stop_coremark_cmd(void)
{
     /* Send NBU_CMK_STOP_CMD command to the NBU to start coremark */
    *SMU2_Message_Buffer_CPU_TX = NBU_CMK_STOP_CMD;
    /* Wait to receive NBU_CMK_STOP_ACK acknowledge from the NBU */
    while(*SMU2_Message_Buffer_CPU_RX != NBU_CMK_STOP_ACK);
    /* Flush buffers */
    *SMU2_Message_Buffer_CPU_TX = FLUSH;
    *SMU2_Message_Buffer_CPU_RX = FLUSH;
  
}

/*
 * @brief Send Command to NBU to start running a empty while loop on NBU
 *
 * @param None
 * @retval None
 */
void nbu_start_while_cmd(void)
{
     /* Send NBU_RUN_WHILE_LOOP command to the NBU to start coremark */
    *SMU2_Message_Buffer_CPU_TX = NBU_WHILE_LOOP_START_CMD;
    /* Wait to receive NBU_WHILE LOOP_START_ACK acknowledge from the NBU */
    while(*SMU2_Message_Buffer_CPU_RX != NBU_WHILE_LOOP_START_ACK);
    /* Flush buffers */
    *SMU2_Message_Buffer_CPU_TX = FLUSH;
    *SMU2_Message_Buffer_CPU_RX = FLUSH;  
}

/*
 * @brief Send Command to NBU to stop running a empty while loop on NBU
 *
 * @param None
 * @retval None
 */
void nbu_stop_while_cmd(void)
{
     /* Send NBU_STOP_WHILE_LOOP command to the NBU to start coremark */
    *SMU2_Message_Buffer_CPU_TX = NBU_WHILE_LOOP_STOP_CMD;
    /* Wait to receive NBU_WHILE LOOP_STOP_ACK acknowledge from the NBU */
    while(*SMU2_Message_Buffer_CPU_RX != NBU_WHILE_LOOP_STOP_ACK);
    /* Flush buffers */
    *SMU2_Message_Buffer_CPU_TX = FLUSH;
    *SMU2_Message_Buffer_CPU_RX = FLUSH;  
}

/*
 * @brief Send Command to enter on wait for interrupt state
 *
 * @param None
 * @retval None
 */
void nbu_start_wfi_cmd(void)
{
     /* Send NBU_RUN_WHILE_LOOP command to the NBU to start coremark */
    *SMU2_Message_Buffer_CPU_TX = NBU_WFI_START_CMD;
    /* Wait to receive NBU_WHILE LOOP_START_ACK acknowledge from the NBU */
    while(*SMU2_Message_Buffer_CPU_RX != NBU_WFI_START_ACK);
    /* Flush buffers */
    *SMU2_Message_Buffer_CPU_TX = FLUSH;
    *SMU2_Message_Buffer_CPU_RX = FLUSH;  
}

/*
 * @brief Force LDO configurations
 *
 * @param None
 * @retval None
 */
void PLATFORM_EnableLdoForce(void)
{

    if ((RFMC->VERID & RFMC_VERID_RADIO_ID_MASK) == 0x4700 || (RFMC->VERID & RFMC_VERID_RADIO_ID_MASK) == 0x4500)
    {
        uint32_t tmp;

        /* Enable XTAL LDO force and update LDO trim value to 0.885V  */
        RFMC->XO_TEST |= (RFMC_XO_TEST_LDO_FORCE(1) | RFMC_XO_TEST_LDO_TRIM(1));

        /* Force LDOs */
        XCVR_ANALOG->LDO_0 |= (XCVR_ANALOG_LDO_0_LDO_PLL_FORCE_MASK | XCVR_ANALOG_LDO_0_LDO_VCO_FORCE_MASK |
                               XCVR_ANALOG_LDO_0_LDO_RXTXHF_FORCE_MASK | XCVR_ANALOG_LDO_0_LDO_RXTXLF_FORCE_MASK |
                               XCVR_ANALOG_LDO_0_LDO_CAL_FORCE_MASK);

        tmp = XCVR_MISC->LDO_TRIM_0;
        tmp &= ~(XCVR_MISC_LDO_TRIM_0_LDO_RXTXHF_TRIM_OFFSET_MASK | XCVR_MISC_LDO_TRIM_0_LDO_RXTXLF_TRIM_OFFSET_MASK |
                 XCVR_MISC_LDO_TRIM_0_LDO_VCO_TRIM_OFFSET_MASK | XCVR_MISC_LDO_TRIM_0_LDO_PLL_TRIM_OFFSET_MASK);

        /* Update ldo trim offset values */
        tmp |= (XCVR_MISC_LDO_TRIM_0_LDO_RXTXLF_TRIM_OFFSET(6) | XCVR_MISC_LDO_TRIM_0_LDO_RXTXHF_TRIM_OFFSET(6) |
                XCVR_MISC_LDO_TRIM_0_LDO_VCO_TRIM_OFFSET(2) | /* resolution is 4 codes ... translates into +8 */
                XCVR_MISC_LDO_TRIM_0_LDO_PLL_TRIM_OFFSET(6));

        XCVR_MISC->LDO_TRIM_0 = tmp;
    }

}
  
   
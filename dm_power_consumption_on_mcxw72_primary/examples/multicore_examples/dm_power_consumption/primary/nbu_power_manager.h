/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _NBU_POWER_MANAGER_H_
#define _NBU_POWER_MANAGER_H_

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define NBU_SLEEP_MODE              (0U)
#define NBU_DEEP_SLEEP_MODE         (1U)
#define NBU_POWER_DOWN_MODE         (2U)
#define NBU_DEEP_POWER_DOWN_MODE    (3U)
#define NBU_DEEP_SLEEP_MODE_NO_RET  (4U)    
   
   
#define NBU_CLK_32MHZ (0U)
#define NBU_CLK_64MHZ (1U)


   
typedef struct
{
  uint8_t power_mode;
  uint8_t lp_enter;//-
  uint8_t cpu_rst; //-
  uint8_t post_div_sel; //-
  uint8_t fro_div; //-
  uint8_t xo_ana_en;//-
  uint8_t xo_ene; //-
  uint16_t ram_retention;
  
}nbu_config_type;
   
/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*
 * @brief Select the NBU power mode
 *
 * @param Low power mode selected for NBU
 * @retval None
 */
void nbu_low_power_config(nbu_config_type nbu_lp_config);

/*
 * @brief Configure NBU when is required to be in active mode 
 *
 * @param clock configuration
 * @retval None
 */
void nbu_configuration( uint8_t clock_config);

/*
 * @brief Send Command to NBU to Sync
 *
 * @param None
 * @retval None
 */
void nbu_sync_cmd(void);

/*
 * @brief Send Command to NBU to start running coremark on NBU
 *
 * @param None
 * @retval None
 */
void nbu_start_coremark_cmd(void);

/*
 * @brief Send Command to NBU to start running a empty while loop on NBU
 *
 * @param None
 * @retval None
 */
void nbu_start_while_cmd(void);

/*
 * @brief Send Command to NBU to stop running coremark on NBU
 *
 * @param None
 * @retval None
 */
void nbu_stop_coremark_cmd(void);

/*
 * @brief Send Command to NBU to stop running a empty while loop on NBU
 *
 * @param None
 * @retval None
 */
void nbu_stop_while_cmd(void);

/*
 * @brief Send Command to enter on wait for interrupt state
 *
 * @param None
 * @retval None
 */
void nbu_start_wfi_cmd(void);

/*
 * @brief Release NBU from reset 
 *
 * @param None
 * @retval None
 */
void nbu_release_from_reset(void);

/*
 * @brief Force LDO configurations
 *
 * @param None
 * @retval None
 */
void PLATFORM_EnableLdoForce(void);


#endif /*_NBU_POWER_MANAGER_H_*/
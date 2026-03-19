/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef CE_SUPPORT_H_
#define CE_SUPPORT_H_

/*******************************************************************************
 * DEFINITION
 ******************************************************************************/

/*******************************************************************************
 * API
 ******************************************************************************/
#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus*/

/*
 * @brief LCE initalization function
 *
 * @param None
 * @retval None
 */
void BOARD_CE_Init(void);

/*!
 * brief DSP IRQ handle function.
 *
 * This function handles the DSP IRQ request.
 *
 */
void DSP_IRQHandler(void);

/*
 * @brief LCE Matrix multiplication buffers and parameters configuration
 *
 * @param None
 * @retval 0 Initialization is successful.
 */
int CE_config_MatrixMul_F32(void);

/*
 * @brief LCE Matrix multiplication execution
 *
 * @param None
 * @retval None
 */
void CE_execute_MatrixMul_F32(void);

#if defined(__cplusplus)
}
#endif /* __cplusplus*/

#endif /* _CE_SUPPORT_H_ */

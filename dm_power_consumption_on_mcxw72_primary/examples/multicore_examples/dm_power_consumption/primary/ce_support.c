/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "board.h"
#include "fsl_ce.h"
#include "fsl_ce_if.h"
#include "fsl_ce_cmd.h"
#include "fsl_mu.h"
#include "ce_support.h"
#include "fsl_debug_console.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* LCE configuration defines */
#define CE_IMAGE_START       ce_fw
#define CE_IMAGE_SIZE        sizeof(ce_fw)
#define CE_STCM_ADDRESSESS   CE_STCM5_BASE

#define CFFT_INPUT_LENGTH    (1024U)
#define MU_REGISTER          MUA
#define Nmax                 (3600U)

/*Number of commands that will be queue in DSP */
#define LCE_CMD_QUEUE        (CE_CMD_MAX_CMDS_ZVQ)

/* The default value 3 is used to support different ARM Core, such as CM0P, CM4,
 * CM7, and CM33, etc. The minimum number of priority bits implemented in the
 * NVIC is 2 on these SOCs. The value of mininum priority is 3 (2^2 - 1). So,
 * the default value is 3.
 */
#define CE_ISR_PRIORITY (3U)

/*******************************************************************************
 * Variables
 ******************************************************************************/
/* Include LCE library as txt file */
 unsigned char ce_fw[] = {
#include "ce_kw47_mcxw72.txt"
};

/* Variables for LCE operations */
#if (defined(__ICCARM__))
uint32_t cmd_buffer[256] @ "dspvA";
int32_t status_buffer[128 + 6] @ "dspvB";

float matA[Nmax] @ "dspvC";
float matB[Nmax] @ "dspvC";
float matC[Nmax] @ "dspvC";
float matC2[Nmax] @ "dspvC";
#elif (defined(__CC_ARM) || defined(__ARMCC_VERSION))
__attribute__((section("dspvA"), zero_init)) uint32_t cmd_buffer[256];
__attribute__((section("dspvB"), zero_init)) int32_t status_buffer[128 + 6];

__attribute__((section("dspvC"), zero_init)) float matA[Nmax];
__attribute__((section("dspvC"), zero_init)) float matB[Nmax];
__attribute__((section("dspvC"), zero_init)) float matC[Nmax];
__attribute__((section("dspvC"), zero_init)) float matC2[Nmax];
#elif (defined(__GNUC__))
__attribute__((section(".dspvA,\"aw\",%nobits @"))) uint32_t ce_cmd_buffer[256];
__attribute__((section(".dspvB,\"aw\",%nobits @"))) int32_t ce_status_buffer[128 + 6];

__attribute__((section(".dspvC,\"aw\",%nobits @"))) float matA[Nmax];
__attribute__((section(".dspvC,\"aw\",%nobits @"))) float matB[Nmax];
__attribute__((section(".dspvC,\"aw\",%nobits @"))) float matC[Nmax];
#endif

/* Matrix Multiplication input */
const int inputA[Nmax] = {
#include "mat_mult_input_A.txt"
};
/* Matrix Multiplication input */
const int inputB[Nmax] = {
#include "mat_mult_input_B.txt"
};
/* Matrix Multiplication ouput only as reference to validate operation */
const int outputC_ref[Nmax] = {
#include "mat_multf32_60x60x60_C_ref.txt"
};

/* Global variables for LCE operations */
ce_cmdbuffer_t fsl_ce_cmdbuffer;
uint8_t dsp_v_status = 0; /*0 = No error */

float outRef[Nmax];

/*******************************************************************************
 * Code
 ******************************************************************************/
/*
 * @brief LCE initalization function
 *
 * @param None
 * @retval None
 */
 void BOARD_CE_Init(void)
{
    ce_copy_image_t ce_image;

    /* Enable MU interrupt */
 //   NVIC_SetPriority(DSP_IRQn, CE_ISR_PRIORITY);
 //   (void)EnableIRQ(DSP_IRQn);
 //   MU_EnableInterrupts(MUA, kMU_GenInt0InterruptEnable);

    ce_image.srcAddr  = (uint32_t)CE_IMAGE_START;
    ce_image.size     = CE_IMAGE_SIZE;
    ce_image.destAddr = CE_STCM_ADDRESSESS;

    CE_Init(&ce_image);
}

/*!
 * brief DSP IRQ handle function.
 *
 * This function handles the DSP IRQ request.
 *
 */
void DSP_IRQHandler(void)
{
    CE_CmdReset();
    /* Clear CE interrupt */
    MU_ClearStatusFlags(MUA, kMU_GenInt0Flag);
}

/*
 * @brief LCE Matrix multiplication buffers and parameters configuration
 *
 * @param None
 * @retval 0 Initialization is successful.
 */
int CE_config_MatrixMul_F32(void)
{
    int status;
    float* temp;
    int i;
    
    /* Initialize buffer structure */
    status = CE_CmdInitBuffer(&fsl_ce_cmdbuffer,
                       ce_cmd_buffer,
                       ce_status_buffer,
                       kCE_CmdModeMultipleNonBlocking );
     
#if 1   
    /* Call Null command just to verify communication */
    status = CE_NullCmd();

    /* Launch Queue  */
    CE_CmdLaunch(1); /* 1 = Launches the queue */

#endif     
    /* Get Input A buffer to arrays on LCE memory */
    for (i = 0; i < Nmax; i++)
    {
        temp    = (float *)&inputA[i];
        matA[i] = *temp;
    }

    /* Get Input B buffer to arrays on LCE memory */
    for (i = 0; i < Nmax; i++)
    {
        temp    = (float *)&inputB[i];
        matB[i] = *temp;
    }

    /* This buff is only required to check the results if needed */
    for( i=0; i < Nmax; i++)
    {
        temp = (float *)&outputC_ref[i];
        outRef[i] = *temp;
    }
     
    return status;
}

/*
 * @brief LCE Matrix multiplication execution
 *
 * @param None
 * @retval None
 */
void CE_execute_MatrixMul_F32(void)
{
    int i;

    while(CE_CmdCheckStatus() != CE_STATUS_IDLE)
    {
        /* Empty just waiting for Idle state*/
    }
        /* Add commands un queue equal to the configured queu number */
        for(i=0; i<LCE_CMD_QUEUE; i++)
        {
          /* Add DSP coomands in the queue*/
          dsp_v_status = CE_MatrixMul_F32(matC, matA, matB, 60, 60, 60);      
        }
        /* Launch Queue  */
        CE_CmdLaunch(1); /* 1 = Launches the queue */

}



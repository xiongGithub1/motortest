/*
 * Gtm_TimInit.c
 *
 *  Created on: 2023骞�鏈�5鏃�
 *      Author: zhaopinyong
 */
#include "Gtm_TimInit.h"
#include "Configuration.h"
#include "DMA_Config.h"

void TIM_Init(void)
{
	Tim_3930_Init();
	Tim_3930_z_Init();

    Tim_Wheel_Speed1_Init();
    Tim_Wheel_Speed2_Init();
    Tim_Wheel_Speed3_Init();
    Tim_Wheel_Speed4_Init();

    Tim_9180PFB1_Init();
    Tim_9180PFB2_Init();
    Tim_9180PFB3_Init();
}

void Tim_3930_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_3930];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_3930_CH1);


	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */

	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_7);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_3930].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_3930_CH1 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 1;

	IfxGtm_PinMap_setTimTin(&HAL3930_IN, IfxPort_InputMode_noPullDevice);


	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter


	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}

void Tim_3930_z_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_3930];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_3930_CH2);


	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */

	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_7);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_3930].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_3930_CH2 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 1;


	IfxGtm_PinMap_setTimTin(&HAL3930_IN_Z, IfxPort_InputMode_noPullDevice);


	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter


	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}

void Tim_Wheel_Speed1_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_WHEEL];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_WHEEL_CH1);


	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */

	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_7);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

//	{
//		IfxGtm_Tim_Ch_setNotificationMode(GTM_TIM_CH, IfxGtm_IrqMode_pulseNotify);
//		IfxGtm_Tim_Ch_setChannelNotification(GTM_TIM_CH, TRUE, FALSE, FALSE, FALSE); /* Enable NEWVAL interrupt */
//
//		volatile Ifx_SRC_SRCR *src;
//		src = IfxGtm_Tim_Ch_getSrcPointer(&MODULE_GTM, IfxGtm_Tom_1, IfxGtm_Tim_Ch_0);
//		IfxSrc_init(src, 0, ISR_PRIORITY_TIM1_TPWM_CH0);
//		IfxSrc_enable(src);
//	}

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_WHEEL].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_WHEEL_CH1 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 0;

	IfxGtm_PinMap_setTimTin(&WHEEL_SPEED1, IfxPort_InputMode_noPullDevice);


	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter


	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}

void Tim_Wheel_Speed2_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_WHEEL];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_WHEEL_CH2);


	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */

	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_7);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_WHEEL].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_WHEEL_CH2 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 0;

	IfxGtm_PinMap_setTimTin(&WHEEL_SPEED2, IfxPort_InputMode_noPullDevice);


	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter


	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}

void Tim_Wheel_Speed3_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_WHEEL];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_WHEEL_CH3);


	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */

	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_7);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_WHEEL].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_WHEEL_CH3 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 0;

	IfxGtm_PinMap_setTimTin(&WHEEL_SPEED3, IfxPort_InputMode_noPullDevice);


	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter


	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}

void Tim_Wheel_Speed4_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_WHEEL];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_WHEEL_CH4);


	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */

	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_7);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_WHEEL].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_WHEEL_CH4 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 0;

	IfxGtm_PinMap_setTimTin(&WHEEL_SPEED4, IfxPort_InputMode_noPullDevice);


	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter


	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}


void Tim_9180PFB1_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_9180PFB];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_9180PFB_CH1);

	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */
	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_0);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_9180PFB].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_9180PFB_CH1 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 0;

	IfxGtm_PinMap_setTimTin(&TLE9180PFB1, IfxPort_InputMode_noPullDevice);

	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter

	{
		IfxGtm_Tim_Ch_setNotificationMode(GTM_TIM_CH, IfxGtm_IrqMode_pulseNotify);
		IfxGtm_Tim_Ch_setChannelNotification(GTM_TIM_CH, TRUE, FALSE, FALSE, FALSE); /* Enable NEWVAL interrupt */

		volatile Ifx_SRC_SRCR *src;
		src = IfxGtm_Tim_Ch_getSrcPointer(&MODULE_GTM, TIM_9180PFB, TIM_9180PFB_CH1);
		IfxSrc_init(src, IfxSrc_Tos_dma, DMA_CHANNEL_PFB1);
		IfxSrc_enable(src);
	}

	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}

void Tim_9180PFB2_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_9180PFB];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_9180PFB_CH2);


	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */

	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_0);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_9180PFB].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_9180PFB_CH2 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 0;

	IfxGtm_PinMap_setTimTin(&TLE9180PFB2, IfxPort_InputMode_noPullDevice);


	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter

	{
		IfxGtm_Tim_Ch_setNotificationMode(GTM_TIM_CH, IfxGtm_IrqMode_pulseNotify);
		IfxGtm_Tim_Ch_setChannelNotification(GTM_TIM_CH, TRUE, FALSE, FALSE, FALSE); /* Enable NEWVAL interrupt */

		volatile Ifx_SRC_SRCR *src;
		src = IfxGtm_Tim_Ch_getSrcPointer(&MODULE_GTM, TIM_9180PFB, TIM_9180PFB_CH2);
		IfxSrc_init(src, IfxSrc_Tos_dma, DMA_CHANNEL_PFB2);
		IfxSrc_enable(src);
	}

	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}

void Tim_9180PFB3_Init(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_9180PFB];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_9180PFB_CH3);


	/* Set TIM mode */
	GTM_TIM_CH->CTRL.B.TIM_MODE = IfxGtm_Tim_Mode_pwmMeasurement;

	/* CMU_CLK0 -> TIM source clock */

	IfxGtm_Tim_Ch_setClockSource(GTM_TIM_CH, IfxGtm_Cmu_Clk_0);

	GTM_TIM_CH->CTRL.B.CNTS_SEL = IfxGtm_Tim_CntsSel_cntReg; /* Use CNT as input to CNTS */
	GTM_TIM_CH->CTRL.B.GPR0_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNTS as input for GPR0 */
	GTM_TIM_CH->CTRL.B.GPR1_SEL = IfxGtm_Tim_GprSel_cnts; /* Use CNT as input for GPR1 */

	/* Input configuration, use current channel input */
	MODULE_GTM.TIM[TIM_9180PFB].IN_SRC.U = 1 << (IFX_GTM_TIM_IN_SRC_MODE_0_OFF + TIM_9180PFB_CH3 * (IFX_GTM_TIM_IN_SRC_MODE_1_OFF - IFX_GTM_TIM_IN_SRC_MODE_0_OFF)); // MODE 0
	GTM_TIM_CH->CTRL.B.CICTRL	= IfxGtm_Tim_Input_currentChannel;

	/* Signal level control
	 * 0: Measurement starts with falling edge
	 * 1:                         rising edge  */
	GTM_TIM_CH->CTRL.B.DSL = 0;

	IfxGtm_PinMap_setTimTin(&TLE9180PFB3, IfxPort_InputMode_noPullDevice);


	/* TIM filter setting */
	GTM_TIM_CH->CTRL.B.FLT_CNT_FRQ = 0; // FLT_CNT counts with CMU_CLK0

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_RE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_RE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_RE = 0;

	/* Immediate edge propagation mode */
	GTM_TIM_CH->CTRL.B.FLT_MODE_FE = 0;
	GTM_TIM_CH->CTRL.B.FLT_CTR_FE = 0;
	GTM_TIM_CH->ECTRL.B.EFLT_CTR_FE = 0;

	/* Filter value */
	GTM_TIM_CH->FLT_FE.U = 10;
	GTM_TIM_CH->FLT_RE.U = 10;

	GTM_TIM_CH->CTRL.B.FLT_EN = 1; // Enable filter

	{
		IfxGtm_Tim_Ch_setNotificationMode(GTM_TIM_CH, IfxGtm_IrqMode_pulseNotify);
		IfxGtm_Tim_Ch_setChannelNotification(GTM_TIM_CH, TRUE, FALSE, FALSE, FALSE); /* Enable NEWVAL interrupt */

		volatile Ifx_SRC_SRCR *src;
		src = IfxGtm_Tim_Ch_getSrcPointer(&MODULE_GTM, TIM_9180PFB, TIM_9180PFB_CH3);
		IfxSrc_init(src, IfxSrc_Tos_dma, DMA_CHANNEL_PFB3);
		IfxSrc_enable(src);
	}

	/* Enable TIM channel */
	GTM_TIM_CH->CTRL.B.TIM_EN = 1;
}

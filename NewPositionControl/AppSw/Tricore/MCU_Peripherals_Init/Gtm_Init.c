/*
 * Gtm_Init.c
 *
 *  Created on: 2023
 *      Author: zhaopinyong
 */

#include "Gtm_Init.h"
#include "IfxCpu.h"
#include "PmsmFoc_Inverter.h"
#include "PmsmFoc_UserConfig.h"
#include "Cpu0_Main.h"
#include "ConfigurationIsr.h"
#include "Gtm_TimInit.h"
#include "DMA_Config.h"



/*            ________
 *  basic:            |_________    SL=1
 *                 ________
 *  pwmGH:    ____|        |____    SL=0
 *            ____          ____
 *  pwmGL:        |________|
 *                     _________
 *  adcTri:   ________|         |   failing trigger
 *
 *
 */

Ifx_GTM *gtm;

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
void PmsmFoc_Gtm_initGtm(void)
{
    boolean interruptState;
    Ifx_GTM *gtm= &MODULE_GTM;

    interruptState= IfxCpu_disableInterrupts();   /*  disable interrupts */

    /* Enable the GTM Module */
    IfxGtm_enable(gtm);

    /*  Must be set to 200M later the GTM clock is set*/
    gtm->CTRL.U = gtm->CTRL.U & ~1;
    gtm->CLS_CLK_CFG.U = (gtm->CLS_CLK_CFG.U & ~3) | 1;

    float32 frequency = IfxGtm_Cmu_getModuleFrequency(gtm);
    g_AppCpu0.info.gtmCls0Freq = frequency;

    /* Set the global clock frequencies */
    IfxGtm_Cmu_setGclkFrequency(gtm, frequency);

    uint16 psw = IfxScuWdt_getCpuWatchdogPassword();
    IfxScuWdt_clearCpuEndinit(psw);
    MODULE_GTM.CMU.CLK[7].CTRL.B.CLK_CNT = 199;	/* TIM CMU_CLK1 1Mhz   */
    IfxScuWdt_setCpuEndinit(psw);

    /* Initialize the PWM Channels */
    PmsmFoc_Gtm_initAtom(gtm);  /* TOM with DTM, two Channel per phase */

    /* Initialize TIM Driver */
    TIM_Init();

    /* enable interrupts again */
    IfxCpu_restoreInterrupts(interruptState);
    /*
     * FXCLK     TOM modules
     * CMU_CLK0  FXCLK use  and ATOM modules
     * CMU_CLK1  DTM modules
     * CMU_CLK7  TIM modules divider
     */
    IfxGtm_Cmu_enableClocks(gtm, IFXGTM_CMU_CLKEN_FXCLK | IFXGTM_CMU_CLKEN_CLK0 | IFXGTM_CMU_CLKEN_CLK1 | IFXGTM_CMU_CLKEN_CLK7);

}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
void PmsmFoc_Gtm_initAtom(Ifx_GTM *gtm)
{
	Gtm_Trigger_ADC(gtm);
	Gtm_Dtm_init(gtm);
	PmsmFoc_Gtm_PwmOut(gtm);
	PmsmFoc_Gtm_Basic_Timer(gtm);
}


void PmsmFoc_Gtm_Basic_Timer(Ifx_GTM *gtm)
{
	/* Basic channel initialization */
	gtm->ATOM[0].CH0.CTRL.B.RST_CCU0 = IfxGtm_Atom_Ch_ResetEvent_onCm0;
	gtm->ATOM[0].CH0.CTRL.B.MODE = IfxGtm_Atom_Mode_outputPwm;		/*  PWM  */
	gtm->ATOM[0].CH0.CTRL.B.UDMODE = 0;     /*  up mode */   //and down, CM0,CM1 are updated if CN0 reaches CM0  */
	gtm->ATOM[0].CH0.CTRL.B.CLK_SRC_SR = IfxGtm_Cmu_Clk_0;
	gtm->ATOM[0].CH0.CTRL.B.SL = Ifx_ActiveState_high;
	gtm->ATOM[0].CH0.CTRL.B.TRIGOUT = IfxGtm_Atom_Ch_OutputTrigger_generate;	/* use compare match as TRIG_[x] */

	/* Set initial duty and period value */
	gtm->ATOM[0].CH0.SR0.B.SR0 = (uint32)g_motorControl.pmsmFoc.Tpwm;
	gtm->ATOM[0].CH0.SR1.B.SR1 = (uint32)(g_motorControl.pmsmFoc.Tpwm*0.5F);
	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL0 = 2;
	gtm->ATOM[0].AGC.GLB_CTRL.B.HOST_TRIG = 1;
	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL0 = 1;

	gtm->ATOM[0].AGC.INT_TRIG.B.INT_TRIG0 = 2;

	/* shadow transfer and channel enable */
	gtm->ATOM[0].AGC.OUTEN_CTRL.B.OUTEN_CTRL0 = 2;	// enable output
	gtm->ATOM[0].AGC.GLB_CTRL.B.UPEN_CTRL0 = 2;		// enable shadow transfer
	gtm->ATOM[0].AGC.ENDIS_CTRL.B.ENDIS_CTRL0 = 2;	// enable channel

	/* Set a test pin */
	IfxGtm_PinMap_setAtomTout(tle5012_trig[0], IfxPort_OutputMode_pushPull, IfxPort_PadDriver_cmosAutomotiveSpeed1);

//	volatile Ifx_SRC_SRCR *src;																//interrupt setting
//	IfxGtm_Atom_Ch_setNotification(
//			&gtm->ATOM[0],
//			IfxGtm_Atom_Ch_0,
//			IfxGtm_IrqMode_pulseNotify,
//			FALSE,  				//CM0匹配(周期匹配)，当 CN0>=CM0,重新触发必须CN0<CM1后
//			TRUE 					//CM1比较匹配中断(占空比匹配)，当 CN0>=CM1,重新触发必须CN0>=CM0后
//			);
//	src = IfxGtm_Atom_Ch_getSrcPointer(gtm, IfxGtm_Atom_0, 0);
//	IfxSrc_init(src, IfxSrc_Tos_cpu0, ISR_PRIORITY_ATOM_TIMER);
//	IfxSrc_enable(src);

	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL0 = 2;
	gtm->ATOM[0].AGC.GLB_CTRL.B.HOST_TRIG = 1;		// enable trigger, channel enable active
	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL0 = 1;
}

void PmsmFoc_Gtm_PwmOut(Ifx_GTM *gtm)
{
	/* Basic channel initialization */
	gtm->ATOM[0].CH1.CTRL.B.RST_CCU0 = IfxGtm_Atom_Ch_ResetEvent_onTrigger;
	gtm->ATOM[0].CH2.CTRL.B.RST_CCU0 = IfxGtm_Atom_Ch_ResetEvent_onTrigger;
	gtm->ATOM[0].CH3.CTRL.B.RST_CCU0 = IfxGtm_Atom_Ch_ResetEvent_onTrigger;
	gtm->ATOM[0].CH1.CTRL.B.MODE = IfxGtm_Atom_Mode_outputPwm;		/*  PWM  */
	gtm->ATOM[0].CH2.CTRL.B.MODE = IfxGtm_Atom_Mode_outputPwm;
	gtm->ATOM[0].CH3.CTRL.B.MODE = IfxGtm_Atom_Mode_outputPwm;
	gtm->ATOM[0].CH1.CTRL.B.UDMODE = 0;     /*  up mode */
	gtm->ATOM[0].CH2.CTRL.B.UDMODE = 0;
	gtm->ATOM[0].CH3.CTRL.B.UDMODE = 0;
	gtm->ATOM[0].CH1.CTRL.B.CLK_SRC_SR = IfxGtm_Cmu_Clk_0;
	gtm->ATOM[0].CH2.CTRL.B.CLK_SRC_SR = IfxGtm_Cmu_Clk_0;
	gtm->ATOM[0].CH3.CTRL.B.CLK_SRC_SR = IfxGtm_Cmu_Clk_0;

	gtm->ATOM[0].CH1.CTRL.B.SL = Ifx_ActiveState_low;
	gtm->ATOM[0].CH2.CTRL.B.SL = Ifx_ActiveState_low;
	gtm->ATOM[0].CH3.CTRL.B.SL = Ifx_ActiveState_low;
	gtm->ATOM[0].CH1.CTRL.B.TRIGOUT = IfxGtm_Atom_Ch_OutputTrigger_forward;	/* use compare match as TRIG_[x] */
	gtm->ATOM[0].CH2.CTRL.B.TRIGOUT = IfxGtm_Atom_Ch_OutputTrigger_forward;
	gtm->ATOM[0].CH3.CTRL.B.TRIGOUT = IfxGtm_Atom_Ch_OutputTrigger_forward;

	/* Set initial duty and period value */
//	Atom_PWM_Set_Timer(Tom_Period, Tom_duty);

	gtm->ATOM[0].AGC.INT_TRIG.B.INT_TRIG1 = 2;
	gtm->ATOM[0].AGC.INT_TRIG.B.INT_TRIG2 = 2;
	gtm->ATOM[0].AGC.INT_TRIG.B.INT_TRIG3 = 2;


	/* Set a test pin */
	uint8 i;
	for(i=0;i<3;i++)
	{
		IfxGtm_PinMap_setAtomTout(ccx_Atom[i],IfxPort_OutputMode_pushPull, IfxPort_PadDriver_cmosAutomotiveSpeed1);
		IfxGtm_PinMap_setAtomTout(coutx_Atom[i],IfxPort_OutputMode_pushPull, IfxPort_PadDriver_cmosAutomotiveSpeed1);
	}

	/* shadow transfer and channel enable */
	gtm->ATOM[0].AGC.OUTEN_CTRL.B.OUTEN_CTRL1 = 2;	// enable output
	gtm->ATOM[0].AGC.OUTEN_CTRL.B.OUTEN_CTRL2 = 2;
	gtm->ATOM[0].AGC.OUTEN_CTRL.B.OUTEN_CTRL3 = 2;
	gtm->ATOM[0].AGC.GLB_CTRL.B.UPEN_CTRL1 = 2;		// enable shadow transfer
	gtm->ATOM[0].AGC.GLB_CTRL.B.UPEN_CTRL2 = 2;
	gtm->ATOM[0].AGC.GLB_CTRL.B.UPEN_CTRL3 = 2;
	gtm->ATOM[0].AGC.ENDIS_CTRL.B.ENDIS_CTRL1 = 2;	// enable channel
	gtm->ATOM[0].AGC.ENDIS_CTRL.B.ENDIS_CTRL2 = 2;
	gtm->ATOM[0].AGC.ENDIS_CTRL.B.ENDIS_CTRL3 = 2;

	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL1 = 2;
	gtm->ATOM[0].AGC.GLB_CTRL.B.HOST_TRIG = 1;		// enable trigger, channel enable active
	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL1 = 1;

}

void Gtm_Dtm_init(Ifx_GTM *gtm)
{
	gtm->CDTM[0].DTM[4].CTRL.B.CLK_SEL = IfxGtm_Dtm_ClockSource_cmuClock1;
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.DT0_1 = IfxGtm_Dtm_DeadTimePath_enable;
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.DT1_1 = IfxGtm_Dtm_DeadTimePath_enable;
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.DT0_2 = IfxGtm_Dtm_DeadTimePath_enable;
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.DT1_2 = IfxGtm_Dtm_DeadTimePath_enable;
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.DT0_3 = IfxGtm_Dtm_DeadTimePath_enable;
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.DT1_3 = IfxGtm_Dtm_DeadTimePath_enable;

	gtm->CDTM[0].DTM[4].CH[1].DTV.B.RELFALL = 200;
	gtm->CDTM[0].DTM[4].CH[1].DTV.B.RELRISE = 200;
	gtm->CDTM[0].DTM[4].CH[2].DTV.B.RELFALL = 200;
	gtm->CDTM[0].DTM[4].CH[2].DTV.B.RELRISE = 200;
	gtm->CDTM[0].DTM[4].CH[3].DTV.B.RELFALL = 200;
	gtm->CDTM[0].DTM[4].CH[3].DTV.B.RELRISE = 200;

	/* The TOM output is the inverse level of SL,
	 * But the IH of the 9180 itself is reversed,
	 * So the IH output is the inverse SL level,
	 * and the GH of the 9180 output is the SL level
	 */
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.POL0_1 = 1;   /* DTM_OUT[x] inverse */
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.POL0_2 = 1;
	gtm->CDTM[0].DTM[4].CH_CTRL2.B.POL0_3 = 1;
}

void Gtm_Trigger_ADC(Ifx_GTM *gtm)
{
	/* Basic channel initialization */
	gtm->ATOM[0].CH7.CTRL.B.RST_CCU0 = IfxGtm_Atom_Ch_ResetEvent_onTrigger;
	gtm->ATOM[0].CH7.CTRL.B.MODE = IfxGtm_Atom_Mode_outputPwm;		/*  PWM  */
	gtm->ATOM[0].CH7.CTRL.B.UDMODE = 0;     /*  up mode */
	gtm->ATOM[0].CH7.CTRL.B.CLK_SRC_SR = IfxGtm_Cmu_Clk_0;
	gtm->ATOM[0].CH7.CTRL.B.SL = Ifx_ActiveState_low;
	gtm->ATOM[0].CH7.CTRL.B.TRIGOUT = IfxGtm_Atom_Ch_OutputTrigger_forward;

	/* Set initial duty and period value */
	gtm->ATOM[0].CH7.SR0.B.SR0 = (uint32)g_motorControl.pmsmFoc.Tpwm;
	gtm->ATOM[0].CH7.SR1.B.SR1 = (uint32)(g_motorControl.pmsmFoc.Tpwm*0.5F);
	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL7 = 2;
	gtm->ATOM[0].AGC.GLB_CTRL.B.HOST_TRIG = 1;
	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL7 = 1;

	gtm->ATOM[0].AGC.INT_TRIG.B.INT_TRIG7 = 2;

	/* shadow transfer and channel enable */
	gtm->ATOM[0].AGC.OUTEN_CTRL.B.OUTEN_CTRL7 = 2;	// enable output
	gtm->ATOM[0].AGC.GLB_CTRL.B.UPEN_CTRL7 = 2;		// enable shadow transfer
	gtm->ATOM[0].AGC.ENDIS_CTRL.B.ENDIS_CTRL7 = 2;	// enable channel

	/* Set a test pin */
	IfxGtm_PinMap_setAtomTout(adc_trig[0], IfxPort_OutputMode_pushPull, IfxPort_PadDriver_cmosAutomotiveSpeed1);

	PmsmFoc_Gtm_initTrigToEvadcVoltageSense_Atom();

	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL7 = 2;
	gtm->ATOM[0].AGC.GLB_CTRL.B.HOST_TRIG = 1;		// enable trigger, channel enable active
	gtm->ATOM[0].AGC.FUPD_CTRL.B.FUPD_CTRL7 = 1;
}

void Gtm_Tom1_ch12_tpic7218_WDIN_initTimer(void)
{
	/* TOM channel initialization */
	MODULE_GTM.TOM[1].CH12.CTRL.B.CLK_SRC_SR = 2; // select CMU_FXCLK2(2^8 divider)  as source clock
	MODULE_GTM.TOM[1].CH12.CTRL.B.TRIGOUT = 1;    // use compare match as TRIG_[x]
	MODULE_GTM.TOM[1].CH12.CTRL.B.SL = Ifx_ActiveState_high;  // passive level = high, notes: it is high by default

	/* Set initial duty and period value */
	MODULE_GTM.TOM[1].CH12.SR0.U = 25781;    //33ms      0.033/(1/(2.0E+8/256))
	MODULE_GTM.TOM[1].CH12.SR1.U = 9375;	 //12ms      0.012/(1/(2.0E+8/256))
	MODULE_GTM.TOM[1].TGC1_FUPD_CTRL.B.FUPD_CTRL4  = 2;  // enable force update
	MODULE_GTM.TOM[1].TGC1_GLB_CTRL.B.HOST_TRIG = 1;     // enable trigger, SR0->CM0, SR1->CM1
	MODULE_GTM.TOM[1].TGC1_FUPD_CTRL.B.FUPD_CTRL4  = 1;  // disable force update

	/* shadow transfer and channel enable */
	MODULE_GTM.TOM[1].TGC1_OUTEN_CTRL.B.OUTEN_CTRL4 = 2; // enable output
	MODULE_GTM.TOM[1].TGC1_GLB_CTRL.B.UPEN_CTRL4 = 2;    // enable shadow transfer
	MODULE_GTM.TOM[1].TGC1_ENDIS_CTRL.B.ENDIS_CTRL4 = 2; // enable channel

//	/* Configure interrupt */
//	MODULE_GTM.TOM[1].CH12.IRQ.MODE.B.IRQ_MODE = 2;    // pulse mode
//	MODULE_GTM.TOM[1].CH12.IRQ.EN.B.CCU0TC_IRQ_EN = 1; // enable period interrupt
//
//	{
//		volatile Ifx_SRC_SRCR *src;
//		src = IfxGtm_Tom_Ch_getSrcPointer(&MODULE_GTM, 1, 0);
//		IfxSrc_init(src, 0, ISR_PRIORITY_TIMER);
//		IfxSrc_enable(src);
//	}

	/* Set a test pin */
	IfxGtm_PinMap_setTomTout(&IfxGtm_TOM1_12_TOUT34_P33_12_OUT, IfxPort_OutputMode_pushPull, IfxPort_PadDriver_cmosAutomotiveSpeed1);

	/* Start timer */
	MODULE_GTM.TOM[1].TGC1_GLB_CTRL.B.HOST_TRIG = 1;     // enable trigger, channel enable active
}








/*
 * PmsmFoc_Interrupts.c
 *
 *  Created on: 2023楠烇拷閺堬拷閺冿拷
 *      Author: zhaopinyong
 */

#include "Interrupts.h"
#include "exhaust.h"

#include "MotorCanDebug.h"
 /*
  *  \brief Interrupt service units for GTM_TOM_CH0
  */
#if (ISR_PRIORITY_ATOM_TIMER > 0)
int iii = 0;
IFX_INTERRUPT(ISR_Atom_ch0Isr, 0, ISR_PRIORITY_ATOM_TIMER)
{
	iii++;
}
#endif

#if (ISR_PRIORITY_AURIX_EDSADC > 0)
IFX_INTERRUPT(Edsadc_Rdc, 0, ISR_PRIORITY_AURIX_EDSADC)
{
	tas2143_Handler(&g_motorControl.tas2143);
}
#endif

/*
 *  \brief Interrupt service units for ADC current measurements
 */
#if (INTERRUPT_PRIORITY_EVADC_CUR > 0)
int jjj = 0;
IFX_INTERRUPT(PmsmFoc_Evadc_PhaseCurSense_Isr, 0, INTERRUPT_PRIORITY_EVADC_CUR)
{
	jjj++;
	PmsmFoc_StateMacine_doControlLoop(&g_motorControl);
}
#endif //(INTERRUPT_PRIORITY_EVADC_CUR > 0)

/*
 *  \brief Interrupt service units for ADC current measurements
 */
#if (INTERRUPT_PRIORITY_EVADC_FPT183 > 0)
int rrr = 0;
IFX_INTERRUPT(PmsmFoc_Evadc_PFT183_Isr, 0, INTERRUPT_PRIORITY_EVADC_FPT183)
{
	rrr++;
	//    IfxPort_togglePin(&MODULE_P33, 0);

}
#endif //(INTERRUPT_PRIORITY_EVADC_FPT183 > 0)

/*
 *  \brief Interrupt service units for ADC current measurements
 */
#if (INTERRUPT_PRIORITY_EVADC_G1 > 0)
int zzz = 0;
IFX_INTERRUPT(PmsmFoc_Evadc_G1_Isr, 0, INTERRUPT_PRIORITY_EVADC_G1)
{
	zzz++;

	//    IfxPort_togglePin(&MODULE_P33, 0);

}
#endif //(INTERRUPT_PRIORITY_EVADC_G1 > 0)

/*
 *  \brief Interrupt service units for ADC current measurements
 */
#if (INTERRUPT_PRIORITY_EVADC_G8 > 0)
int ooo = 0;
IFX_INTERRUPT(PmsmFoc_Evadc_G8_Isr, 0, INTERRUPT_PRIORITY_EVADC_G8)
{
	ooo++;
	//    IfxPort_togglePin(&MODULE_P33, 0);

}
#endif //(INTERRUPT_PRIORITY_EVADC_G8 > 0)

/*
 *  \brief Interrupt service units for DTS finished temperature measurement
 */
#if (IFX_INTPRIO_DTS > 0)
IFX_INTERRUPT(dtsISR, 0, IFX_INTPRIO_DTS)
{
	DtsGet_Value(&MoParam.TemperaMCU);
}
#endif //(IFX_INTPRIO_DTS > 0)

/*
 *  \brief Interrupt service units for HAL3930 of TIM  finished temperature measurement
 */
#if (ISR_PRIORITY_TIM2_TPWM_CH5 > 0)
int bbb = 0;
IFX_INTERRUPT(hall3930Isr, 0, ISR_PRIORITY_TIM2_TPWM_CH5)
{
	bbb++;
}
#endif //(TIM_CONFIG_TPWM_HAL3930 > 0)

/*
 *  \brief Interrupt service units for HAL3930 of TIM  finished temperature measurement
 */
#if (ISR_PRIORITY_TIM2_TPWM_CH6 > 0)
int ccc = 0;
IFX_INTERRUPT(hall3930zIsr, 0, ISR_PRIORITY_TIM2_TPWM_CH6)
{
	ccc++;
}
#endif //(TIM_CONFIG_TPWM_HAL3930_Z > 0)

/*
 *  \brief Interrupt service units for HAL3930 of TIM  finished temperature measurement
 */
#if (ISR_PRIORITY_TIM1_TPWM_CH0 > 0)
int fff = 0;
IFX_INTERRUPT(wheelSpeed1Isr, 0, ISR_PRIORITY_TIM1_TPWM_CH0)
{
	fff++;
}
#endif //(ISR_PRIORITY_TIM1_TPWM_CH0 > 0)

#if (ISR_PRIORITY_CAN0_NODE0_RX > 0)
IFX_INTERRUPT(can0node0Isr, 0, ISR_PRIORITY_CAN0_NODE0_RX)
{
	can0node0IsrRxHandler();
}
#endif //(ISR_PRIORITY_CAN_RX > 0)

#if (ISR_PRIORITY_CAN0_NODE1_RX > 0)
IFX_INTERRUPT(can0node1Isr, 0, ISR_PRIORITY_CAN0_NODE1_RX)
{
	can0node1IsrRxHandler();
}
#endif //(ISR_PRIORITY_CAN_RX > 0)

#if (ISR_PRIORITY_CAN0_NODE0_BO > 0)
IFX_INTERRUPT(CAN0node0B0Isr, 0, ISR_PRIORITY_CAN0_NODE0_BO)
{
	CAN0node0_B0Handler();
}
#endif

#if (ISR_PRIORITY_QSPI1_ERR > 0)
IFX_INTERRUPT(QspiTlf35584Isr, 0, ISR_PRIORITY_QSPI1_ERR)
{
	IfxQspi_SpiMaster_isrError(&g_QspiCpu_35584.drivers.spiMaster);

	IfxQspi_clearAllEventFlags(&SPI_1_MODULE);
}
#endif

#if (ISR_PRIORITY_QSPI0_ERR > 0)
IFX_INTERRUPT(Qspi_Tpic7218_ErrIsr, 0, ISR_PRIORITY_QSPI0_ERR)
{
	IfxCpu_enableInterrupts();
	IfxQspi_SpiMaster_isrError(&g_QspiCpu_7218.drivers.spiMaster);
}
#endif //(ISR_PRIORITY_QSPI0_ERR > 0)

#if (ISR_PRIORITY_QSPI2_ERR > 0)
IFX_INTERRUPT(Qspi_Tle5012_ErrIsr, 0, ISR_PRIORITY_QSPI2_ERR)
{
	IfxCpu_enableInterrupts();
	IfxQspi_SpiMaster_isrError(&g_QspiCpu_5012.drivers.spiMaster);
}
#endif //(ISR_PRIORITY_QSPI2_ERR > 0)

#if (ISR_PRIORITY_QSPI2_PT > 0)
IFX_INTERRUPT(Qspi_Tle5012_ptIsr, 0, ISR_PRIORITY_QSPI2_PT)
{

}
#endif //(ISR_PRIORITY_QSPI2_PT > 0)

#if (ISR_PRIORITY_QSPI3_ERR > 0)
IFX_INTERRUPT(Qspi_Tle9180_ErrIsr, 0, ISR_PRIORITY_QSPI3_ERR)
{
	IfxCpu_enableInterrupts();
	IfxQspi_SpiMaster_isrError(&tle9180_spi.spiMaster);

}
#endif //(ISR_PRIORITY_QSPI3_ERR > 0)

#if (ISR_PRIORITY_GPT12_T2 > 0)
IFX_INTERRUPT(ISR_gpt12_t2_hander, 0, ISR_PRIORITY_GPT12_T2)
{
	IfxCpu_enableInterrupts();

	//	IfxPort_setPinState(LED2, IfxPort_State_toggled);

	TPIC7218_spi_interface_interrupt(g_QspiCpu_7218.pData, g_QspiCpu_7218.cs, g_QspiCpu_7218.enable);
	IfxGpt12_T2_setTimerValue(&MODULE_GPT120, GPT12_T2_TIMER);
}
#endif
#if (ISR_PRIORITY_GPT12_T3 > 0)
uint8 count = 0;

float EndWheelPressure[10] = { 0 };//轮端压力记录-250116
float MotorPressure[10] = { 0 };//主缸压力记录-250116
float motorPosition[10] = { 0 };//250116
uint8 countI = 0;//用于进行计数-250116
IFX_INTERRUPT(ISR_gpt12_t4_hander, 0, ISR_PRIORITY_GPT12_T3)
{
	//	if(countI < 10)
	//	{
	//		MotorPressure[countI] = g_motorControl.fptSense.curFPT183_ch2;
	//		EndWheelPressure[countI] = g_motorControl.fptSense.curFPT183_ch4;
	////		motorPosition[countI] = g_motorControl
	//		countI ++;
	//	}
	//	else
	//	{
	//		countI = 10;
	//	}

		/*SwitchSolenoid Valve Control*/
	switchValveSubroutineF();
	//	exhaustControlF();
	//	MotorTurnsPressureControlF();
	//	MotorResetF();

	//	solenoidPwmValueSwitchControlF();
	//	if (upperComputerDataS.PwmFrequencyFlag == 1)
	//	{
	//		solenoidPwmValueSwitchControlF(&upperComputerDataS);
	//	}
	IfxGpt12_T3_setTimerValue(&MODULE_GPT120, GPT12_T4_TIMER);

}
#endif
#if (ISR_PRIORITY_GPT12_T6 > 0)

extern void PmsmFoc_SpdControl(MotorControl* const motorCtrl);

IFX_INTERRUPT(ISR_gpt12_t6_hander, 0, ISR_PRIORITY_GPT12_T6)
{
	IfxCpu_enableInterrupts();
	CANFD_send_ID103();
	//	closeLoopPressureF();
		//Modified according to the received linear valve duty cycle
	//	dutyCycleValueConversionF();
	//	MotorBuildPressureJudgeStartF();
	//	FocMonitoring_iqCurrent(&g_motorControl);
	//	pedalBuildPressureSendToCan();
	//	UpperComputerCANFD_sendF();
	//	CANFD_send_ID102();
	//	exhaustControlF();
	if (g_motorControl.controlParameters.state == 1)
	{
		//		PmsmFoc_PressureControl(&g_motorControl);
		//		PmsmFoc_PositionControl(&g_motorControl);
		if (g_motorControl.pmsmFoc.speedControl.enabled == 1)
		{
			PmsmFoc_SpdControl(&g_motorControl);
			//		MTPA(&g_motorControl);
		}
		//
		//		g_motorControl.pmsmFoc.speedControl.refSpeedRPM=1000;
	}
    // 轮询发送，每1ms发一条，7ms完成一轮
//    MotorCanDebug_SendAll(&g_motorControl);
}
#endif

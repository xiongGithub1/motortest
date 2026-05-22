/*
 * Main_Init.c
 *
 *  Created on: 2023.11.22
 *      Author: zhaopinyong
 */

#include "DMA.h"
#include "Main_Init.h"
#include "Main_Program.h"
#include "McmCanFunctions.h"
#include "Monitoring_Main.h"
#include "PmsmFoc_Functions.h"
#include "Stm.h"
#include "PmsmFoc_Inverter.h"
#include "PmsmFoc_UserConfig.h"
#include "Core_Dts.h"
#include "Tmr.h"
#include "EDSADC.h"
#include "LED.h"
#include "Gtm_Init.h"
#include "Gtm_TimInit.h"
#include "tlf35584.h"
#include "TPIC7218.h"
#include "Gpt12.h"
#include "Evadc_Init.h"
#include "TAS2143.h"
#include "DFlash.h"
#include "PmsmFoc_VariablesInit.h"
#include "EDSADC.h"
#include "Var_Init.h"
#include "DMU.h"
#include "UART.h"
#include "LinerSolenoidControl.h"
#include "switchValve.h"
#include "MotorCanDebug.h"
App_Cpu0 g_AppCpu0;
IFX_ALIGN(4)IfxCpu_syncEvent g_cpuSyncEvent = 0;

MotorControl g_motorControl; /* Motor control structure                */

void MainInit(void)
{
	IfxCpu_enableInterrupts();

	/* !!WATCHDOG0 AND SAFETY WATCHDOG ARE DISABLED HERE!!
	 * Enable the watchdogs and service them periodically if it is required
	 */
	IfxScuWdt_disableCpuWatchdog(IfxScuWdt_getCpuWatchdogPassword());
	IfxScuWdt_disableSafetyWatchdog(IfxScuWdt_getSafetyWatchdogPassword());

	IfxCpu_enableSegmentSpecificDataAccessCacheability(0x1BC0, TRUE);
	IfxCpu_enableSegmentSpecificInstructionAccessCacheability(0x1BC0, TRUE);

	/* Wait for CPU sync event */
	IfxCpu_emitEvent(&g_cpuSyncEvent);
	IfxCpu_waitEvent(&g_cpuSyncEvent, 1);

	/* Initialise the application state */
	g_AppCpu0.info.pllFreq = IfxScuCcu_getPllFrequency();						//300Mhz
	g_AppCpu0.info.cpuFreq = IfxScuCcu_getCpuFrequency(IfxCpu_getCoreIndex());	//300Mhz
	g_AppCpu0.info.sysFreq = IfxScuCcu_getSpbFrequency();						//100Mhz
	g_AppCpu0.info.stmFreq = IfxStm_getFrequency(&MODULE_STM0);					//100Mhz
	g_AppCpu0.info.gtmFreq = IfxGtm_getSysClkFrequency();						//200Mhz

	/* MCU monitor part initialization, for functional safety */
	MoniHardware_init();
	/* Initialize the system running variable */
	RunParameter_init();
	/* MCU peripherals init */
	Peripherals_init();
	App_MotorCanDebugInit();
	/* Other peripheral chip initialization  */
	if (OtherChips_init())
	{
		g_motorControl.controlParameters.state = StateMachine_enableInverter;
	}
	else
	{
		g_motorControl.controlParameters.state = StateMachine_motorIdle;
	}
}

void RunParameter_init(void)
{
	/* Motor operation parameter initialization  */
	PmsmFoc_initControlVariables(&g_motorControl);

	/* Other peration parameter initialization  */
	Var_Init();
}

void Peripherals_init(void)
{
	IfxCpu_disableInterrupts();

	/* Optimize flash access time  */
	DMU_TIME_Init();

	/* Initialize STM Driver */
	IfxStm_init();

	/* Initialize tpic7218 nRST port and output low level, see TPIC7218.h */
//    tpic7218_nRSTinit();
	/* Initialize time constants for Time functions, see Stm.c */
	initTime();
	/* Initialize TMR-STM counter Driver */
	TMR_init();
	/* Initialize MCMCAN Driver */
	initMcmcan();
	/* Initialize SPI interfaces */
	PmsmFoc_Qspi_initQspi();
	/* TAS2143 Driver  */
	EDSADC_init();
	/* Initialize GTM Driver */
	PmsmFoc_Gtm_initGtm();
	/* tpic7218 watch dog input */
	Gtm_Tom1_ch12_tpic7218_WDIN_initTimer();
	/* Initialize EVADC Driver */
	PmsmFoc_EvadcInitEvadc(&g_motorControl);
	/* Initialize LED Port Driver */
	led_init();
	Gpt12_T2_init();
	Gpt12_T6_init();

	DMA_TIMinit();
	initGpt12_T4_Timer();
	/* initialize tpic7218 register */
	tpic7218_RegisterInitF(0);
	tpic7218_RegisterInitF(1);
	/* initialize Solenoid */
	Tpic7218_LinerSolenoidInitF();
	initSwitchValveF();
	/*initialize sent*/
	motorPressureSensorSentBasic_init();

	displacementPressureSensorSentBasic_init();

	asclin_uart_init();
//    DMA_ASC_USART_init();

	IfxCpu_enableInterrupts();
}

boolean OtherChips_init(void)
{
	boolean result = FALSE;

	IfxCpu_disableInterrupts();

	/* Initialize TLF35584, this requires connected SPI module initialized before */
	tlf35584_init();

	/* Initialize TLE9180, this requires connected SPI module initialized before */
	{
		PmsmFoc_Tle9180_Init();
		/* tle9180 Hardware initialization failed */
		ErrFlag.tle9180Fault = (ifxTLE9180.errorConfigFlag != FALSE) ? TRUE : FALSE;
		if (ErrFlag.tle9180Fault == TRUE) return result;
	}

	/* initial the current sense variable values */
	PmsmFoc_PhaseCurrentSense_init(&g_motorControl.phaseCurrentSense);

	TAS2143_init(&g_motorControl.tas2143);

	/* tle5012 initial  */
	{
		tle5012b_read_all();
		tle5012b_ChangeAngleDirection(0);

		/*  Read the DFlash to identify if the Angle is aligned to zero   */
		DFlashReadData(0, &g_motorControl);

		if ((g_motorControl.dflash.ReadData[0][0] & 0xffff) == 0x5a5a)
		{
			g_motorControl.controlParameters.RotorZeroPositionInitialized = 1;
			g_motorControl.tle5012.ANG_BASE = (uint16) g_motorControl.dflash.ReadData[0][1] + (g_motorControl.pmsmFoc.angle.electricalAngleStartDiff << 4);

			/*  Set the angular offset base for TLE5012 after the zero position   */
			tle5012b_write_fast(MOD_3, g_motorControl.tle5012.ANG_BASE);
			delay_us(150);
		}
		else
		{
			g_motorControl.controlParameters.RotorZeroPositionInitialized = 0;
			g_motorControl.tle5012.ANG_BASE = 0;
		}
	}

	IfxCpu_enableInterrupts();

	return TRUE;
}


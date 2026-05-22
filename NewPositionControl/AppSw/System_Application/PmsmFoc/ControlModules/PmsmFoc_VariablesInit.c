/*
 * PmsmFoc_VariablesInit.c
 *
 *  Created on: 2023.11.23
 *      Author: zhaopinyong
 */


#include "PmsmFoc_Functions.h"
#include "Bsp.h"
#include "IfxCpu.h"
#include "PmsmFoc_Inverter.h"
#include "MotorControl.h"
#include "Tables.h"
#include "tle5012b.h"
#include "DFlash.h"
#include "Filter.h"
#include "TAS2143.h"
#include "PmsmFoc_HFI_Sin.h"
#include "PmsmFoc_HFI_Pulse.h"
#include "PmsmFoc_FluxWeakening.h"


void CurrentPi_D_init(MotorControl* const motorCtrl)
{
	/* Current PI parameters object initialization */
	CurrentPIDDef pi;

	pi.DisTimer = 0.0001f;
	pi.P_Gain = motorCtrl->motor.w_i_dq * motorCtrl->motor.lm;   	/* *Ls */
	pi.I_Gain = motorCtrl->motor.w_i_dq * motorCtrl->motor.rs;		/* *Rs */
	pi.D_Gain = 0.0F;
	pi.B_Gain = 0.015F;
	pi.I_Sum = 0.0F;
	pi.Error = 0.0F;
	pi.v1 = 0.0F;
	pi.ui = 0.0F;
	pi.i1 = 0.0F;
	pi.w1 = 0.0F;
	pi.Min_output = -7.97F * 0.85F;			/* 7.51 is (sqrt(3)/3)*Udc with 13vUdc */
//	pi.Min_output = -6.92F;			/* 7.51 is (sqrt(3)/3)*Udc with 13vUdc */
	pi.Max_output = 7.97F * 0.85F;
//	pi.Max_output = 6.92F ;
	motorCtrl->pmsmFoc.piId = pi;
}

void CurrentPi_Q_init(MotorControl* const motorCtrl)
{
	/* Current PI parameters object initialization */
	CurrentPIDDef pi;

	pi.DisTimer = 0.0001f;
	pi.P_Gain = motorCtrl->motor.w_i_dq * motorCtrl->motor.lm;   	/* *Ls */
	pi.I_Gain = motorCtrl->motor.w_i_dq * motorCtrl->motor.rs;		/* *Rs */
	pi.D_Gain = 0.0F;
	pi.B_Gain = 0.015F;
	pi.I_Sum = 0.0F;
	pi.v1 = 0.0F;
	pi.ui = 0.0F;
	pi.i1 = 0.0F;
	pi.w1 = 0.0F;
	pi.Min_output = -7.97F * 0.85F;
//	pi.Min_output = -6.92F ;
	pi.Max_output = 7.97F * 0.85F;
//	pi.Max_output = 6.92F ;
	motorCtrl->pmsmFoc.piIq = pi;
}

void SpeedPi_init(PmsmFoc* pmsmFoc)
{
	/* Speed PI parameters object initialization */
	SpeedPIDDef pi;

	pi.DisTimer = 0.001f;
	pi.P_Gain = 0.05;//motorCtrl->motor.ls * motorCtrl->motor.w_speed;  /* *Ls */
	pi.I_Gain = 50;//motorCtrl->motor.rs/motorCtrl->motor.ls;  /*  r/l  */
	pi.D_Gain = 0.0F;
	pi.B_Gain = 0.015F;
	pi.I_Sum = 0.0F;
	pi.v1 = 0.0F;
	pi.ui = 0.0F;
	pi.i1 = 0.0F;
	pi.w1 = 0.0F;
	pi.Min_output = -60.0F;
	pi.Max_output = 60.0F;
	pmsmFoc->piSpeed = pi;
}

void PositionPi_init(PmsmFoc* pmsmFoc)
{
	/* Position PI parameters object initialization */

	PositionPIDDef pi;

	pi.DisTimer = 0.001f;
	pi.P_Gain = 0.03;
	pi.I_Gain = 1;
	pi.D_Gain = 0.0F;
	pi.B_Gain = 0;
	pi.I_Sum = 0.0F;
	pi.v1 = 0.0F;
	pi.ui = 0.0F;
	pi.i1 = 0.0F;
	pi.w1 = 0.0F;
	pi.Min_output = -2800.0F;
	pi.Max_output = 2800.0F;
	pmsmFoc->piPosition = pi;
}

void PressurePi_init(PmsmFoc* pmsmFoc)
{
	/* Position PI parameters object initialization */

	PressurePIDDef pi;
	pi.DisTimer = 0.001f;	/* 1ms  */
	pi.Max_output = 60.0f;	/* Maximum current for pressure control output (60A???????) */
	pi.Min_output = -60.0f;
	pi.P_Gain = 20;
	pi.I_Gain = 50;
	pi.D_Gain = 0.0F;
	pi.B_Gain = 0;
	pi.I_Sum = 0.0F;
	pi.v1 = 0.0F;
	pi.ui = 0.0F;
	pi.i1 = 0.0F;
	pi.w1 = 0.0F;
	pi.Min_output = -8912 * 170;
	pi.Max_output = 8912 * 170;	/* turns 70 with 8192*/
	pmsmFoc->piPressure = pi;
}

void motorParameter_init(MotorParameters* motor)
{
	/* Motor parameters object initialization */
	MotorParameters m;
//	m.rs = 0.08f;			 	/* Line resistance */
//	m.lm = 0.000125489f;	 	/* Line inductance */
	m.rs =0.066f;
	m.lm =0.00006723f;

	m.polePairs = 5;
	m.w_i_dq = 1256.63704f;		/* 2pi*f   f=200Hz*/
	m.w_speed = 628;			/* 2pi*f   f=100Hz*/
//	m.Ld=0.00004235;
//	m.Lq=0.00004627;
//	m.psiM=0.018;
	m.psiM=0.004934;
	*motor = m;


//	/* Motor parameters object initialization */
//	MotorParameters m;
//	m.rs = 0.0145f;				/* Line resistance  14.50.825 m */
//	m.lm = 0.0000686f;			/* Line inductance  68.66.8 H*/
//	m.jm = 4.95e-5;				/* Total mechanical inertia in kg.m^2 */
//	m.tc = 3.25;				/* Torque  */
//	m.ke = 3.33;				/* Back EMF constant in V/krpm  */
//	m.psiM = 0.018359f;			/* Permanent magnet flux linkage in Wb  */
//	m.polePairs = 4;
//	m.w_i_dq = 5026.54816f;		/* 2pi*f   f=800Hz*/
//	m.w_speed = 628;			/* 2pi*f   f=100Hz*/
//	*motor = m;
}

void tas2143Variable_init(TAS2143* tas2143)
{
	G_Rdc_Config.tracker.userTs = 0.0001f;
	G_Rdc_Config.tracker.kp = 450251.59;
	G_Rdc_Config.tracker.ki = 268.50909e+6;
	G_Rdc_Config.tracker.kd = 2736.6667;
	G_Rdc_Config.tracker.resolution = 8192;
	G_Rdc_Config.tracker.offset = 0;
	G_Rdc_Config.tracker.speedLpfFc = 50;
	G_Rdc_Config.tracker.inputLpfFc = 0;
	G_Rdc_Config.tracker.reversed = 0;
	G_Rdc_Config.tracker.errorThreshold = 10;
	G_Rdc_Config.tracker.sqrAmplMax = 8250 * 8250 *2;
	G_Rdc_Config.tracker.sqrAmplMin = 8150 * 8150 *2;
	G_Rdc_Config.tracker.periodPerRotation = 5;

	tas2143->angleHandle.angleDiff = 0;
	tas2143->angleHandle.angleErr = 0;
	tas2143->angleHandle.angleIntegral = 0;
	tas2143->angleHandle.angleOld = 0;
	tas2143->angleHandle.angleTas2143 = 0;
	tas2143->angleHandle.count = 0;
	tas2143->angleHandle.countFlag = 0;
	tas2143->mechanicalZeroFlag = 0;
	tas2143->angleCorrection = 0;
}

void PressureVariable_init(Fpt183* fpt183)
{
	fpt183->RefOil_pressure = 0;
}

void TLE5012RunVariable_init(MotorControl* motorCtrl)
{
	motorCtrl->tle5012.DisTimer = 0.0001f;

	if(motorCtrl->motor.polePairs != 0)
	{
		motorCtrl->tle5012.polePairs = motorCtrl->motor.polePairs;
	}
	else
	{
		motorCtrl->tle5012.polePairs = 5;
	}
}

void PmsmFocVariable_init(MotorControl* motorCtrl)
{
	motorCtrl->pmsmFoc.vdcMax = 18.0;

	motorCtrl->pmsmFoc.tle9183_gain = USER_INVERTER_PHASECURSENSE_I_GAIN;
	motorCtrl->pmsmFoc.vdc = 12.0f;
	motorCtrl->pmsmFoc.Tpwm = 20000.0f;
	if(motorCtrl->pmsmFoc.piIq.DisTimer != 0)
	{
		motorCtrl->pmsmFoc.DisTimer = motorCtrl->pmsmFoc.piIq.DisTimer;
	}
	else
	{
		motorCtrl->pmsmFoc.DisTimer = 0.0001f;
	}

	motorCtrl->pmsmFoc.DisTimer = motorCtrl->pmsmFoc.piIq.DisTimer;

	motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimes = 0.99;	/* 99% */
	motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMax = (uint32)(motorCtrl->pmsmFoc.Tpwm * 0.5F * motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimes);
	motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMin = (uint32)(motorCtrl->pmsmFoc.Tpwm * 0.5F * (1-motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimes));

	motorCtrl->pmsmFoc.speedControl.measSpeedRPM = 0;
	motorCtrl->pmsmFoc.speedControl.refSpeedRPM = 0;
	motorCtrl->pmsmFoc.speedControl.enabled = 0;
	motorCtrl->pmsmFoc.speedControl.RefIq = 0;

	motorCtrl->pmsmFoc.positionControl.enabled = 0;
	motorCtrl->pmsmFoc.positionControl.ref_Turns = 0;

	motorCtrl->pmsmFoc.angle.electricalAngleNeed = 0;
	motorCtrl->pmsmFoc.angle.electricalAngleOld = 0;
	motorCtrl->pmsmFoc.angle.electricalAngleIntergral = 0;
	motorCtrl->pmsmFoc.angle.electricalAngleStartDiff = 0;
}

void PmsmFocControlParameter_init(MotorControl* motorCtrl)
{
	/* Control parameters object initialization */
	motorCtrl->controlParameters.RotorZeroDelayLoop = 30000;				/* start to location after delay up 1s */
	motorCtrl->controlParameters.RotorZeroPositionInitialized = 0;			/* The motor has no zero calibration  */
	motorCtrl->controlParameters.state = StateMachine_motorIdle;			/* Motor is running in idle state */
	motorCtrl->controlParameters.HFI_EnFlag = 0;							/* HFI enabled for TAS2143 initial position detection */
}

void PmsmFocMonitoring_init(PmsmFoc* pmsmFoc)
{
	pmsmFoc->focMonitor.idqMax.imag = 55.0;
	pmsmFoc->focMonitor.idqMaxIntergral.imag = 1000;
	pmsmFoc->focMonitor.idqIntergral.imag = 0;
	pmsmFoc->focMonitor.falutCount = 3;
}

/*
 ** ============================================================================
 ** @Function
 ** @Description
 ** @Parameters
 ** @Returns
 ** @Date
 ** ============================================================================
 */
void PmsmFoc_initControlVariables(MotorControl* const motorCtrl)
{
	/* Motor parameters object initialization */
	motorParameter_init(&motorCtrl->motor);

	/* PI parameters object initialization */
	CurrentPi_D_init(motorCtrl);
	CurrentPi_Q_init(motorCtrl);
	SpeedPi_init(&motorCtrl->pmsmFoc);
	PositionPi_init(&motorCtrl->pmsmFoc);
	PressurePi_init(&motorCtrl->pmsmFoc);

	/* TLE5012 run variable object initialization */
	TLE5012RunVariable_init(motorCtrl);

	/* Foc run variable object initialization */
	PmsmFocVariable_init(motorCtrl);

	/* HFI run variable object initialization */
	HFI_Init(&HFI_Square_Sin);
	HFI_PulseInit(&HFI_Pulse);

	/* Foc monitoring variable object initialization */
	PmsmFocMonitoring_init(&motorCtrl->pmsmFoc);

	/* tas2143 parameters object initialization */
	PmsmFocControlParameter_init(motorCtrl);

	/* Pressure parameters object initialization */
	PressureVariable_init(&motorCtrl->fpt183);

	/* tas2143 parameters object initialization */
	tas2143Variable_init(&motorCtrl->tas2143);
	
	/* Flux Weakening control initialization */
	/* Vdc=13.8V, Is_max=60A (?????????), Id_min=-60A */
	PmsmFoc_FluxWeakeningInit(&motorCtrl->fwControl, 13.8f, 60.0f, -60.0f);
}

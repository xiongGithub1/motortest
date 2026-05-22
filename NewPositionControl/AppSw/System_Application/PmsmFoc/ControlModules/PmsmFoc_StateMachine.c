/*
 * PmsmFoc_StateMachine.c
 *
 *  Created on: 2023617
 *      Author: zhaopinyong
 */


#include "PmsmFoc_StateMachine.h"
#include "Configuration.h"
#include "Tle5012b.h"
#include "DFlash.h"
#include "math.h"
#include "TAS2143.h"
#include "display.h"
#include "Stm.h"
#include "Main_Program.h"
#include "PmsmFoc_VoltageReconstruction.h"
#include "PmsmFoc_HFI_Sin.h"
#include "PmsmFoc_HFI_Pulse.h"

int d_test = 0;
int ange=0;

IFX_INLINE void tle5012_calibration(MotorControl* const motorCtrl)
{
	static uint32 timer100us = 0;
	static uint8 error = 0, count = 0;
	if(motorCtrl->controlParameters.RotorZeroPositionInitialized == 0)
	{
		motorCtrl->pmsmFoc.idqRef.real = 10.0f;
		motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
		motorCtrl->pmsmFoc.angle.electricalAngle = 0.0f;
		PmsmFoc_tuneCurrentRegulator(motorCtrl);

		timer100us++;
		if(timer100us > motorCtrl->controlParameters.RotorZeroDelayLoop)
		{
			if((motorCtrl->tle5012.Angle<7.0f) || (motorCtrl->tle5012.Angle>8186.0f))
			{
				count++;
				if(count>2)
				{
					motorCtrl->controlParameters.RotorZeroPositionInitialized = 1;

					/* Set the identifier after the location is successful */
					g_motorControl.dflash.WriteData[0][0]= 0x5a5a;
					g_motorControl.dflash.WriteData[0][1]= (uint32)g_motorControl.tle5012.ANG_BASE;
					DFlashWriteData(0, &g_motorControl);
				}
			}
			else
			{
				count = 0;

				tle5012b_ChangeAngleBasic(tle5012b_read_fast(AVAL));
				error++;
				if(error>100)
				{
					error=0;
					motorCtrl->controlParameters.state = StateMachine_motorFaulit;
				}
			}
		}
	}
	if(motorCtrl->controlParameters.RotorZeroPositionInitialized == 1)
	{
		count = 0; error = 0; timer100us = 0;
		motorCtrl->controlParameters.state = StateMachine_motorStop;	/* to motor stop mode  */
	}
}

IFX_INLINE void tas2143_calibration_HF(MotorControl* const motorCtrl)
{
	HFI_Pulse_D_directiont(motorCtrl);
}


IFX_INLINE void tas2143_calibration(MotorControl* const motorCtrl)
{
	static sint16 angle = 4096, count = 0;

	PmsmFoc_tuneCurrentRegulator(motorCtrl);
	if(angle > 0)
	{
		static int a=0;

		if(a++>1)
		{
			a=0;
			angle--;
		}
		if(motorCtrl->pmsmFoc.idqRef.real<30.0)motorCtrl->pmsmFoc.idqRef.real+=0.1;
		motorCtrl->pmsmFoc.angle.electricalAngle = angle;
	}
	else
	{
		if(count < 1000)
		{
			count++;
		}
		else
		{
			motorCtrl->tas2143.angleCorrection = -motorCtrl->tas2143.angleTrk.angleEst;
			motorCtrl->tas2143.angleHandle.count = 0;
			motorCtrl->tas2143.angleHandle.angleIntegral = 40960 ; /* 40960 is zero reference point */
			motorCtrl->tas2143.mechanicalZeroFlag = 1;
			motorCtrl->controlParameters.state = StateMachine_motorStop;	/* to motor stop mode  */
		}
	}
}



IFX_INLINE void tas2143_compensation(TAS2143* tas2143)
{
	if(tas2143->mechanicalZeroFlag == 1)
	{
		sint32 error;
		tas2143->angleHandle.angleTas2143 =tas2143->angleTrk.base.rawPosition;
		tas2143->angleHandle.angleErr = tas2143->angleHandle.angleTas2143 - tas2143->angleHandle.angleOld;
		error = tas2143->angleHandle.angleErr;
		if(error>4096)
		{
			tas2143->angleHandle.angleDiff = error-8192;
			tas2143->angleHandle.count--;
		}
		else if(error<-4096)
		{
			tas2143->angleHandle.angleDiff = 8192+error;
			tas2143->angleHandle.count++;
		}
		else
		{
			tas2143->angleHandle.angleDiff = error;
		}
		tas2143->angleHandle.angleIntegral += tas2143->angleHandle.angleDiff; /* angle integral */
		tas2143->angleHandle.angleIntegral1 += tas2143->angleHandle.angleDiff; /* angle integral for position using*/

		/*
		 * 1, The integration continues to 5 sensor electronic cycles after which the reference value 40960 is assigned
		 * 2, Initial Angle = reference value + current integral value
		 */
		if(tas2143->angleHandle.countFlag == 0)
		{
			/*   */
			if(tas2143->angleHandle.angleIntegral<14000 && tas2143->angleHandle.angleIntegral>10000)
			{
				tas2143->angleHandle.count = -3;
			}
			else if(tas2143->angleHandle.angleIntegral<71000 && tas2143->angleHandle.angleIntegral>69000)
			{
				tas2143->angleHandle.count = 3;
			}

			if(((Ifx__abs_stdreal(tas2143->angleHandle.count) % 5) == 0) && (tas2143->angleHandle.count != 0))
			{
				tas2143->angleHandle.count = 0;
				tas2143->angleHandle.countFlag = 1;
				float32 IntegralTemp = tas2143->angleHandle.angleIntegral % 8192;
				tas2143->angleHandle.angleIntegral = IntegralTemp + 40960;   /* 8192*5 */
			}
		}
		if(tas2143->angleHandle.count != 0)
		{
			tas2143->angleHandle.countFlag = 0;
		}

		if(tas2143->angleHandle.angleIntegral<0.0)tas2143->angleHandle.angleIntegral=0.0;

		/*
		 * The sensor 5-pair stage is mapped to the motor 4-pair stage
		 */
		tas2143->angleHandle.angleOut = ((sint32)((float)tas2143->angleHandle.angleIntegral * 0.8f)) % 8192;

		/*
		 * Gets the last Angle value
		 */
		tas2143->angleHandle.angleOld = tas2143->angleHandle.angleTas2143;
	}
}

extern void PmsmNumberOfTurnsControl(MotorControl* const motorCtrl);
uint8 OPEN_LOOP_ANGLE_STEP=2;
void PmsmFoc_StateMacine_doControlLoop(MotorControl* const motorCtrl)
{
	/* Record the time of each call of the motor   */
    DetaTime.MotorCallTime.time1 = Stm_GetSystemClock();
    DetaTime.MotorCallTime.detatime = DetaTime.MotorCallTime.time1 - DetaTime.MotorCallTime.time2;
    DetaTime.MotorCallTime.time2 = DetaTime.MotorCallTime.time1;

	/*  get angle from 5012, with SPI 8Mbits duration 5us */
#if(POSITION_SENSOR_TYPE == TAS2XXX)
	#if(TLE5012_REF_TEST == 1)
		tle5012b_read_angle(&motorCtrl->tle5012);
	#endif
#endif

#if(POSITION_SENSOR_TYPE == TLE5012B)

	tle5012b_read_angle(&motorCtrl->tle5012);
	motorCtrl->pmsmFoc.angle.electricalAngleSpeed = motorCtrl->tle5012.AngleSpeed;

#elif (POSITION_SENSOR_TYPE == TAS2XXX)

	TAS2143_update(&motorCtrl->tas2143);
	if(motorCtrl->tas2143.mechanicalZeroFlag == 1)
		tas2143_compensation(&motorCtrl->tas2143);
#elif (POSITION_SENSOR_TYPE == HFI)
	#if(TLE5012_REF_TEST == 1)
		tle5012b_read_angle(&motorCtrl->tle5012);
	#endif
	#if(TAS2XXX_REF_TEST == 1)
		TAS2143_update(&motorCtrl->tas2143);
		tas2143_compensation(&motorCtrl->tas2143);
	#endif
#endif

	static int count = 0;	/* Run the DSADC a few times to get the correct sin and cos values  */
	count++;

	if(count>20)	/* enter loop */
	{
		count--;

		/*  One FOC loop takes 4us  */
		switch (motorCtrl->controlParameters.state)
		{
		case StateMachine_calibration:
	#if(POSITION_SENSOR_TYPE == TLE5012B)

			tle5012_calibration(motorCtrl);

	#elif (POSITION_SENSOR_TYPE == TAS2XXX)
		#if(HF_EN == 0)
			tas2143_calibration(motorCtrl);
		#else
			tas2143_calibration_HF(motorCtrl);
		#endif
	#elif (POSITION_SENSOR_TYPE == HFI)
			HFI_Pulse_D_directiont(motorCtrl);

			if(HFI_Pulse.d_direction_step == 4)
			{
//				motorCtrl->controlParameters.state = StateMachine_focClosedLoop;
			}
	#endif
			break;
		case StateMachine_focClosedLoop:
			if(motorCtrl->controlParameters.RotorZeroPositionInitialized == 1)
			{
	#if(POSITION_SENSOR_TYPE == TLE5012B)
				motorCtrl->pmsmFoc.angle.electricalAngle = (sint16) motorCtrl->tle5012.Angle;
				
				PmsmFoc_tuneCurrentRegulator(motorCtrl);
	#elif (POSITION_SENSOR_TYPE == TAS2XXX)
				motorCtrl->pmsmFoc.angle.electricalAngle = (sint16)motorCtrl->tas2143.angleHandle.angleOut;
				PmsmFoc_tuneCurrentRegulator(motorCtrl);
	#elif (POSITION_SENSOR_TYPE == HFI)
				motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse.rawPosition;
				PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
	#endif

			}
			break;
		case StateMachine_tuneCurrentRegulators:

			if(motorCtrl->controlParameters.RotorZeroPositionInitialized == 1)
			{
//				motorCtrl->pmsmFoc.idqRef.real = 0.0f;
//				motorCtrl->pmsmFoc.idqRef.imag = 5.0f;

	#if(POSITION_SENSOR_TYPE == TLE5012B)

				motorCtrl->pmsmFoc.angle.electricalAngle = (sint16)motorCtrl->tle5012.Angle;
				PmsmFoc_tuneCurrentRegulator(motorCtrl);

	#elif (POSITION_SENSOR_TYPE == TAS2XXX)
				motorCtrl->pmsmFoc.angle.electricalAngle = (sint16)motorCtrl->tas2143.angleHandle.angleOut;
				PmsmFoc_tuneCurrentRegulator(motorCtrl);

	#elif (POSITION_SENSOR_TYPE == HFI)
				motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse.rawPosition;
				PmsmFoc_tuneCurrentRegulator(motorCtrl);

	#endif
			}

			break;
		case StateMachine_prePositioning:
			motorCtrl->pmsmFoc.idqRef.real = 0.0f;
			motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
	#if(POSITION_SENSOR_TYPE == TLE5012B)
			g_motorControl.dflash.WriteData[0][0]= 0;
			g_motorControl.dflash.WriteData[0][1]= 0;
			DFlashWriteData(0, &g_motorControl);		/*  Clear point calibration flag bit */
			motorCtrl->controlParameters.RotorZeroPositionInitialized = 0;
			motorCtrl->controlParameters.state = StateMachine_calibration;
	#elif (POSITION_SENSOR_TYPE == TAS2XXX)
			motorCtrl->controlParameters.state = StateMachine_calibration;
	#endif
			break;
		case StateMachine_motorStop:

			motorCtrl->pmsmFoc.idqRef.real = 0.0f;
			motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
			PmsmFoc_tuneCurrentRegulator(motorCtrl);

//			motorCtrl->controlParameters.state = 1;

//			motorCtrl->controlParameters.state = StateMachine_vfOpenLoop;

//			motorCtrl->pmsmFoc.speedControl.refSpeedRPM = 5000;

			break;
		case StateMachine_motorIdle:
			/*
			 * If entered idle after initialization, is TLE9180 initialization error,
			 * please check the corresponding ErrFlag.Tle9180Fault == TRUE and
			 * ifxTLE9180.errorConfigFlag fault information
			 */
			motorCtrl->pmsmFoc.idqRef.real = 0.0f;
			motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
			IfxTLE9180_deactivateEnable(&ifxTLE9180);		/*  tle9180 disable output  */

			break;
		case StateMachine_vfOpenLoop:
		{
			/* ??????????????????? 1~200? */


			if(d_test == 0)
			{
				motorCtrl->pmsmFoc.angle.electricalAngle += OPEN_LOOP_ANGLE_STEP;
				if(motorCtrl->pmsmFoc.angle.electricalAngle >= 8192)
					motorCtrl->pmsmFoc.angle.electricalAngle -= 8192;
			}
			else
			{
				motorCtrl->pmsmFoc.angle.electricalAngle -= OPEN_LOOP_ANGLE_STEP;
				if(motorCtrl->pmsmFoc.angle.electricalAngle < 0)
					motorCtrl->pmsmFoc.angle.electricalAngle += 8192;
			}
			PmsmFoc_tuneCurrentRegulator(motorCtrl);
		}
			break;
		case StateMachine_enableInverter:

			motorCtrl->pmsmFoc.idqRef.real = 0.0f;
			motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
			IfxTLE9180_activateEnable(&ifxTLE9180);		/*  tle9180 enable output  */
			motorCtrl->controlParameters.state = StateMachine_calibration;

	//		motorCtrl->controlParameters.state = StateMachine_vfOpenLoop;

			break;
		case StateMachine_motorFaulit:

			motorCtrl->pmsmFoc.idqRef.real = 0.0f;
			motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
			PmsmFoc_tuneCurrentRegulator(motorCtrl);
			break;
		case StateMachine_test:
			PmsmFoc_tuneCurrentRegulator(motorCtrl);
			break;
		default:
			break;
		}

//		CANFD_send_ID102();

//		UART_send_matlab();
	}
}

void Current_loop_bandwidth_test(MotorControl* const motorCtrl)
{
	float amp=5;
	float fre = 200;
	float hfi_sin;
	float temp1,temp2;
	static int hfi_cnt=0;
	motorCtrl->pmsmFoc.angle.electricalAngle = 0;

	if(hfi_cnt >= fre)  //50Hz
	{
		hfi_cnt = 0;
	}
	temp1 = (float)hfi_cnt;
	temp2 = fre;
	hfi_sin = amp * sin((temp1/temp2)*M_TWOPI);
	motorCtrl->pmsmFoc.idqRef.real = hfi_sin;
	hfi_cnt++;
}

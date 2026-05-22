/*
 * PmsmFoc_HFI_Pulse.c
 *
 *  Created on: 2024.2.22
 *      Author: zhaopinyong
 */

#include "PmsmFoc_HFI_Pulse.h"
#include "PmsmFoc_HFI_Sin.h"
#include "Main_Program.h"
#include "PmsmFoc_Functions.h"


HFI_PULSE_DEF HFI_Pulse;
PLL pll;

float abc = 0;
int abcEn = 0;
#define PLL_Gain  20*2*M_PI

void HF_inject_Pulse(PmsmFoc* const foc, HFI_PULSE_DEF* HFI_Pulse)
{
	static float a, b;

	HFI_Pulse->idq = foc->idqMeas;

	if(HFI_Pulse->count == 0)HFI_Pulse->injSIGN = 0;
	else if(HFI_Pulse->count == 1)HFI_Pulse->injSIGN = 1;
	else if(HFI_Pulse->count == 2)
	{
		HFI_Pulse->injSIGN = -1;
		a = HFI_Pulse->idq.imag;
		b = HFI_Pulse->idq.real;

		HFI_Pulse->point1 = HFI_Pulse->idq.real;
		HFI_Pulse->point3 = HFI_Pulse->idq.imag;
	}
	else if(HFI_Pulse->count == 3)
	{
		HFI_Pulse->injSIGN = 0;
		HFI_Pulse->idqDiff.imag = HFI_Pulse->idq.imag - a;
		HFI_Pulse->idqDiff.real = HFI_Pulse->idq.real - b;

		HFI_Pulse->point2 = HFI_Pulse->idq.real;
		HFI_Pulse->point4 = HFI_Pulse->idq.imag;
	}

	HFI_Pulse->injVolt = HFI_Pulse->injSIGN * HFI_Pulse->injGain;

	HFI_Pulse->count++;
	if(HFI_Pulse->count == 4)
	{
		HFI_Pulse->count = 0;
	}

	foc->vdqRef.real += HFI_Pulse->injVolt;

	if(HFI_Pulse->idqDiff.imag > 0.5)HFI_Pulse->idqDiff.imag = 0.5;
	else if(HFI_Pulse->idqDiff.imag < -0.5)HFI_Pulse->idqDiff.imag = -0.5;

	filter_simple(HFI_Pulse->idqDiff.imag, &HFI_Pulse->idqDiffFilter.imag, FEEDWARD_50HZ_10K, FEEDBACK_50HZ_10K);

	HF_PLL(HFI_Pulse);

	/* final RPM output estimation */
	{
		filter_simple(HFI_Pulse->speed_var, &HFI_Pulse->speed_var_filter, FEEDWARD_50HZ_10K, FEEDBACK_50HZ_10K);
		HFI_Pulse->RPM = HFI_Pulse->speed_var_filter * 9.5493 / HFI_Pulse->polePairs;  /* 9.5493 = 60/(2*pi)  */
	}

    /* final angle output estimation */
    {
    	float angleOut;
    	angleOut  = HFI_Pulse->theta_var;
    	sint16  newPosition = (sint16)(angleOut * ((float)HFI_Pulse->resolution * 0.5) / IFX_PI);
        newPosition       = newPosition & (HFI_Pulse->resolution - 1);
        HFI_Pulse->rawPosition = newPosition;
    }
}

void HFI_PulseInit(HFI_PULSE_DEF* HFI_Pulse)
{
	HFI_Pulse->injGain = 2;
	HFI_Pulse->injGainTriangular = 3;
	HFI_Pulse->injVolt = 1;
	HFI_Pulse->d_direction_step = 0;

	HFI_Pulse->count = 0;

	HFI_Pulse->pll.PLL_Kp = 2 * PLL_Gain;
	HFI_Pulse->pll.PLL_Ki = PLL_Gain * PLL_Gain;
	HFI_Pulse->pll.dt = 0.0001;

	HFI_Pulse->resolution = 8192;
	HFI_Pulse->polePairs = 4;
}

IFX_INLINE float32 utils_norm_angle_rad_2pi(float* angle) {

    float32 fullPeriod = 2 * IFX_PI;

    if (*angle >= fullPeriod)
    {
        *angle = *angle - fullPeriod;
    }
    else if (*angle < 0)
    {
        *angle = *angle + fullPeriod;
    }
    else
    {}

    return *angle;
}


IFX_INLINE void HF_PLL(HFI_PULSE_DEF* HFI_Pulse)
{
	static float a, speedEst;

	HFI_Pulse->speed_var = speedEst;

	a += HFI_Pulse->pll.PLL_Ki * HFI_Pulse->idqDiffFilter.imag *HFI_Pulse->pll.dt;
	speedEst = a + HFI_Pulse->pll.PLL_Kp * HFI_Pulse->idqDiffFilter.imag;

	utils_norm_angle_rad_2pi(&HFI_Pulse->theta_var);

	HFI_Pulse->theta_var += speedEst * HFI_Pulse->pll.dt;
}

/*
 * Direct high-frequency pulse wave injection
 * The function failed, unable to obtain the D-axis direction
 *
 * WARNING: non use!!!
 *
 * */
void HFI_Pulse_D_direction_pulse(HFI_PULSE_DEF* HFI_Pulse, MotorControl* const motorCtrl)
{
	static sint16 rawPosition = 0;
	static float injGain = 0;
	static int count=0;
	if(HFI_Pulse->d_direction_step == 0)	/*   Waiting convergence  */
	{
		if(count<500)
		{
			count++;
			motorCtrl->pmsmFoc.idqRef.real = 0.0f;
			motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
			motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse->rawPosition;
			PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
			rawPosition = HFI_Pulse->rawPosition;
			injGain = HFI_Pulse->injGain;
		}
		else
		{
			if(HFI_Pulse->count == 0)
			{
				HFI_Pulse->d_direction_step = 1;
				count = 0;
			}
		}
	}
	else if(HFI_Pulse->d_direction_step == 1)	/*   HFI current reset  */
	{
		if(HFI_Pulse->count == 0)
		{
			if(HFI_Pulse->injGain > 0)
			{
				HFI_Pulse->injGain -= 0.1;
			}
			else
			{
				HFI_Pulse->injGain = 0;
				HFI_Pulse->d_direction_step = 2;
			}
		}

		motorCtrl->pmsmFoc.angle.electricalAngle = rawPosition;
		PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
	}
	else if(HFI_Pulse->d_direction_step == 2)	/*   Inject a triangular pulse current STEP1:quadrant 1 */
	{
		if(HFI_Pulse->count == 0)
		{
			if(HFI_Pulse->injGain < HFI_Pulse->injGainTriangular)
			{
				HFI_Pulse->injGain +=0.1;
				if(HFI_Pulse->injGain > HFI_Pulse->injGainTriangular)HFI_Pulse->injGain = HFI_Pulse->injGainTriangular;
			}
			else
			{
				HFI_Pulse->injGain = HFI_Pulse->injGainTriangular;
				if(count<20)
				{
					count++;
				}
				else
				{
					count = 0;
					HFI_Pulse->d_direction_step = 3;
				}
			}
		}
		motorCtrl->pmsmFoc.angle.electricalAngle = rawPosition;
		PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
	}
	else if(HFI_Pulse->d_direction_step == 3)	/*   Inject a triangular pulse current STEP2: quadrant 1 and 2  */
	{
		if(HFI_Pulse->count == 0)
		{
			if(HFI_Pulse->injGain > -HFI_Pulse->injGainTriangular)
			{
				HFI_Pulse->injGain -=0.1;
				if(HFI_Pulse->injGain < -HFI_Pulse->injGainTriangular)HFI_Pulse->injGain = -HFI_Pulse->injGainTriangular;
			}
			else
			{
				HFI_Pulse->injGain = -HFI_Pulse->injGainTriangular;
				if(count<20)
				{
					count++;
				}
				else
				{
					count = 0;
					HFI_Pulse->d_direction_step = 4;
				}
			}
		}
		motorCtrl->pmsmFoc.angle.electricalAngle = rawPosition;
		PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
	}
	else if(HFI_Pulse->d_direction_step == 4)	/*   Inject a triangular pulse current STEP2: quadrant 3 */
	{
		if(HFI_Pulse->count == 0)
		{
			if(HFI_Pulse->injGain < 0)
			{
				HFI_Pulse->injGain +=0.1;
			}
			else
			{
				HFI_Pulse->injGain = 0;
				HFI_Pulse->d_direction_step = 5;
			}
		}
		motorCtrl->pmsmFoc.angle.electricalAngle = rawPosition;
		PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
	}
	else if(HFI_Pulse->d_direction_step == 5)	/*    */
	{
		if(HFI_Pulse->count == 0)
		{
			if(HFI_Pulse->injGain < injGain)
			{
				HFI_Pulse->injGain +=0.1;
			}
			else
			{
				HFI_Pulse->injGain = injGain;
			}
		}
		motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse->rawPosition;
		PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
	}
}

/*
 *  Setp0: High frequency pulse injection, waiting for convergence
 *  Step1: Wait for the current to zero
 *  Step2: Sinusoidal current injection, start D axis direction judgment
 *  Step3: High frequency pulse injection, Waiting convergence again
 *  Step4: HFI running
 */
void HFI_Pulse_D_directiont(MotorControl* const motorCtrl)
{
	static sint16 count = 0;

////	motorCtrl->pmsmFoc.idqRef.real = 0.0f;
////	motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
	motorCtrl->pmsmFoc.angle.electricalAngle = 0;
	PmsmFoc_tuneCurrentRegulator(motorCtrl);

//	if(HFI_Pulse.d_direction_step == 0)	/*   Waiting convergence  */
//	{
//		if(count<300)
//		{
//			count++;
//			motorCtrl->pmsmFoc.idqRef.real = 0.0f;
//			motorCtrl->pmsmFoc.idqRef.imag = 0.0f;
//			motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse.rawPosition;
//			PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
//			HFI_Pulse.rawPositionOld = HFI_Pulse.rawPosition;
//		}
//		else
//		{
//			count = 0;
//			HFI_Pulse.d_direction_step = 1;
//		}
//	}
//	else if(HFI_Pulse.d_direction_step == 1)	/* Waiting id reset    */
//	{
//		if(count<10)
//		{
//			count++;
//			motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse.rawPositionOld;
//			PmsmFoc_tuneCurrentRegulator(motorCtrl);
//		}
//		else
//		{
//			count = 0;
//			HFI_Pulse.d_direction_step = 2;
//		}
//	}
//	else if(HFI_Pulse.d_direction_step == 2)	/* D direction  */
//	{
//		if(HFI_Square_Sin.hfi_direction_finish_flag == 1)
//		{
//			if(HFI_Square_Sin.d_direction == 1)		/*  polarity-normal  */
//			{
//				HFI_Pulse.d_direction_step = 3;
//			}
//			else if(HFI_Square_Sin.d_direction == 2)	/*  polarity-reversal  */
//			{
//				HFI_Pulse.d_direction_step = 3;
//			}
//			else if(HFI_Square_Sin.d_direction == 0)	/*  polarity-invalid  */
//			{
//				HFI_Square_Sin.hfi_direction_finish_flag = 0;
//			}
//		}
//		else
//		{
//			motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse.rawPositionOld;
//			PmsmFoc_tuneCurrentRegulator_HF_SIN(motorCtrl);		/*  High frequency sinusoidal injection is used to determine polarity  */
//			d_direction_process(&motorCtrl->pmsmFoc, &HFI_Square_Sin);
//		}
//	}
//	else if(HFI_Pulse.d_direction_step == 3)	/*   Waiting convergence again */
//	{
//		if(count<300)
//		{
//			count++;
//			motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse.rawPosition;
//			PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
//		}
//		else
//		{
//			count = 0;
//			if(HFI_Square_Sin.d_direction == 2)
//			{
//				sint16 rawPositionDiff;
//				rawPositionDiff = HFI_Pulse.rawPosition - HFI_Pulse.rawPositionOld;
//				rawPositionDiff = rawPositionDiff>0 ? rawPositionDiff : -rawPositionDiff;	/*  ABS  */
//
//				if(rawPositionDiff>7000 || rawPositionDiff<1000)
//				{
//					HFI_Pulse.theta_var += M_PI;
//				}
//			}
//			HFI_Pulse.d_direction_step = 4;
//		}
//	}
//	else if(HFI_Pulse.d_direction_step == 4)	/*   HFI run  */
//	{
//		motorCtrl->pmsmFoc.angle.electricalAngle = HFI_Pulse.rawPosition;
//		PmsmFoc_tuneCurrentRegulator_HF_Pulse(motorCtrl);
//
//
//	}
}

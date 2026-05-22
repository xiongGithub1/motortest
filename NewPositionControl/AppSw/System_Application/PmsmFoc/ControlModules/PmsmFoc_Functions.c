/*
 * PmsmFoc_Functions.c
 *
 *  Created on: 2023楠烇拷閺堬拷閺冿拷
 *      Author: zhaopinyong
 */

#include <DMA.h>
#include "PmsmFoc_Functions.h"
#include "IfxCpu.h"
#include "PmsmFoc_Inverter.h"
#include "Tables.h"
#include "Gtm_Init.h"
#include "Main_Program.h"
#include "math.h"
#include "PmsmFoc_VoltageReconstruction.h"
#include "PmsmFoc_HFI_Sin.h"
#include "PmsmFoc_HFI_Pulse.h"

int waitHfOk = 0;

void PmsmFoc_reconstructCurrent(MotorControl* const motorCtrl)
{
	static float uFilter=0,vFilter=0,wFilter=0,vBateFilter=0;
	/* Read ADC result of the three shunt current */
	PmsmFoc_PhaseCurrentSense_getRawPhaseCurrentValues(&motorCtrl->phaseCurrentSense);

	filter_simple(motorCtrl->phaseCurrentSense.curVO1.value, &uFilter, FEEDWARD_1KHZ_10K, FEEDBACK_1KHZ_10K);
	filter_simple(motorCtrl->phaseCurrentSense.curVO2.value, &vFilter, FEEDWARD_1KHZ_10K, FEEDBACK_1KHZ_10K);
	filter_simple(motorCtrl->phaseCurrentSense.curVO3.value, &wFilter, FEEDWARD_1KHZ_10K, FEEDBACK_1KHZ_10K);
	filter_simple(motorCtrl->phaseCurrentSense.curINV.value, &vBateFilter, FEEDWARD_1KHZ_10K, FEEDBACK_1KHZ_10K);

	motorCtrl->pmsmFoc.iPhaseMeas.u = uFilter;
	motorCtrl->pmsmFoc.iPhaseMeas.w = vFilter;
//	motorCtrl->pmsmFoc.iPhaseMeas.v = uFilter;
//	motorCtrl->pmsmFoc.iPhaseMeas.u = vFilter;
	motorCtrl->pmsmFoc.iPhaseMeas.v = wFilter;
	motorCtrl->pmsmFoc.vdc = vBateFilter;

	if(motorCtrl->pmsmFoc.vdc > motorCtrl->pmsmFoc.vdcMax)motorCtrl->pmsmFoc.vdc = motorCtrl->pmsmFoc.vdcMax;
}

void PmsmFoc_reconstructCurrent_HF(MotorControl* const motorCtrl)
{
	static float vBateFilter=0;
	/* Read ADC result of the three shunt current */
	PmsmFoc_PhaseCurrentSense_getRawPhaseCurrentValues(&motorCtrl->phaseCurrentSense);

	motorCtrl->pmsmFoc.iPhaseMeas.u = motorCtrl->phaseCurrentSense.curVO1.value;
	motorCtrl->pmsmFoc.iPhaseMeas.v = motorCtrl->phaseCurrentSense.curVO2.value;
	motorCtrl->pmsmFoc.iPhaseMeas.w = motorCtrl->phaseCurrentSense.curVO3.value;

	filter_simple(motorCtrl->phaseCurrentSense.curINV.value, &vBateFilter, FEEDWARD_1KHZ_10K, FEEDBACK_1KHZ_10K);
	motorCtrl->pmsmFoc.vdc = vBateFilter;

	if(motorCtrl->pmsmFoc.vdc > motorCtrl->pmsmFoc.vdcMax)motorCtrl->pmsmFoc.vdc = motorCtrl->pmsmFoc.vdcMax;
}

float test_u,test_v,test_w;

void test_abc_current(PmsmFoc* const foc)
{
	test_u = foc->iPhaseMeas.u;
	test_v = foc->iPhaseMeas.v;
	test_w = foc->iPhaseMeas.w;

	foc->iPhaseMeas.u = LookUp_Sinus(foc->angle.electricalAngle);
	foc->iPhaseMeas.v = LookUp_Sinus(foc->angle.electricalAngle + 341);
	foc->iPhaseMeas.w = LookUp_Sinus(foc->angle.electricalAngle + 682);
}

void PmsmFoc_AngledoCosSin(PmsmFoc* const foc)
{
	/* Electronic angular resolution: 8192  */
	foc->cos = sinCosTable[foc->angle.electricalAngle + 2048];
	foc->sin = sinCosTable[foc->angle.electricalAngle];

//	foc->cos = cos(foc->angle.ObserverAngle);
//	foc->sin = sin(foc->angle.ObserverAngle);
}

void PmsmFoc_doClarkeTransform(PmsmFoc* const foc)
{
	/*
	 * i伪 = (ia-1/2 * (ib+ic)) * 2/3;  =   i伪 = ia;
	 * i尾 = (鈭�3/2 *(ib-ic)) * 2/3;     =   鈭�3/3 * (ib-ic);
	 * 2/3 is for constant amplitude
	 */
	foc->iab.real = foc->iPhaseMeas.u;
	foc->iab.imag = (foc->iPhaseMeas.v - foc->iPhaseMeas.w) * 0.5773502691896257645F;

}

void PmsmFoc_doParkTransform(PmsmFoc* const foc)
{
	/*
	 * Id = i伪 * cos0 + i尾 * sin0
	 * Iq = i尾 * cos0 - i伪 * sin0
	 */

	foc->idqMeas.real = foc->iab.real * foc->cos + foc->iab.imag * foc->sin;
	foc->idqMeas.imag = foc->iab.imag * foc->cos - foc->iab.real * foc->sin;
}

void PmsmFoc_doInverseParkTransform(PmsmFoc* const foc)
{
	/*
	 * V伪 = Vd * cos0 - Vq * sin0
	 * V尾 = Vd * sin0 + Vq * cos0
	 */
	foc->vabRef.real = foc->vdqRef.real * foc->cos - foc->vdqRef.imag * foc->sin;
	foc->vabRef.imag = foc->vdqRef.real * foc->sin + foc->vdqRef.imag * foc->cos;
}

/*
 *  Reconstructed Valpha and Vbeta using the TLE9180's PWM output
 */
void PmsmFoc_VoltageReconstruction(PmsmFoc* const foc)
{
	/* Already used DMA  */
//	TLE9180_PFB1Handler();
//	TLE9180_PFB2Handler();
//	TLE9180_PFB3Handler();

	float ua, ub, uc;
	ua = (float)(g_dmaDesAddressPFB1[0] & 0xFFFFFF);
	ub = (float)(g_dmaDesAddressPFB2[0] & 0xFFFFFF);
	uc = (float)(g_dmaDesAddressPFB3[0] & 0xFFFFFF);

	foc->vabBemf.real = g_motorControl.pmsmFoc.vdc * (ub+uc-(2.0*ua)) / 30000;
	foc->vabBemf.imag = g_motorControl.pmsmFoc.vdc * (uc-ub)/ 17320.5078F;

	/*
	 * 1. Detect the difference between the reconstructed voltage and the software voltage to determine whether the pwm is abnormal
	 * 2. The detection time is 50ms continuously
	 */
	static uint16 count = 0, flaut = 0;
	if(Ifx__checkrange(foc->vabBemf.real,(foc->vabRef.real-0.15),(foc->vabRef.real+0.15))
			|| Ifx__checkrange(foc->vabBemf.imag,(foc->vabRef.imag-0.15),(foc->vabRef.imag+0.15)) )
	{
		flaut = 0;
		count=0;
	}
	else
	{
		if(flaut==1)
		{
			if(count++ > 500)	/* 50ms  */
			{
				ErrFlag.BemfFault = 1;
			}
		}
		flaut = 1;
	}
}

void PmsmFoc_doCurrentPID(PmsmFoc* const foc)
{
#if(CURRENT_PID_IDEAL_EN == 0)
	Current_PID_Calc(foc->idqRef.real, foc->idqMeas.real, &foc->vdqRef.real, &foc->piId);
	Current_PID_Calc(foc->idqRef.imag, foc->idqMeas.imag, &foc->vdqRef.imag, &foc->piIq);
#else
	Current_PID_Ideal_Calc(foc->idqRef.real, foc->idqMeas.real, &foc->vdqRef.real, &foc->piId);
	Current_PID_Ideal_Calc(foc->idqRef.imag, foc->idqMeas.imag, &foc->vdqRef.imag, &foc->piIq);
#endif
}


float aa,bb;
/* Current loop feed forward  */
void PmsmFoc_CurrentLoopFeedforward(MotorControl* const motorCtrl)
{
	/*
	 * Vd -= 蠅e * Lp * iq
	 * Vq += 蠅e * (Lp * id + 唯r)
	 */
//	motorCtrl->pmsmFoc.vdqRef.real -= (motorCtrl->pmsmFoc.angle.electricalAngleSpeed * motorCtrl->motor.lm * motorCtrl->pmsmFoc.idqMeas.imag);
//	motorCtrl->pmsmFoc.vdqRef.imag += (motorCtrl->pmsmFoc.angle.electricalAngleSpeed * (motorCtrl->motor.lm * motorCtrl->pmsmFoc.idqMeas.real + motorCtrl->motor.psiM));

	aa = (motorCtrl->pmsmFoc.angle.electricalAngleSpeed * motorCtrl->motor.lm * motorCtrl->pmsmFoc.idqMeas.imag);
	bb = (motorCtrl->pmsmFoc.angle.electricalAngleSpeed * (motorCtrl->motor.lm * motorCtrl->pmsmFoc.idqMeas.real + motorCtrl->motor.psiM));
}

void PmsmFoc_doSvpwm(MotorControl* const motorCtrl)
{
	uint8 N;
	float sA, sB, sC;
	float Tcmp1, Tcmp2, Tcmp3;
	float Tx, Ty, Ta, Tb, Tc, temp, f_temp;

	/*  Voltage circle limit and minimum pwm output duty cycle   */
	float LimitCircle,LimitDiff,sqrt3_3Vdc;
	sqrt3_3Vdc = 0.5773502691896257645F*motorCtrl->pmsmFoc.vdc * motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimes;
	LimitCircle = sqrt(motorCtrl->pmsmFoc.vabRef.real*motorCtrl->pmsmFoc.vabRef.real + motorCtrl->pmsmFoc.vabRef.imag*motorCtrl->pmsmFoc.vabRef.imag);
	if(LimitCircle>sqrt3_3Vdc)
	{
		LimitDiff = sqrt3_3Vdc/LimitCircle;
		motorCtrl->pmsmFoc.vabRef.real *= LimitDiff;
		motorCtrl->pmsmFoc.vabRef.imag *= LimitDiff;
	}


	/*          鎵囧尯鍒ゆ柇
	 * 瀹為檯灏辨槸浠ノ茶酱鍋氬弬鑰冪殑鍙岰lark鍙樻崲
	 * Ua = U尾
	 * Ub = (鈭�3/2)*U伪 - (1/2)*U尾
	 * Uc = -(鈭�3/2)*U伪 - (1/2)*U尾
	 *
	 * U尾>0    | (鈭�3/2)*U伪 - (1/2)*U尾>0 | -(鈭�3/2)*U伪 - (1/2)*U尾>0
	 *  A      |    B                   |   C
	 *  鈥斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺��
	 *  N = 4C+2B+A
	 *  鈥斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺�斺��
	 *  N       1   2   3   4   5   6
	 * sector   2   6   1   4   3   5
	 *  ________________________________________
	 *
	 */
	sA = motorCtrl->pmsmFoc.vabRef.imag;
	sB = (1.73205078F * motorCtrl->pmsmFoc.vabRef.real - motorCtrl->pmsmFoc.vabRef.imag) * 0.5F;		//涔�0.5鐨勭洰鐨勬槸鍚庣画Tx,Ty鐨勮绠楀彲鐩存帴璋冪敤S1,S2,S3
	sC = (-1.73205078F * motorCtrl->pmsmFoc.vabRef.real - motorCtrl->pmsmFoc.vabRef.imag) * 0.5F;

	N = 0;
	if (sA > 0.0F) {N = 1;}
	if (sB > 0.0F) {N += 2;}
	if (sC > 0.0F) {N += 4;}

/*  璁＄畻pwm浣滅敤鏃堕暱
 * X = [(鈭�3*Ts)/Udc] * U尾
 * Y = [(鈭�3*Ts)/Udc] * [(鈭�3/2)U伪 + (1/2)U尾]
 * Z = [(鈭�3*Ts)/Udc] * [-(鈭�3/2)U伪 + (1/2)U尾]
 *  sector  |   N    |Tx   |  Ty   |
 *    2     |   1    |  Z  |   Y   |
 *    6     |   2    |  Y  |  -X   |
 *    1     |   3    | -Z  |   X   |
 *    4     |   4    | -X  |   Z   |
 *    3     |   5    |  X  |  -Y   |
 *    5     |   6    | -Y  |  -Z   |
 *
 * 杞崲鎴愭墖鍖哄垽鏂殑sA,sB,sC,閬垮厤閲嶅璁＄畻
 * sA = [(鈭�3*Ts)/Udc] * U尾
 * sB = [(鈭�3*Ts)/Udc] * [(鈭�3/2)U伪 - (1/2)U尾]
 * sC = [(鈭�3*Ts)/Udc] * [-(鈭�3/2)U伪 - (1/2)U尾]
 *  sector  |   N    |  Tx  |  Ty  |
 *    2     |   1    |  -sB |  -sC |
 *    6     |   2    |  -sC |  -sA |
 *    1     |   3    |   sB |   sA |
 *    4     |   4    |  -sA |  -sB |
 *    3     |   5    |   sA |   sC |
 *    5     |   6    |   sC |   sB |
 */
	temp = 1.73205078F * motorCtrl->pmsmFoc.Tpwm / motorCtrl->pmsmFoc.vdc;
	switch (N) {
		case 1:
			Tx = -sB * temp;
			Ty = -sC * temp;
			break;
		case 2:
			Tx = -sC * temp;
			Ty = -sA * temp;
			break;
		case 3:
			Tx = sB * temp;
			Ty = sA * temp;
			break;
		case 4:
			Tx = -sA * temp;
			Ty = -sB * temp;;
		   break;
		case 5:
		   Tx = sA * temp;
		   Ty = sC * temp;
		   break;
		case 6:
			Tx = sC * temp;
			Ty = sB * temp;
			break;
		default:
			Tx = motorCtrl->pmsmFoc.Tpwm * 0.5F;
			Ty = motorCtrl->pmsmFoc.Tpwm * 0.5F;
			break;
	}
	f_temp = Tx + Ty;
	if (f_temp > motorCtrl->pmsmFoc.Tpwm) {
		Tx = Tx / f_temp * motorCtrl->pmsmFoc.Tpwm;
	    Ty = Ty / f_temp * motorCtrl->pmsmFoc.Tpwm;
	}

/*
*   鏍规嵁Tx Ty璁＄畻涓変釜鍗犵┖姣�   寮�濮嬭捣浣滅敤鏃堕棿
*  Ta = (Ts-Tx-Ty)/4
*  Tb = (Ts+Tx-Ty)/4
*  Tc = (Ts+Tx+Ty)/4
*        |sector1/N3   |sector2/N2   |sector3/N5   |sector4/N4    |sector5/N6   |sector6/N2
*  Tcmp1 |(Ts-Tx-Ty)/4 |(Ts+Tx-Ty)/4 |(Ts+Tx+Ty)/4 |(Ts+Tx+Ty)/4  |(Ts+Tx-Ty)/4 |(Ts-Tx-Ty)/4
*  Tcmp2 |(Ts+Tx-Ty)/4 |(Ts-Tx-Ty)/4 |(Ts-Tx-Ty)/4 |(Ts+Tx-Ty)/4  |(Ts+Tx+Ty)/4 |(Ts+Tx+Ty)/4
*  Tcmp3 |(Ts+Tx+Ty)/4 |(Ts+Tx+Ty)/4 |(Ts+Tx-Ty)/4 |(Ts-Tx-Ty)/4  |(Ts-Tx-Ty)/4 |(Ts+Tx-Ty)/4
*/
	Ta = (motorCtrl->pmsmFoc.Tpwm - (Tx + Ty)) * 0.25F;
	Tb = Tx * 0.5F + Ta;
	Tc = Ty * 0.5F + Tb;

	switch (N) {
		case 1:
			Tcmp1 = Tb; Tcmp2 = Ta; Tcmp3 = Tc;
			break;
		case 2:
			Tcmp1 = Ta; Tcmp2 = Tc; Tcmp3 = Tb;
	    	break;
		case 3:
			Tcmp1 = Ta; Tcmp2 = Tb; Tcmp3 = Tc;
			break;
		case 4:
			Tcmp1 = Tc; Tcmp2 = Tb; Tcmp3 = Ta;
	    	break;
		case 5:
			Tcmp1 = Tc; Tcmp2 = Ta; Tcmp3 = Tb;
			break;
		case 6:
			Tcmp1 = Tb; Tcmp2 = Tc; Tcmp3 = Ta;
			break;
	   default:
		   Tcmp1 = 0.0F; Tcmp2 = 0.0F;Tcmp3 = 0.0F;
		   break;
	}

//	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[0] = (uint32)Tcmp2;
//	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[1] = (uint32)Tcmp1;
	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[0] = (uint32)Tcmp1;
	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[1] = (uint32)Tcmp3;
	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[2] = (uint32)Tcmp2;
}

IFX_INLINE void pwm(MotorControl* const motorCtrl)
{
	uint32 Tom_duty[3];
	uint32 Tom_Period[3];

    /* Update PWM duty cycle */
    if(motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[0] > motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMax)
    	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[0] = motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMax;
    else if(motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[0] < motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMin)
    	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[0] = motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMin;
    if(motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[1] > motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMax)
    	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[1] = motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMax;
    else if(motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[1] < motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMin)
    	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[1] = motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMin;
    if(motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[2] > motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMax)
    	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[2] = motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMax;
    else if(motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[2] < motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMin)
    	motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[2] = motorCtrl->inverter.pwm3PhaseOutput.pwmMinTimesMin;

    Tom_Period[0] = motorCtrl->pmsmFoc.Tpwm-motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[0];
    Tom_Period[1] = motorCtrl->pmsmFoc.Tpwm-motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[1];
    Tom_Period[2] = motorCtrl->pmsmFoc.Tpwm-motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[2];

    Tom_duty[0] = motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[0];
    Tom_duty[1] = motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[1];

    Tom_duty[2] = motorCtrl->inverter.pwm3PhaseOutput.pwmOnTimes[2];

    Atom_PWM_Set_Timer(Tom_Period, Tom_duty);
}


void PmsmFoc_tuneCurrentRegulator(MotorControl* const motorCtrl)
{
	DetaTime.FocTime.time1 = Stm_GetSystemClock();

	/* Current reconstruction */
	PmsmFoc_reconstructCurrent(motorCtrl);

	PmsmFoc_doClarkeTransform(&motorCtrl->pmsmFoc);

	PmsmFoc_AngledoCosSin(&motorCtrl->pmsmFoc);

	PmsmFoc_doParkTransform(&motorCtrl->pmsmFoc);

	    /* ===== 添加弱磁控制 ===== */
    /* 只在FOC闭环模式下启用弱磁控制 */
//    if(motorCtrl->controlParameters.state == StateMachine_focClosedLoop)
//    {
//        PmsmFoc_FluxWeakeningControl(&motorCtrl->fwControl, motorCtrl);
//    }

	PmsmFoc_doCurrentPID(&motorCtrl->pmsmFoc);

	//	current_feedforword(motorCtrl);

	
		/* Inverse Park Transformation */
	PmsmFoc_doInverseParkTransform(&motorCtrl->pmsmFoc);

	PmsmFoc_VoltageReconstruction(&motorCtrl->pmsmFoc);

	/* Space Vector Modulator */
	PmsmFoc_doSvpwm(motorCtrl);

	pwm(motorCtrl);


    /* Record the FOC execution time */
    DetaTime.FocTime.time2 = Stm_GetSystemClock();
    DetaTime.FocTime.detatime = (sint32)(DetaTime.FocTime.time2 - DetaTime.FocTime.time1);
}

void PmsmFoc_tuneCurrentRegulator_HF_SIN(MotorControl* const motorCtrl)
{
	DetaTime.FocTime.time1 = Stm_GetSystemClock();

	/* Current reconstruction */
	PmsmFoc_reconstructCurrent_HF(motorCtrl);

	/* Clarke Transformation */
	PmsmFoc_doClarkeTransform(&motorCtrl->pmsmFoc);

	PmsmFoc_AngledoCosSin(&motorCtrl->pmsmFoc);

	/* Park Transformation */
	PmsmFoc_doParkTransform(&motorCtrl->pmsmFoc);

	HFI_Process(&motorCtrl->pmsmFoc, &HFI_Square_Sin);

	Current_PID_Ideal_Calc(motorCtrl->pmsmFoc.idqRef.real, HFI_Square_Sin.idq.real, &motorCtrl->pmsmFoc.vdqRef.real, &motorCtrl->pmsmFoc.piId);
	Current_PID_Ideal_Calc(motorCtrl->pmsmFoc.idqRef.imag, HFI_Square_Sin.idq.imag, &motorCtrl->pmsmFoc.vdqRef.imag, &motorCtrl->pmsmFoc.piIq);

	motorCtrl->pmsmFoc.vdqRef.real += HFI_Square_Sin.hfi_inj_cos_volt;

	/* Inverse Park Transformation */
	PmsmFoc_doInverseParkTransform(&motorCtrl->pmsmFoc);

	/* Space Vector Modulator */
	PmsmFoc_doSvpwm(motorCtrl);

	pwm(motorCtrl);

    /* Record the FOC execution time */
    DetaTime.FocTime.time2 = Stm_GetSystemClock();
    DetaTime.FocTime.detatime = (sint32)(DetaTime.FocTime.time2 - DetaTime.FocTime.time1);
}

void PmsmFoc_tuneCurrentRegulator_HF_Pulse(MotorControl* const motorCtrl)
{
	static float a=0,b=0;
	DetaTime.FocTime.time1 = Stm_GetSystemClock();

	/* Current reconstruction */
	PmsmFoc_reconstructCurrent_HF(motorCtrl);

	PmsmFoc_doClarkeTransform(&motorCtrl->pmsmFoc);

	PmsmFoc_AngledoCosSin(&motorCtrl->pmsmFoc);

	PmsmFoc_doParkTransform(&motorCtrl->pmsmFoc);

	filter_simple(motorCtrl->pmsmFoc.idqMeas.real, &a, FEEDWARD_50HZ_10K, FEEDBACK_50HZ_10K);
	filter_simple(motorCtrl->pmsmFoc.idqMeas.imag, &b, FEEDWARD_50HZ_10K, FEEDBACK_50HZ_10K);

	Current_PID_Ideal_Calc(motorCtrl->pmsmFoc.idqRef.real, a, &motorCtrl->pmsmFoc.vdqRef.real, &motorCtrl->pmsmFoc.piId);
	Current_PID_Ideal_Calc(motorCtrl->pmsmFoc.idqRef.imag, b, &motorCtrl->pmsmFoc.vdqRef.imag, &motorCtrl->pmsmFoc.piIq);

	HF_inject_Pulse(&motorCtrl->pmsmFoc, &HFI_Pulse);

	/* Inverse Park Transformation */
	PmsmFoc_doInverseParkTransform(&motorCtrl->pmsmFoc);

	/* Space Vector Modulator */
	PmsmFoc_doSvpwm(motorCtrl);

	pwm(motorCtrl);

    /* Record the FOC execution time */
    DetaTime.FocTime.time2 = Stm_GetSystemClock();
    DetaTime.FocTime.detatime = (sint32)(DetaTime.FocTime.time2 - DetaTime.FocTime.time1);
}

float Te,id,iq,flux,pole;
void MTPA(MotorControl* const motorCtrl)
{
	DetaTime.MTPAtime.time1 = Stm_GetSystemClock();

	pole=motorCtrl->motor.polePairs;

	flux=motorCtrl->motor.psiM;
	Te=motorCtrl->pmsmFoc.piSpeed.Out;
//	float a1=8*Te/(3*pole);
	float a2=motorCtrl->motor.Ld-motorCtrl->motor.Lq;
//	float a3=4*Te/(3*motorCtrl->motor.polePairs);
//
//	float v1=powf(Te,2)-4*(powf(a2,2));
//	float v2=powf(a3,2)-(powf(flux,2));


	motorCtrl->pmsmFoc.idqRef.real=(-flux+sqrt(powf(flux,2)+8*powf(a2,2)*Te))/(4*a2);
	id=motorCtrl->pmsmFoc.idqRef.real;
	motorCtrl->pmsmFoc.idqRef.imag=sqrt(powf(Te,2)-powf(id,2));
	iq=motorCtrl->pmsmFoc.idqRef.imag;



    /* Record the FOC execution time */
    DetaTime.MTPAtime.time2 = Stm_GetSystemClock();
    DetaTime.MTPAtime.detatime = (sint32)(DetaTime.MTPAtime.time2 - DetaTime.MTPAtime.time1);
}

float imagecff=0;
float realcff=0;
void current_feedforword(MotorControl* const motorCtrl)
{
	imagecff=(motorCtrl->tle5012.AngleSpeedFilter) * motorCtrl->motor.Ld*motorCtrl->pmsmFoc.idqMeas.imag;
	motorCtrl->pmsmFoc.vdqRef.imag-=(motorCtrl->tle5012.AngleSpeedFilter) * motorCtrl->motor.Ld*motorCtrl->pmsmFoc.idqMeas.imag ;
//	motorCtrl->pmsmFoc.vdqRef.imag-=motorCtrl->pmsmFoc.angle.electricalAngle * motorCtrl->motor.Lq*motorCtrl->pmsmFoc.idqRef.imag ;
	motorCtrl->pmsmFoc.vdqRef.real+=(motorCtrl->tle5012.AngleSpeedFilter) *(motorCtrl->motor.Ld*motorCtrl->pmsmFoc.idqMeas.real+ (motorCtrl->motor.psiM/10));
	realcff=(motorCtrl->tle5012.AngleSpeedFilter) *(motorCtrl->motor.Ld*motorCtrl->pmsmFoc.idqMeas.real+ motorCtrl->motor.psiM);

	if(motorCtrl->pmsmFoc.vdqRef.real<(-13/1.73)){
		motorCtrl->pmsmFoc.vdqRef.real=(-13/1.73);
	}
	if(motorCtrl->pmsmFoc.vdqRef.real>(13/1.73)){
		motorCtrl->pmsmFoc.vdqRef.real=(13/1.73);
	}
	if(motorCtrl->pmsmFoc.vdqRef.imag<(-13/1.73)){
		motorCtrl->pmsmFoc.vdqRef.imag=(-13/1.73);
	}
	if(motorCtrl->pmsmFoc.vdqRef.imag>(13/1.73)){
		motorCtrl->pmsmFoc.vdqRef.imag=(13/1.73);
	}

}

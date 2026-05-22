/*
 * PmsmFoc_Monitoring.c
 *
 *  Created on: 2023.12.7
 *      Author: zhaopinyong
 */
#include "PmsmFoc_Functions.h"
#include "PmsmFoc_VariablesInit.h"
#include "Main_Program.h"
#include "PmsmFoc_Monitoring.h"
#include <testfiles/UpperComputerData.h>
void FocMonitoring_iqCurrent(MotorControl* const motorCtrl)
{

	motorCtrl->pmsmFoc.focMonitor.idqMeas.imag = motorCtrl->pmsmFoc.idqMeas.imag;
	/*Points are awarded for exceeding the set protect value*/
	if (motorCtrl->pmsmFoc.focMonitor.idqMeas.imag > motorCtrl->pmsmFoc.focMonitor.idqMax.imag)
	{
		motorCtrl->pmsmFoc.focMonitor.idqIntergral.imag += (motorCtrl->pmsmFoc.focMonitor.idqMeas.imag - motorCtrl->pmsmFoc.focMonitor.idqMax.imag);
	}
	else if (motorCtrl->pmsmFoc.focMonitor.idqMeas.imag < -motorCtrl->pmsmFoc.focMonitor.idqMax.imag)
	{
		motorCtrl->pmsmFoc.focMonitor.idqIntergral.imag += (motorCtrl->pmsmFoc.focMonitor.idqMeas.imag + motorCtrl->pmsmFoc.focMonitor.idqMax.imag);
	}
	else
	{
		motorCtrl->pmsmFoc.focMonitor.idqIntergral.imag = 0;
	}

	float error;
	static uint8 count = 0;
	error = motorCtrl->pmsmFoc.focMonitor.idqIntergral.imag;
	error = error > 0 ? error : -error;
	/*
	 * Exceeding the set integral value starts recording and
	 * reduces the output by 10% the first time,
	 * 20% the second time and 50% the third time.
	 * */
	if (error > motorCtrl->pmsmFoc.focMonitor.idqMaxIntergral.imag)
	{
		motorCtrl->pmsmFoc.focMonitor.idqIntergral.imag = 0;
		count++;
		if (count < motorCtrl->pmsmFoc.focMonitor.falutCount)
		{

			if ((motorCtrl->pmsmFoc.idqRef.imag > 40.0f) || (motorCtrl->pmsmFoc.idqRef.imag < -40.0f))
			{
				if (count == 1)
				{
					motorCtrl->pmsmFoc.idqRef.imag *= 0.9;
				}
				else if (count == 2)
				{
					motorCtrl->pmsmFoc.idqRef.imag *= 0.8;
				}
				if (count == 3)
				{
					motorCtrl->pmsmFoc.idqRef.imag *= 0.7;
				}
			}

		}
		else
		{
			count = 0;
			motorCtrl->pmsmFoc.idqRef.imag = 0;
			CurrentPi_D_init(motorCtrl);
			CurrentPi_Q_init(motorCtrl);
			SpeedPi_init(&motorCtrl->pmsmFoc);
			PositionPi_init(&motorCtrl->pmsmFoc);
			PressurePi_init(&motorCtrl->pmsmFoc);

//			ErrFlag.FocOverCurrent = 1;
			motorCtrl->controlParameters.state = StateMachine_motorFaulit;
			upperComputerDataS.MotorOverCurrentProtect=1;
		}
	}
}


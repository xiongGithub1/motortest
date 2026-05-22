/*
 * PmsmFoc_HFI_Pulse.h
 *
 *  Created on: 2024.2.22
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_HFI_PULSE_H_
#define PMSMFOC_HFI_PULSE_H_

#include "PmsmFoc_Functions.h"

typedef struct {
	float PLL_Kp;
	float PLL_Ki;
	float PLL_OutMax;
	float dt;
} PLL;

typedef struct
{
	float theta;
	float injGain;
	float injSIGN;
	float injVolt;
	float injGainTriangular;

	CplxStdReal idq;
	CplxStdReal idqDiff;

	CplxStdReal idqDiffFilter;

	uint8 		count;
	uint8 		count1;
	sint16 		resolution;
	sint16      rawPosition;
	sint16      rawPositionOld;
	sint16		rawPositionDiff;
	uint8     	polePairs;

    float speed_var;
    float speed_var_filter;
    float theta_var;
    float RPM;

    float point1;
    float point2;
    float point3;
    float point4;

    uint8 d_direction_step;
    uint8 d_direction_start;

    PLL pll;
}HFI_PULSE_DEF;
extern HFI_PULSE_DEF HFI_Pulse;

void HF_inject_Pulse(PmsmFoc* const foc, HFI_PULSE_DEF* HFI_Pulse);
void HFI_PulseInit(HFI_PULSE_DEF* HFI_Pulse);
IFX_INLINE void HF_PLL(HFI_PULSE_DEF* HFI_Pulse);
void HFI_Pulse_D_direction_pulse(HFI_PULSE_DEF* HFI_Pulse, MotorControl* const motorCtrl);
void HFI_Pulse_D_directiont(MotorControl* const motorCtrl);
#endif /* PMSMFOC_HFI_PULSE_H_ */

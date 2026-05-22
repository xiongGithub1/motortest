/*
 * PmsmFoc_PositionControl.h
 *
 *  Created on: 2023Äê9ÔÂ1ÈÕ
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_POSITIONCONTROL_H_
#define PMSMFOC_POSITIONCONTROL_H_

#include "Ifx_Types.h"
#include "PmsmFoc_Functions.h"

typedef struct
{
	boolean use;
	float P_Gain;
    float Dot_Gain;
    float DisTimer;
}Feedforward;

extern void PmsmFoc_PositionControl(MotorControl* const motorCtrl);

#endif /* PMSMFOC_POSITIONCONTROL_H_ */

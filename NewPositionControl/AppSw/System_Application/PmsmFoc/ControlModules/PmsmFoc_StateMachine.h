/*
 * PmsmFoc_StateMachine.h
 *
 *  Created on: 2023Äê6ÔÂ17ÈÕ
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_STATEMACHINE_H_
#define PMSMFOC_STATEMACHINE_H_

#include "Ifx_Types.h"
#include "MotorControl.h"
#include "PmsmFoc_Inverter.h"
#include "PmsmFoc_Functions.h"

extern int waitHfOk;

IFX_EXTERN void PmsmFoc_StateMacine_doControlLoop(MotorControl* const motorCtrl);

#endif /* PMSMFOC_STATEMACHINE_H_ */

/*
 * MotorControl.h
 *
 *  Created on: 2023年6月7日
 *      Author: zhaopinyong
 */

#ifndef MOTORCONTROL_H_
#define MOTORCONTROL_H_

#include "Cpu/Std/IfxCpu_Intrinsics.h"
#include "StdReal.h"

#include "Ifx_Types.h"

typedef struct
{
    StdReal u;                            /**< @brief Phase U variable */
    StdReal v;                            /**< @brief Phase V variable */
    StdReal w;                            /**< @brief Phase W variable */
}T3Phase;


#endif /* MOTORCONTROL_H_ */

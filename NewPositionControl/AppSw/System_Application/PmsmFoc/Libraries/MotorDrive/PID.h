/*
 * PID.h
 *
 *  Created on: 2023Äê7ÔÂ19ÈÕ
 *      Author: zhaopinyong
 */

#ifndef PID_H_
#define PID_H_

#include "Cpu/Std/IfxCpu_Intrinsics.h"
#include "StdReal.h"
#include "Ifx_Types.h"

typedef struct{
	StdReal P_Gain;
	StdReal I_Gain;
	StdReal D_Gain;
	StdReal B_Gain;
	StdReal Error;
	StdReal Max_output;
	StdReal Min_output;
	StdReal Out;
	StdReal v1;
	StdReal ui;
	StdReal i1;
	StdReal w1;
	StdReal I_Sum;
	StdReal DisTimer;
}CurrentPIDDef;


typedef struct
{
	StdReal P_Gain;
	StdReal I_Gain;
	StdReal D_Gain;
	StdReal B_Gain;
	StdReal Error;
	StdReal Max_output;
	StdReal Min_output;
	StdReal Out;
	StdReal v1;
	StdReal ui;
	StdReal i1;
	StdReal w1;
	StdReal I_Sum;
	StdReal DisTimer;
}SpeedPIDDef;

typedef struct
{
	StdReal P_Gain;
	StdReal I_Gain;
	StdReal D_Gain;
	StdReal B_Gain;
	StdReal Error;
	StdReal Max_output;
	StdReal Min_output;
	StdReal Out;
	StdReal v1;
	StdReal ui;
	StdReal i1;
	StdReal w1;
	StdReal I_Sum;
	StdReal DisTimer;
}PositionPIDDef;

typedef struct
{
	StdReal P_Gain;
	StdReal I_Gain;
	StdReal D_Gain;
	StdReal B_Gain;
	StdReal Error;
	StdReal Max_output;
	StdReal Min_output;
	StdReal Out;
	StdReal v1;
	StdReal ui;
	StdReal i1;
	StdReal w1;
	StdReal I_Sum;
	StdReal DisTimer;
}
PressurePIDDef;

extern void Current_PID_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal *out_temp, CurrentPIDDef *Current_pid_temp);
extern void Current_PID_Ideal_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal *out_temp, CurrentPIDDef *pi);
extern void Speed_Pid_Calc(StdReal ref_temp,StdReal fdb_temp,StdReal* out_temp, SpeedPIDDef* piSpeed);
extern void Speed_Pid_Ideal_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal *out_temp, SpeedPIDDef *pi);
extern void Position_Pid_Calc(StdReal ref_temp,StdReal fdb_temp,StdReal* out_temp,PositionPIDDef* piPosition);
extern void Position_Pid_Ideal_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal* out_temp, PositionPIDDef* pi);
extern void Pressure_Pid_Ideal_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal* out_temp, PressurePIDDef* pi);
#endif /* PID_H_ */

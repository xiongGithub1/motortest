/*
 * PID.c
 *
 *  Created on: 2023Äê7ÔÂ19ÈÕ
 *      Author: zhaopinyong
 */
#include "PID.h"

void Current_PID_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal *out_temp, CurrentPIDDef *Current_pid_temp)
{
	/*
	 *  parallel PID
	 */
	StdReal error,temp;
	error = ref_temp - fdb_temp;
	temp = Current_pid_temp->P_Gain * error + Current_pid_temp->I_Sum;

	if (temp > Current_pid_temp->Max_output) {
		*out_temp = Current_pid_temp->Max_output;
	} else if (temp < Current_pid_temp->Min_output) {
		*out_temp = Current_pid_temp->Min_output;
	} else {
		*out_temp = temp;
	}

	Current_pid_temp->I_Sum += ((*out_temp - temp) * Current_pid_temp->B_Gain + Current_pid_temp->I_Gain * error) * Current_pid_temp->DisTimer;

	if(Current_pid_temp->I_Sum > Current_pid_temp->Max_output)Current_pid_temp->I_Sum=Current_pid_temp->Max_output;
	else if(Current_pid_temp->I_Sum < Current_pid_temp->Min_output)Current_pid_temp->I_Sum=Current_pid_temp->Min_output;
}

void Current_PID_Ideal_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal *out_temp, CurrentPIDDef *pi)
{
	/*
	 *  Ideal PID
	 */
	pi->Error = ref_temp - fdb_temp;
	pi->ui = (pi->Out == pi->v1) ? (pi->I_Gain * pi->DisTimer * pi->Error + pi->i1) : pi->i1;	/* Integral term calculation */
	pi->i1 = pi->ui;				/* Store the last integral value */
	pi->v1 = pi->P_Gain * (pi->Error + pi->ui);
	if(pi->v1 >= pi->Max_output)
	{
		pi->Out = pi->Max_output;
	}
	else if(pi->v1 <= pi->Min_output)
	{
		pi->Out = pi->Min_output;
	}
	else
	{
		pi->Out = pi->v1;
	}
	pi->w1 = (pi->Out == pi->v1) ? 1.0 : 0.0;

	*out_temp = pi->Out;
}

void Speed_Pid_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal* out_temp, SpeedPIDDef* pi)
{
	/*
	 *  parallel PID
	 */
	pi->Error = ref_temp - fdb_temp;
	pi->v1 = pi->P_Gain * pi->Error + pi->I_Sum;

	if (pi->v1 > pi->Max_output) {
		pi->Out = pi->Max_output;
	} else if (pi->v1 < pi->Min_output) {
		pi->Out = pi->Min_output;
	} else {
		pi->Out = pi->v1;
	}
	pi->I_Sum = (pi->Out == pi->v1) ? (pi->I_Gain * pi->Error * pi->DisTimer + pi->ui) : pi->ui;
	pi->ui = pi->I_Sum;

	*out_temp = pi->Out;
}


void Speed_Pid_Ideal_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal *out_temp, SpeedPIDDef *pi)
{
	/*
	 *  Ideal PID
	 */
	pi->Error = ref_temp - fdb_temp;
	pi->ui = (pi->Out == pi->v1) ? (pi->I_Gain * pi->DisTimer * pi->Error + pi->i1) : (pi->i1);	/* Integral term calculation */
	pi->i1 = pi->ui;				/* Store the last integral value */
	pi->v1 = pi->P_Gain * (pi->Error + pi->ui);
	if(pi->v1 >= pi->Max_output)
	{
		pi->Out = pi->Max_output;
	}
	else if(pi->v1 <= pi->Min_output)
	{
		pi->Out = pi->Min_output;
	}
	else
	{
		pi->Out = pi->v1;
	}
	pi->w1 = (pi->Out == pi->v1) ? 1.0 : 0.0;

	*out_temp = pi->Out;
}

void Position_Pid_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal* out_temp, PositionPIDDef* pi)
{
	/*
	 * parallel PID
	 */
	StdReal error,temp;
	error = ref_temp - fdb_temp;
	temp = pi->P_Gain * error + pi->I_Sum;

	if (temp > pi->Max_output) {
		*out_temp = pi->Max_output;
	} else if (temp < pi->Min_output) {
		*out_temp = pi->Min_output;
	} else {
		*out_temp = temp;
	}

	pi->I_Sum += ((*out_temp - temp) * pi->B_Gain + pi->I_Gain * error) * pi->DisTimer;

	if(pi->I_Sum > pi->Max_output)pi->I_Sum=pi->Max_output;
	else if(pi->I_Sum < pi->Min_output)pi->I_Sum=pi->Min_output;
}

void Position_Pid_Ideal_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal* out_temp, PositionPIDDef* pi)
{
	/*
	 *  Ideal PID
	 */
	pi->Error = ref_temp - fdb_temp;
	pi->ui = (pi->Out == pi->v1) ? (pi->I_Gain * pi->DisTimer * pi->Error + pi->i1) : pi->i1;	/* Integral term calculation */
	pi->i1 = pi->ui;				/* Store the last integral value */
	pi->v1 = pi->P_Gain * (pi->Error + pi->ui);
	if(pi->v1 >= pi->Max_output)
	{
		pi->Out = pi->Max_output;
	}
	else if(pi->v1 <= pi->Min_output)
	{
		pi->Out = pi->Min_output;
	}
	else
	{
		pi->Out = pi->v1;
	}
	pi->w1 = (pi->Out == pi->v1) ? 1.0 : 0.0;

	*out_temp = pi->Out;
}

void Pressure_Pid_Ideal_Calc(StdReal ref_temp, StdReal fdb_temp, StdReal* out_temp, PressurePIDDef* pi)
{
	/*
	 *  Ideal PID
	 */
	pi->Error = ref_temp - fdb_temp;
	pi->ui = (pi->Out == pi->v1) ? (pi->I_Gain * pi->DisTimer * pi->Error + pi->i1) : pi->i1;	/* Integral term calculation */
	pi->i1 = pi->ui;				/* Store the last integral value */
	pi->v1 = pi->P_Gain * (pi->Error + pi->ui);
	if(pi->v1 >= pi->Max_output)
	{
		pi->Out = pi->Max_output;
	}
	else if(pi->v1 <= pi->Min_output)
	{
		pi->Out = pi->Min_output;
	}
	else
	{
		pi->Out = pi->v1;
	}
	pi->w1 = (pi->Out == pi->v1) ? 1.0 : 0.0;

	*out_temp = pi->Out;
}



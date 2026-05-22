/*
 * Var_Init.c
 *
 *  Created on: 20231127
 *      Author: zhaopinyong
 */

#include "PWMIn_Control.h"
#include "Main_Program.h"

/***************************************************************
 函数名称： void Var_Init(void)

 输入变量： void

 输出变量： void

 函数注释： 全局变量初始化
  ***************************************************************/

void Var_Init(void)
{
	/*==============线性传感器PWM输入相关变量==============*/
	PWMInAD_Filter.Input 	= 0;						// PWM输入滤波
	PWMInAD_Filter.Output	= 0;
	PWMInAD_Filter.Err 		= 0.02;
	PWMInAD_Filter.Max		= 1.0;
	PWMInAD_Filter.Min		= 0.02;

	ErrFlag.pwmFault.u = 0;
	ErrFlag.pwmFault.v = 0;
	ErrFlag.pwmFault.w = 0;
}

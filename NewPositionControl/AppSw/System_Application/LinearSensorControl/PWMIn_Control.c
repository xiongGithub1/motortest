/******************************************************************************

                  版权所有 (C), 2020-2030, 重庆和天电子科技有限公司

 ******************************************************************************
  文 件 名  : PWMIn_Control.c
  版 本 号  : V1.0.0
  作    者    :
  生成日期 : 2022年12月03日
  最近修改 :
  功能描述 :
  函数列表 :

  修改历史 :
  1.日    期  :
  2.作    者  :
    修改内容   :

******************************************************************************/

/*****************************************************************************/
/*----------------------------------包含头文件--------------------------------*/
/*****************************************************************************/
#include "PWMIn_Control.h"
#include "SubPrgInclude.h"
#include "hal3930.h"
#include "PmsmFoc_Functions.h"
#include "Main_Program.h"
#include "TargetTorqueCalibrate.h"

/*----------------------------------------------*
 * 模块级变量                                   *
 *----------------------------------------------*/
BURR_FILTER_STRUCT  PWMInAD_Filter;



/*
 * @function:
 *     PWM input capture, such as pedal travel
 * @remark:
 *     The duty cycle when the pedal is fully released is greater than 16, and the duty cycle when the pedal is fully pressed is less than 64
 */
void PWMIn_Control(void)
{
    static float32 temp1 = 0;			// PWM周期
    static float32 temp2 = 0;			// PWM高电平
    static float32 mDutyCycle = 0;		// PWM占空比
	static float32 tmp = 39.0;
	static uint32 count = 0;


	hal3930_1Handler(&g_motorControl.hal3930);
	temp1 = (float32)g_motorControl.hal3930.result[0].preiod;
	temp2 = (float32)g_motorControl.hal3930.result[0].duty;

	if((temp1 == 0)&&(temp2 == 0))
	{
		temp1 = 100;
		temp2 = 20;							// temp2=10; 开始本来这里定义为10，根据实际测试修改，曾军20221227
		ErrFlag.LineSensorFault = 1;		// 传感器故障报警
	}
	else
	{
		ErrFlag.LineSensorFault = 0;
	}

	mDutyCycle = temp2 / temp1;
	if(ErrFlag.LineSensorFault == 1)		// 故障时，模拟制动踏板踩下，刹车，20221227
	{
		mDutyCycle = 1.0 - mDutyCycle;		// 此语句主要用于磁铁标定输出反的时候，20220212
	}
	PWMInAD_Filter.Input = mDutyCycle;
	BurrFilter((BURR_FILTER_STRUCT *)&PWMInAD_Filter);	// 此滤波加入，可解决采样信号偶尔波动，导致电机误动作的情况，曾军20201024

	tmp = PWMInAD_Filter.Output * 100;		// 占空比，单位%

	if(tmp < PedalZero_G)
	{
		count++;
		if(count >= 10)
		{
			if(tmp < PedalZero_G)
			{
				g_motorControl.hal3930.result[0].duty_cycle = tmp;
			}
		}
	}
	else
	{
		count = 0;
		g_motorControl.hal3930.result[0].duty_cycle = tmp;
	}
}


/***************************************************************
 函数名称： void PWMIn_Control_init(void)
 输入变量：
 输出变量：
 函数注释：用在初始化过程中，目的是上电时检测零初始状态的占空比，以便与EEPROM
 记录的作对比，并且把此作为控制的目标值，目前还未在EEPROM里写入该值，待后期写
 入，曾军20221130
 ***************************************************************/
void PWMIn_Control_init(void)
{
    static float32 temp1 = 0;			// PWM周期
    static float32 temp2 = 0;			// PWM高电平
    static float32 mDutyCycle = 0;		// PWM占空比

    hal3930_1Handler(&g_motorControl.hal3930);
	temp1 = (float32)g_motorControl.hal3930.result[0].preiod;
	temp2 = (float32)g_motorControl.hal3930.result[0].duty;
	if((temp1==0)&&(temp2==0))
	{
		temp1 = 996;	//不踩踏板时的踏板位置输出值
		temp2 = 163;
		ErrFlag.LineSensorFault = 1;		// 传感器故障报警
	}
	mDutyCycle = temp2 / temp1;
//	mDutyCycle = 1-mDutyCycle;		// 此语句主要用于磁铁标定输出反的时候，20220212

	g_motorControl.hal3930.result[0].duty_cycle = mDutyCycle * 100;		// 占空比，单位%
}

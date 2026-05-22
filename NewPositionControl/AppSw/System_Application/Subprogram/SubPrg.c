/******************************************************************************

                  版权所有 (C), 2020-2030, 重庆和天电子科技有限公司

 ******************************************************************************
  文 件 名  : SubPrg.c
  版 本 号  : V1.0.0
  作    者    :
  生成日期 : 2022年12月03日
  最近修改 :
  功能描述 : 主程序中调用的大的模块函数

  函数列表 :

  修改历史 :
  1.日    期  :
  2.作    者  :
    修改内容   :

******************************************************************************/

/*****************************************************************************/
/*----------------------------------包含头文件--------------------------------*/
/*****************************************************************************/
#include "SubPrgInclude.h"

/****************************************************************
	线性插值计算程序
*****************************************************************/
void LineCalc(LINE_STRUCT *p)
{
//	if((p->x1 >= 0) && (p->x2 >= 0)&&(p->y1 >= 0)&& (p->y2 >= 0)&&(p->x1 <= p->x2)&&(p->y1 <= p->y2))
//	{
		p->y = (p->x - p->x2)/(p->x1 - p->x2) * p->y1 + (p->x - p->x1)/(p->x2 - p->x1) * p->y2;
//	}
}

/****************************************************************
	线性插值计算程序， 电机圈数改为0.5圈
*****************************************************************/
float32 PWMinLineCalc05(float32 Revolutions, const float32 *p, uint16 len)
{
    uint16 i;
    LINE_STRUCT PWM_IN_Line = LINE_STRTUCT_DEFALUTS;        /*结构体线性赋值 */

    for (i = 1; i < len; i++)
    {
        if (Revolutions < (0.5 * i))	// 假设Revolutions = 3.4，那么i = 7;
            break;
    }
    if (i >= len)  // 到达最终
    {
        i = len - 1;
    }

    PWM_IN_Line.mode = 0;
    PWM_IN_Line.x1 = ((float32)i - 1.0) * 0.5;		// x1 = 3;
    PWM_IN_Line.y1 = *(p + i - 1);					// y1 = -0.32;
    PWM_IN_Line.x2 = (float32)i * 0.5;				// x2 = 3.5;
    PWM_IN_Line.y2 = *(p + i);						// y2 = -0.36;
    PWM_IN_Line.x = Revolutions;					// x = 3.4;因圈数改为0.5圈所以在这里乘以2
    PWM_IN_Line.calc(&PWM_IN_Line);

    return (PWM_IN_Line.y);
}


/****************************************************************
	线性插值计算程序，电机圈数为1圈
*****************************************************************/
float32 PWMinLineCalc(float32 Revolutions, const float32 *p, uint16 len)
{
    uint16 i;
    LINE_STRUCT PWM_IN_Line = LINE_STRTUCT_DEFALUTS;        /*结构体线性赋值 */

    for (i = 1; i < len; i++)
    {
        if (Revolutions < i)
            break;
    }
    if (i >= len)  // 到达最终
    {
        i = len - 1;
    }

    PWM_IN_Line.mode = 0;
    PWM_IN_Line.x1 = (i - 1);
    PWM_IN_Line.y1 = *(p + i - 1);
    PWM_IN_Line.x2 = i;
    PWM_IN_Line.y2 = *(p + i);
    PWM_IN_Line.x = Revolutions;
    PWM_IN_Line.calc(&PWM_IN_Line);

    return (PWM_IN_Line.y);
}


float32 OverTempTorqueLineCalc(float32 MOSTemp, const float32 *p, uint16 len)
{
    uint16 i;
    LINE_STRUCT OverTempTorque = LINE_STRTUCT_DEFALUTS;        /*结构体线性赋值 */

    for (i = 1; i < len; i++)
    {
        if (MOSTemp < (75.0 + 5.0 * i))			// 假设MOSTemp = 84，i = 2
            break;
    }
    if (i >= len)  // 到达最终
    {
        i = len - 1;
    }

    OverTempTorque.mode = 0;
    OverTempTorque.x1 = ((float32)i - 1.0) * 5.0 + 75.0;	// x1 = 80
    OverTempTorque.y1 = *(p + i - 1);						// y1 = -2.1
    OverTempTorque.x2 = (float32)i * 5.0 + 75.0;			// x2 = 85
    OverTempTorque.y2 = *(p + i);							// y2 = -2.0
    OverTempTorque.x = MOSTemp;							// x = 84
    OverTempTorque.calc(&OverTempTorque);

    return (OverTempTorque.y);
}


/****************************************************************
	剔除毛刺滤波处理程序
*****************************************************************/
void BurrFilter(BURR_FILTER_STRUCT * filter)
{
	float32 	m_Deta;

	m_Deta = fabsf((filter->Input) - (filter->Output));	//求出输入与输出的差值 曾军
	if(m_Deta > filter->Err)				//判定这个差值是否大于设定的误差 曾军
	{
		filter->Err = filter->Err * 2.0;	//如果大于这个误差，就把误差放大 2 倍  曾军
	}
	else
	{
		filter->Output = filter->Input;		//如果差值小于或等于设定的误差，输出就等于输入 曾军
	  	if(m_Deta < (filter->Err * 0.5 ))	//再次判定差值是否小于误差的 1/2 曾军
		{
			filter->Err = filter->Err * 0.5;//如果差值小于误差的 1/2，误差值就缩小 1/2 曾军
		}
	}
	filter->Err = (filter->Err > filter->Max)?filter->Max:filter->Err;
	//如果误差大于最大值，取最大值，否则取误差当前值

	filter->Err = (filter->Err < filter->Min)?filter->Min:filter->Err;
	//如果误差小于最小值，取最小值，否则取误差当前值
}



float32 constrain_float32(float32 amt, float32 low, float32 high)
{
    return ((amt)<(low)?(low):((amt)>(high)?(high):(amt)));
}

/************************************************************************************
 * Function Name  :
 * Description    : 一阶低通滤波器
 * Input          :
 * Output         :
 * Return         :
 * filterCoeff=(2*pi*CutoffFreq*Ts)/((2*pi*CutoffFreq*Ts)+1)
 * 			  =Ts/(Ts+1/(2*pi*CutoffFreq))=1/(1+1/(2*pi*CutoffFreq*Ts))
 ************************************************************************************/
float32 LowPass_filter(float32 sample_input, float32 cutoff_freq, float32 dt, LowPassFilter_T *localDW)
{
	float32 filterCoefficient;	// 滤波系数
	float32 Output;				// 滤波输出
	float32 rc;					// RC

//	static  float32 UnitDelay_DSTATE = 0;	// 上一次的输出值，必须定义的结构体全局变量，便于不同的函数调用。
//	float32 sample_input;		// 采样输入值
//	float32 dt;					// 采样周期
//	float32 cutoff_freq;		// 截止频率，单位Hz

	if((cutoff_freq<=0)||(dt<=0))
	{
		Output = sample_input;
		return Output;
	}
	rc = 1.0f/(2.0f*M_PI_F*cutoff_freq);
	filterCoefficient = constrain_float32(dt/(dt+rc),0.0f,1.0f);	// 计算滤波系数，同时限幅
	Output = sample_input * filterCoefficient + (1-filterCoefficient) * localDW->UnitDelay_DSTATE;
	localDW->UnitDelay_DSTATE = Output;

	return Output;
}



/***************************************************************
 函数名称： void AD_Average(uint16 *AD_Data, uint8 ADin_number)
 输入变量： void
 输出变量： unsigned int *AD_Data
 函数注释： 采集信号做去最大最小值均值滤波
***************************************************************/
void Input_Average(float32 *Data, uint16 input_number)
{
	float32 Min;
	float32 Max;
	uint8  i;

	if(input_number ==7)
	{
		Min =  *Data;
		Max =  *Data;

  /***********************************************************
                        取采集最大最小值
  ***********************************************************/
		for(i=1;i<7;i++)
		{
			if (*(Data+i)<Min)
			{
				Min=*(Data+i);
			}
			else
			{
				if(*(Data+i)>Max)
				{
					Max=*(Data+i);
				}
			}
		}
		*(Data+7) = 0;

  /***********************************************************

                      去最大最小值均值滤波
  ***********************************************************/
		for(i=0;i<7;i++)
		{
			*(Data+7) = *(Data+7) + *(Data+i);
		}
		*(Data+7) = (*(Data+7) - Min - Max) / 5.0;
	}
}

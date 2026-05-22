/******************************************************************************

                  版权所有 (C), 2020-2030, 重庆和天电子科技有限公司

 ******************************************************************************
  文 件 名  : SubPrgInclude.h
  版 本 号  : V1.0.0
  作    者    :
  生成日期 : 2022年12月03日
  最近修改 :
  功能描述 : 该文件是通用子程序模块程序的头文件

  函数列表 :

  修改历史 :
  1.日    期  :
  2.作    者  :
    修改内容   :

******************************************************************************/

#ifndef SUBPRG_INCLUDE_H
#define SUBPRG_INCLUDE_H


/*****************************************************************************/
/*----------------------------------包含头文件--------------------------------*/
/*****************************************************************************/
#include "Platform_Types.h"
#include "math.h"



#define M_PI_F  3.14159265358979


/************************************************************
	结构定义
************************************************************/

typedef struct BURR_FILTER_STRUCT_DEF{					
	float32 	Input;			//本次采样数据
	float32		Output;			//当前使用数据
	float32 	Err;			//偏差限值
	float32  	Max;			//最大偏差值
	float32  	Min;			//最小偏差值
}BURR_FILTER_STRUCT;//去除毛刺滤波处理的数据结构

typedef struct CUR_LINE_STRUCT_DEF{					
	float32		FilterTime;		//滤波级别
	float32 	Input;			//本次输入数据
	float32		Output;			//本次预测数据
	float32		Data[16];		//保留历史数据（最多8ms数据）	//数组长度为16个数据  曾军
}CUR_LINE_STRUCT_DEF;//曲线拟合相关的数据结构

typedef struct FILTER1ST_New_STRUCT_DEF{
	float32     Input;                  //本拍输入值
	float32     InputLast;		        //前一拍输入值
	float32		Out;				    //前一拍输出值
	float32     Filtime;		        //滤波时间常数,单位ms
	sint32    Total;                  // 余数
}FILTER1ST_New_STRUCT; //一阶惯性滤波用的数据结构，用于int型数据


//======================================================================
// 两点(x1,y1), (x2,y2), 求第三点(x, y)的y
// 请确保: x1 < x2
typedef struct
{
    void (*calc)(void *);     // Pointer to calculation functon

    uint16 mode;               // 1，表示x和y不限幅；0，限幅

    float32 x1;
    float32 y1;                 // (x1,y1)
    float32 x2;
    float32 y2;                 // (x2,y2)

    float32 x;                  // 需要求解点(x,y)的x, 输入
    float32 y;                  // 需要求解点(x,y)的y, 输出
} LINE_STRUCT;					// 曾军 20201120

#define LINE_STRTUCT_DEFALUTS       \
{                                   \
	(void (*)(void *))LineCalc      \
}
//(void (*)(void *))LineCalc     // 上面这个计算线性插值的，如果在车上验证出问题，就换成下面这个，下面这个是之前验证可以的，曾军20220124
//(void *)LineCalc		// 返回地址，经验证，这两个语句结果是一样的，但下面这个好理解一些，曾军20220124


typedef struct
{
	float32 UnitDelay_DSTATE;             // 上一次低通滤波输出的值
} LowPassFilter_T;


/************************************************************
	基本函数定义和引用
************************************************************/
extern void BurrFilter(BURR_FILTER_STRUCT * filter);

extern void LineCalc(LINE_STRUCT *p);
extern float32 PWMinLineCalc(float32 Revolutions, const float32 *p, uint16 len);
extern float32 PWMinLineCalc05(float32 Revolutions, const float32 *p, uint16 len);
extern float32 OverTempTorqueLineCalc(float32 MOSTemp, const float32 *p, uint16 len);
extern float32 LowPass_filter(float32 sample_input, float32 cutoff_freq, float32 dt, LowPassFilter_T *localDW);
extern float32 constrain_float32(float32 amt, float32 low, float32 high);
extern void Input_Average(float32 *Data, uint16 input_number);


#endif

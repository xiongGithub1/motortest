#ifndef _MAIN_PROGRAM_H_
#define _MAIN_PROGRAM_H_

#include "MotorControl.h"

/*----------------------------------------------*
 * 宏定义                                   *
 *----------------------------------------------*/
#define C_TIME_05MS   50000		// 系统时钟为200MHz，但是该应用是进行了2分频，因此周期为10ns，10*50000=500000ns=0.5ms




/*----------------------------------------------*
 * 结构体定义                                   *
 *----------------------------------------------*/
/*==============计算各模块运行间隔时间或运行时间================*/
typedef struct
{
    uint32 time1;
    uint32 time2;
    float32 detatime;
} sDeta_Time;

typedef struct
{
     sDeta_Time MainWhileTime;			// 主循环时间
     sDeta_Time TorqueCall;
     sDeta_Time FocTime;
     sDeta_Time ObserverTime;
     sDeta_Time STMTime;
     sDeta_Time MotorCallTime;
     sDeta_Time CAN9252TransmitTime;
     sDeta_Time FOCPWMADCTime;
     sDeta_Time Tle5012SPITime;
     sDeta_Time VadcTime;
     sDeta_Time VadcScanTime;
     sDeta_Time SpeedTime;
     sDeta_Time CANhandle;
     sDeta_Time CANfalutHandle;
     sDeta_Time	CoastingTorqueCal;		// 滑行扭矩计算时间
     sDeta_Time FPtSense;
     sDeta_Time MotorReset;
     sDeta_Time MTPAtime;
} Deta_Time;

typedef struct
{
	uint8 NmiTrapFault;								// 陷阱故障标志，主要是TLF35584复位请求,正常情况下为0
	uint8 LineSensorFault;							// 传感器故障报警
	uint8 selfCheckFault;							// 自检故障
	uint8 tle9180Fault;
	uint8 tle5012Fault;
	uint8 ptic7218Fault;
	uint8 FocOverCurrent;
	T3Phase	pwmFault;
	uint8 BemfFault;
	uint8 CAN0_node0Fault;
} Err_Flag;


/*----------------------------------------------*
 * 全局变量定义                                   *
 *----------------------------------------------*/
extern Deta_Time DetaTime;  						// 计算各模块需要多久时间才能执行一次，曾军20210128
extern Err_Flag ErrFlag;




extern uint32 g_LoopFlag;
extern uint32 g_BaseTime;
/*----------------------------------------------*
 * 外部函数原型说明                             *
 *----------------------------------------------*/
extern void MainProgram(void);


#endif

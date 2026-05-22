/*****************************************************************************/
/*----------------------------------包含头文件--------------------------------*/
/*****************************************************************************/
#include "Cpu0_Main.h"
#include "Main_Program.h"
#include "stm.h"
#include "McmCanFunctions.h"
#include "LinerSolenoidControl.h"
#include "PmsmFoc_Functions.h"
#include "hal3930.h"
#include <testfiles/UpperComputerData.h>

/*----------------------------------------------*
 * 全局变量                                     *
 *----------------------------------------------*/
Deta_Time DetaTime;
Err_Flag ErrFlag;

uint32 g_LoopFlag;
uint32 g_BaseTime;

/*----------------------------------------------*
 * 内部函数原型说明                             *
 *----------------------------------------------*/

/*----------------------------------------------*
 * 函数体实现                                   *
 *----------------------------------------------*/

void MainProgram(void)
{
	DetaTime.MainWhileTime.time1 = Stm_GetSystemClock();
	DetaTime.MainWhileTime.detatime = DetaTime.MainWhileTime.time1 - DetaTime.MainWhileTime.time2;
	DetaTime.MainWhileTime.time2 = DetaTime.MainWhileTime.time1;
	Tpic7218_IsNeedChangeLinerSolenoidPwmF();
	hal3930_1Handler(&g_motorControl.hal3930);
	hal3930_2Handler(&g_motorControl.hal3930);
//	captureCardDataeRceptionF();
	PmsmFoc_PFT183_ADC_Trigger(); /* software trigger ADC transition */
	PmsmFoc_getRawFPT183Values(&g_motorControl.fptSense);
	/* CAN bus shutdown processing  */
//	CAN0node0_B0Handler();

}


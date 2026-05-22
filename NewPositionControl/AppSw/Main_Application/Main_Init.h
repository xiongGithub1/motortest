/*
 * Main_Init.h
 *
 *  Created on: 2023.11.22
 *      Author: zhaopinyong
 */

#ifndef MAIN_INIT_H_
#define MAIN_INIT_H_

#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "Bsp.h"


typedef struct
{
    float32 sysFreq;                /**< \brief Actual SPB frequency */
    float32 cpuFreq;                /**< \brief Actual CPU frequency */
    float32 pllFreq;                /**< \brief Actual PLL frequency */
    float32 stmFreq;                /**< \brief Actual STM frequency */
    float32 gtmFreq;                /**< \brief Actual GTM frequency */
    float32 gtmCls0Freq;
} AppInfo;

/** \brief Application information */
typedef struct
{
    AppInfo info;                               /**< \brief Info object */
} App_Cpu0;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
IFX_EXTERN App_Cpu0 g_AppCpu0;

extern void MainInit(void);
extern void Peripherals_init(void);
extern boolean OtherChips_init(void);
extern void RunParameter_init(void);

#endif /* MAIN_INIT_H_ */

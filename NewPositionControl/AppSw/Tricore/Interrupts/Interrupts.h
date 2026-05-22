/*
 * PmsmFoc_Interrupts.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_INTERRUPTS_H_
#define PMSMFOC_INTERRUPTS_H_

#include "Ifx_Types.h"
#include "IfxCpu.h"

#include "PmsmFoc_Functions.h"
#include "PmsmFoc_UserConfig.h"
#include "ConfigurationIsr.h"
#include "Gtm_Init.h"
#include "hal3930.h"
#include "PmsmFoc_StateMachine.h"
#include "McmCanFunctions.h"
#include "TLF35584.h"
#include "PmsmFoc_FPT183Sense.h"
#include "Configuration.h"
#include "McmCanFunctions.h"
#include "PmsmFoc_InitTLE5012.h"
#include "PmsmFoc_InitTPIC7218.h"
#include "PmsmFoc_InitTLF35584.h"
#include "Gpt12.h"
#include "PmsmFoc_SpdControl.h"
#include "PmsmFoc_PositionControl.h"
#include "PmsmFoc_PressureControl.h"
#include "TAS2143.h"
#include "Core_DTS.h"
#include "Main_Program.h"
#include <testfiles/MotorTurnsAndPressure.h>
#include <testfiles/powerOnMotorReset.h>
#include <testfiles/CloseloopPressure.h>
#include <testfiles/UpperComputerData.h>
#endif /* PMSMFOC_INTERRUPTS_H_ */

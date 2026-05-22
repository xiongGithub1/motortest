/*
 * Oscillator_Watchdog.c
 * Function: The MCU crystal monitor has an error generating an SMU alarm
 *  Created on: 2023.11.18
 *      Author: zhaopinyong
 */

#include "Oscillator_Watchdog.h"
#include "IfxSmu.h"
#include "IfxSrc.h"
#include "IfxCpu.h"
#include "Core_DTS.h"
#include "Configuration.h"
#include "ConfigurationIsr.h"

void Oscillator_Watchdog_init(void)
{
    uint16 endinitSfty_pw;
    /*get the watch-dog passwords for usage with this function*/
    endinitSfty_pw = IfxScuWdt_getSafetyWatchdogPasswordInline();
    /* Reset Safety ENDINIT, SCU_CCUCON registers are protected*/
    IfxScuWdt_clearSafetyEndinitInline(endinitSfty_pw);
    SCU_OSCCON.B.OSCVAL = 5;
    SCU_OSCCON.B.OSCRES = 1;
    IfxScuWdt_setSafetyEndinitInline(endinitSfty_pw);

    IfxSmu_clearAlarmStatus(IfxSmu_Alarm_SCU_OS_CClockFrequencyOutOfRange);
}

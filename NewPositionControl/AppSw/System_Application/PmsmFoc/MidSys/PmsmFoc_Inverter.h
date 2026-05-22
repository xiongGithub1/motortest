/*
 * PmsmFoc_Inverter.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_INVERTER_H_
#define PMSMFOC_INVERTER_H_

#include "Ifx_Types.h"
#include "PmsmFoc_InitTLE9180.h"
#include "IfxGtm_Tom_PwmHl.h"
#include "IfxGtm_Atom_PwmHl.h"
#include "IfxGtm_Trig.h"
#include "IfxStdIf_Timer.h"
#include "IfxGtm_Tom_Dtm_PwmHl.h"
#include "IfxGtm_Atom_Dtm_PwmHl.h"

#include "PmsmFoc_FPT183Sense.h"
#include "PmsmFoc_CurrentThreeshuntSense.h"
#include "PmsmFoc_TempBatterySense.h"
#include "PmsmFoc_UserConfig.h"
#include "hal3930.h"

 /** Inverter status  */
typedef enum
{
    Inverter_Status_noFault= 0,    /**< \brief No Fault  */
    Inverter_Status_FaultU= 1,     /**< \brief Fault with phase U */
    Inverter_Status_FaultV= 2,     /**< \brief Fault with phase V */
    Inverter_Status_FaultW= 3      /**< \brief Fault with phase W */
} InverterStatus;

/** \brief Structure for three phase PWM output configuration and handling
 */
typedef struct
{
    Ifx_TimerValue      pwmOnTimes[3];      /**< \brief PWM on time for 3 phases */
    float		 		pwmMinTimes;
    Ifx_TimerValue		pwmMinTimesMax;
    Ifx_TimerValue		pwmMinTimesMin;
    Ifx_TimerValue      adcTrigerPoint;     /**< \brief ADC trigger point */
} Pwm3PhaseOutput;


/** @brief Inverter object definition.
 */
typedef struct
{
    Pwm3PhaseOutput         pwm3PhaseOutput;        /**< \brief PWM output object */
    InverterStatus          status;                 /**< \brief Current fault status from inverter */
}Inverter;

#endif /* PMSMFOC_INVERTER_H_ */

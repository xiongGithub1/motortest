/*
 * PmsmFoc_UserConfig.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_USERCONFIG_H_
#define PMSMFOC_USERCONFIG_H_


#include <Ifx_Types.h>
#include "IfxGtm_reg.h"
#include "IfxGtm_Trig.h"
#include "IfxPort.h"
#include "Bsp.h"
#include "IfxGtm_Tom_Timer.h"
#include "IfxGtm_Tom_PwmHl.h"

#define		ANGLE_COMPENSATION_EN   	 0
#define	    CURRENT_PID_IDEAL_EN		 1

#define USER_INVERTER_PWM_FREQ_HZ        10000


IFX_EXTERN const IfxGtm_Tom_ToutMapP       ccx[3];
IFX_EXTERN const IfxGtm_Tom_ToutMapP       coutx[3];
IFX_EXTERN const IfxGtm_Atom_ToutMapP      ccx_Atom[3];
IFX_EXTERN const IfxGtm_Atom_ToutMapP      coutx_Atom[3];
IFX_EXTERN const IfxGtm_Atom_ToutMapP      tle5012_trig[1];
IFX_EXTERN const IfxGtm_Atom_ToutMapP      adc_trig[1];
IFX_EXTERN const IfxGtm_Atom_ToutMapP      asc_trig[1];

/** \brief Used GTM Configuration  */
#define GTM_TOM_WITH_DTM_USED                          (1U)
#define GTM_ATOM_WITH_DTM_USED                         (2U)
#define GTM_USED                            GTM_ATOM_WITH_DTM_USED
                                            /*
                                             * 1. GTM_TOM_WITH_DTM_USED
                                             * 2. GTM_ATOM_WITH_DTM_USED
                                             */

/** \brief Position Sensor Type  */
#define ENCODER						        (1U)
#define RESOLVER						    (2U)
#define HALL							    (3U)
#define SENSORLESS						    (4U)
#define TLE5012B							(5U)
#define TAS2XXX  							(6U)
#define HFI	  								(7U)
#define HFI_TAS2XXX							(8U)
//#define POSITION_SENSOR_TYPE               	TAS2XXX
#define POSITION_SENSOR_TYPE               	TLE5012B
											/*
											 * 1. ENCODER
											 * 2. RESOLVER
											 * 3. HALL
											 * 4. SENSORLESS
											 * 5. xGMR
											 */

#define TAS2XXX_ZERO_EN                     (1)
#define TLE5012_REF_TEST					(1)
#define TAS2XXX_REF_TEST					(1)

#define SPEED_PRESSURE_CLOSE_LOOP			(1)

#define I_GAIN_15_71   						(15.7)
#define I_GAIN_19_56   						(19.56)
#define I_GAIN_23_35   						(23.35)
#define I_GAIN_26_90   						(26.9)
#define I_GAIN_30_81   						(30.81)
#define I_GAIN_34_45   						(34.45)
#define I_GAIN_38_13   						(38.13)
#define I_GAIN_83_19   						(83.19)
#define USER_INVERTER_PHASECURSENSE_I_GAIN              I_GAIN_15_71
#define USER_INVERTER_PHASECURSENSE_I_OFFSET            (10)
#define USER_INVERTER_PHASECURSENSE_I_MAX               (10)
#define USER_INVERTER_PHASECURSENSE_I_MIN               (10)
#define USER_INVERTER_PHASECURSENSE_V_GAIN              (10)
#define USER_INVERTER_PHASECURSENSE_V_OFFSET            (10)

#define HF_EN								(0)
#define HF_SQUARE_FOUR_CYCLE_SINGLE			(1)
#define HF_SQUARE							(2)
#define HF_TYPE								HF_SQUARE

#endif /* PMSMFOC_USERCONFIG_H_ */

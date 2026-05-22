/*
 * PmsmFoc_CurrentThreeShuntSense.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_CURRENTTHREESHUNTSENSE_H_
#define PMSMFOC_CURRENTTHREESHUNTSENSE_H_

#include "PmsmFoc_SensorAdc.h"


#define ADC_REF_V                   (float)(5.0f)
#define VBUS_UP_RES                 (float)(68.0f)
#define VBUS_DOWN_RES               (float)(10.0f)
//#define VBUS_CONVERSION_FACTOR      (float)(ADC_REF_V*(VBUS_UP_RES+VBUS_DOWN_RES)/VBUS_DOWN_RES/4095.0f)
#define VBUS_CONVERSION_FACTOR		0.0095238095238095

#define SAMPLE_RES                  (double)(0.0025f)
#define AMP_GAIN                    (double)(15.71f)  	/* Modify the value according to phaseCurrentSense->curVO1.gain */
#define SAMPLE_CURR_CON_FACTOR      0.0310885097645123 //(double)(ADC_REF_V/4095.0f/AMP_GAIN/SAMPLE_RES)

/** @brief Calibration data.
 */
typedef struct
{
    sint32 curVO1;                      /**< \brief Current phase A raw sum */
    sint32 curVO2;                      /**< \brief Current phase B raw sum */
    sint32 curVO3;                      /**< \brief Current phase C raw sum */
    sint32 curINV;                      /**< \brief Volatile INV raw sum */

    sint32 offsetV01;                   /**< \brief Offset if BridgeDriver has a seperate Offset output like: TLE9180;*/
    sint32 offsetV02;                   /**< \brief Offset if BridgeDriver has a seperate Offset output like: TLE9180;*/
    sint32 offsetV03;                   /**< \brief Offset if BridgeDriver has a seperate Offset output like: TLE9180;*/
    sint32 count;                       /**< \brief Calibration index */
} PhaseCurrentSense_Calibration;

typedef struct
{
    PmsmFoc_SensorAdc                curVO1;
    PmsmFoc_SensorAdc                curVO2;
    PmsmFoc_SensorAdc                curVO3;
    PmsmFoc_SensorAdc                curVRO;
    PmsmFoc_SensorAdc                curINV;
    PhaseCurrentSense_Calibration    calibration;
}PhaseCurrentSense;

/** /brief
 *
 * /param phaseCurrentSense Reference to structure that contains instance data members
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_EXTERN void PmsmFoc_PhaseCurrentSense_init(PhaseCurrentSense* const phaseCurrentSense);
/** /brief
 *
 * /param phaseCurrentSense Reference to structure that contains instance data members
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_EXTERN void PmsmFoc_PhaseCurrentSense_getRawPhaseCurrentValues(PhaseCurrentSense* const phaseCurrentSense);
/** /brief
 *
 * /param phaseCurrentSense Reference to structure that contains instance data members
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_EXTERN float32 PmsmFoc_PhaseCurrentSense_updateAnalogInput(PmsmFoc_SensorAdc* const phaseCurrentCh);

IFX_EXTERN void PmsmFoc_CurrentThreeShunt_Software_Trigger(void);

#endif /* PMSMFOC_CURRENTTHREESHUNTSENSE_H_ */

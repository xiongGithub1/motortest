/*
 * TAS2143.h
 *
 *  Created on: 2023Äê10ÔÂ25ÈÕ
 *      Author: zhaopinyong
 */

#ifndef TAS2143_H_
#define TAS2143_H_

#include "Ifx_AngleTrkF32.h"
#include "Edsadc/Edsadc/IfxEdsadc_Edsadc.h"
#include "Gtm/Std/IfxGtm_Tim.h"
#include "_PinMap/IfxGtm_PinMap.h"
#include "Ifx_Cfg.h"


#ifndef IFXEDSADC_RDC_CFG_PRE_OBSERVER_CORRECTION
#define IFXEDSADC_RDC_CFG_PRE_OBSERVER_CORRECTION (1)
#endif

#ifndef IFXEDSADC_RDC_CFG_DEBUG
#define IFXEDSADC_RDC_CFG_DEBUG                   (1)
#endif

typedef struct
{
    sint32 					angleTas2143;
    sint32					angleIntegral;
    sint32					angleIntegral1;
    sint32					angleOut;
    sint32					angleOld;
    sint32			        angleErr;
    sint32					angleDiff;
    sint16					count;
    uint8					countFlag;
}AngleHandle;

typedef struct
{
    Ifx_AngleTrkF32 		angleTrk;
    AngleHandle				angleHandle;
    Ifx_LowPassPt1F32       cosLpf;
    Ifx_LowPassPt1F32       sinLpf;
    sint16          		sinIn;
    sint16          		cosIn;
    float32         		updatePeriod;
    float32         		groupDelay;
    float32					angleCorrection;
    uint8            		signPeriod;
    uint8					mechanicalZeroFlag;

}TAS2143;

typedef struct
{
    struct
    {
        float32               kp;                      /**< \brief Observer proportional gain */
        float32               ki;                      /**< \brief Observer integral gain */
        float32               kd;                      /**< \brief Observer differential gain */
        float32               speedLpfFc;              /**< \brief Cut-off frequency of speed low-pass filter (in Hertz). */
        float32               inputLpfFc;              /**< \brief Cut-off frequency of input (cos, sin) low-pass filter (in Hertz). If 0, the filter is disabled */
        float32               errorThreshold;          /**< \brief Threshold of error value in the tracking loop (in radian) */
        float32               userTs;                  /**< \brief Sampling period of the application */
        sint32                sqrAmplMax;              /**< \brief Maximum value for square of signal amplitudes */
        sint32                sqrAmplMin;              /**< \brief Minimum value for square of signal amplitudes */
        uint16                periodPerRotation;       /**< \brief Number of electrical periods per mechanical rotation */
        boolean               reversed;                /**< \brief TRUE: reversed direction, FALSE: straight direction */
        sint32                resolution;              /**< \brief Sensor resolution */
        IfxStdIf_Pos_RawAngle offset;
    }tracker;
}Rdc_Config;

extern Rdc_Config G_Rdc_Config;

extern void TAS2143_init(TAS2143* tas2143);
extern void TAS2143_update(TAS2143* tas2143);

#endif /* TAS2143_H_ */

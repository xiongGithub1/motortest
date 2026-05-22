/*
 * TAS2143.c
 *
 *  Created on: 2023Äê10ÔÂ25ÈÕ
 *      Author: zhaopinyong
 */

#include "TAS2143.h"
#include "Configuration.h"
#include "ConfigurationIsr.h"
#include "EDSADC.h"
#include "Ifx_Types.h"
#include "IfxEdsadc_Edsadc.h"
#include "EDSADC.h"
#include "LED.h"

Rdc_Config G_Rdc_Config;


void tas2143_Handler(TAS2143* tas2143)
{
	Ifx_EDSADC *edsadc = &MODULE_EDSADC;

	tas2143->cosIn = IfxEdsadc_getMainResult(edsadc, 0);
	tas2143->sinIn = IfxEdsadc_getMainResult(edsadc, 1);
}

void TAS2143_init(TAS2143* tas2143)
{
	 /* Initialise input sin and cosine filter */
    {
        Ifx_LowPassPt1F32_Config cfg;
        Ifx_LowPassPt1F32_initConfig(&cfg);
        cfg.cutOffFrequency = G_Rdc_Config.tracker.inputLpfFc;
        cfg.samplingTime = G_Rdc_Config.tracker.userTs;

        Ifx_LowPassPt1F32_init(&tas2143->cosLpf, &cfg);
        Ifx_LowPassPt1F32_init(&tas2143->sinLpf, &cfg);
    }

    /* Initialise angle-tracking observer */
    {
        Ifx_AngleTrkF32_Config atoConfig;
        Ifx_AngleTrkF32_initConfig(&atoConfig, &(tas2143->sinIn), &(tas2143->cosIn));

        atoConfig.offset            = G_Rdc_Config.tracker.offset;
        atoConfig.speedLpfFc        = G_Rdc_Config.tracker.speedLpfFc;
        atoConfig.reversed          = G_Rdc_Config.tracker.reversed;
        atoConfig.errorThreshold    = G_Rdc_Config.tracker.errorThreshold;
        atoConfig.sqrAmplMax        = G_Rdc_Config.tracker.sqrAmplMax;
        atoConfig.sqrAmplMin        = G_Rdc_Config.tracker.sqrAmplMin;
        atoConfig.periodPerRotation = G_Rdc_Config.tracker.periodPerRotation;

        atoConfig.kp                = G_Rdc_Config.tracker.kp;
        atoConfig.ki                = G_Rdc_Config.tracker.ki;
        atoConfig.kd                = G_Rdc_Config.tracker.kd;
        atoConfig.resolution        = G_Rdc_Config.tracker.resolution;

        Ifx_AngleTrkF32_init(&(tas2143->angleTrk), &atoConfig, G_Rdc_Config.tracker.userTs);
    }
}


void TAS2143_update(TAS2143* tas2143)
{
    float32 angleOut;
    float32 speedEst;
    float32 angleCorrection;

    if (Ifx_LowPassPt1F32_isValid(&tas2143->sinLpf))
    {
    	tas2143->sinIn = Ifx_LowPassPt1F32_do(&tas2143->sinLpf, IfxEdsadc_getMainResult(&MODULE_EDSADC, 0));
    	tas2143->cosIn = Ifx_LowPassPt1F32_do(&tas2143->cosLpf, IfxEdsadc_getMainResult(&MODULE_EDSADC, 1));
    }
    else
    {
		tas2143->cosIn = IfxEdsadc_getMainResult(&MODULE_EDSADC, 0);
		tas2143->sinIn = IfxEdsadc_getMainResult(&MODULE_EDSADC, 1);
    }

    /* previous estimated speed */
    speedEst = Ifx_AngleTrkF32_getLoopSpeed(&(tas2143->angleTrk));
    angleCorrection = tas2143->angleCorrection;

    {
        sint16 sinIn = tas2143->sinIn;
        sint16 cosIn = tas2143->cosIn;

        /* tracking observer (note: atan2 lookup function is available inside) */
        Ifx_AngleTrkF32_step(&(tas2143->angleTrk), sinIn, cosIn, angleCorrection);
        Ifx_AngleTrkF32_updateStatus(&(tas2143->angleTrk), sinIn, cosIn);
    }

    /* final speed output estimation */
    {
#if IFX_CFG_ANGLETRKF32_SPEED_FILTER
		// Filter speed:
		tas2143->angleTrk.speedRPM = tas2143->angleTrk.speedLpf.out * 9.5493 / (float32)tas2143->angleTrk.base.periodPerRotation;
#else
		tas2143->angleTrk.speedRPM = tas2143->angleTrk.speedEstB * 9.5493 / (float32)tas2143->angleTrk.base.periodPerRotation;
#endif
    }

#if IFXEDSADC_RDC_CFG_PRE_OBSERVER_CORRECTION != 0
    angleOut = tas2143->angleTrk.angleEst;
#else
    angleOut = tas2143->angleTrk.angleEst + angleCorrection;
#endif

    /* final angle output estimation */
    {
        Ifx_AngleTrkF32_PosIf *base        = &(tas2143->angleTrk).base;
        IfxStdIf_Pos_RawAngle  newPosition = (IfxStdIf_Pos_RawAngle)(angleOut * (base->resolution / 2) / IFX_PI);
        newPosition       = (newPosition + base->offset) & (base->resolution - 1);
        base->rawPosition = newPosition;
    }


}







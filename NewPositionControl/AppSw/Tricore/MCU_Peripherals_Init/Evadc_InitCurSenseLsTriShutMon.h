/*
 * Evadc_InitCurSenseLsTriShutMon.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef EVADC_INITCURSENSELSTRISHUTMON_H_
#define VADC_INITCURSENSELSTRISHUTMON_H_

#include "Evadc_Init.h"
#include "ConfigurationIsr.h"
#include "PmsmFoc_Functions.h"

/** /brief
 * This function initialize the ADC channels for the ADC current measurements
 * with below topology
 * Three phase current sense with (per phase) low-side shunt resistors.
 * AN4/1    EVADCG0.CH4/VO1(I_U)  CH1/VRO   Queue0
 * AN20/17  EVADCG2.CH4/VO2(I_V)  CH1/INV   Queue0
 * AN28     EVADCG3.CH4/VO3(I_W)            Queue0
 */
IFX_INLINE void PmsmFoc_Evadc_initCurrentSenseChannels(MotorControl* const motorCtrl)
{

    IfxEvadc_Adc_ChannelConfig adcChConfig;

    {   /* Initialize the channel AN0 (G0.CH4) for Phase Current Sense U (V01) */
        IfxEvadc_Adc_initChannelConfig (&adcChConfig, &adcEvadc.adcGroup0);

        adcChConfig.channelId = IfxEvadc_ChannelId_4;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_4;
        IfxEvadc_Adc_initChannel (&motorCtrl->phaseCurrentSense.curVO1.adcChannel, &adcChConfig);

        /* Initialize the channel AN8 (G0.CH1) for Phase Current Sense VRO */
        adcChConfig.channelId = IfxEvadc_ChannelId_1;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_1;
        adcChConfig.resultPriority = INTERRUPT_PRIORITY_EVADC_CUR;
        IfxEvadc_Adc_initChannel (&motorCtrl->phaseCurrentSense.curVRO.adcChannel, &adcChConfig);

        IfxEvadc_Adc_addToQueue (&motorCtrl->phaseCurrentSense.curVO1.adcChannel, IfxEvadc_RequestSource_queue0, IFXEVADC_QUEUE_REFILL|(1<<7));
        IfxEvadc_Adc_addToQueue (&motorCtrl->phaseCurrentSense.curVRO.adcChannel, IfxEvadc_RequestSource_queue0, IFXEVADC_QUEUE_REFILL);
    }

    {   /* Initialize the channel AN8 (G2.CH4) for Phase Current Sense V (V02)  */
        IfxEvadc_Adc_initChannelConfig (&adcChConfig, &adcEvadc.adcGroup2);
        adcChConfig.channelId = IfxEvadc_ChannelId_4;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_4;
        IfxEvadc_Adc_initChannel (&motorCtrl->phaseCurrentSense.curVO2.adcChannel, &adcChConfig);

        /* Initialize the channel AN0 (G2.CH1) for up MOSFET Volatile Sense INV (INV) */
        IfxEvadc_Adc_initChannelConfig (&adcChConfig, &adcEvadc.adcGroup2);
        adcChConfig.channelId = IfxEvadc_ChannelId_1;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_1;
        IfxEvadc_Adc_initChannel (&motorCtrl->phaseCurrentSense.curINV.adcChannel, &adcChConfig);

        IfxEvadc_Adc_addToQueue (&motorCtrl->phaseCurrentSense.curVO2.adcChannel, IfxEvadc_RequestSource_queue0, IFXEVADC_QUEUE_REFILL|(1<<7));
        IfxEvadc_Adc_addToQueue (&motorCtrl->phaseCurrentSense.curINV.adcChannel, IfxEvadc_RequestSource_queue0, IFXEVADC_QUEUE_REFILL);
    }


    {   /* Initialize the channel AN8 (G3.CH4) for Phase Current Sense V (V03)  */
        IfxEvadc_Adc_initChannelConfig (&adcChConfig, &adcEvadc.adcGroup3);
        adcChConfig.channelId = IfxEvadc_ChannelId_4;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_4;
        IfxEvadc_Adc_initChannel (&motorCtrl->phaseCurrentSense.curVO3.adcChannel, &adcChConfig);

        IfxEvadc_Adc_addToQueue (&motorCtrl->phaseCurrentSense.curVO3.adcChannel, IfxEvadc_RequestSource_queue0, IFXEVADC_QUEUE_REFILL|(1<<7));
    }
}



/** /brief
 * This function initialize the ADC Group0 Queue0 for the ADC current measurements
 * with below topology
 * Three phase current sense with (per phase) low-side shunt resistors.
 * G0.Queue0    Priority-Highest    Triggered by ATOM0-CH7 (GTM ADC trigger 0)
 *
 * /ingroup
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup0Queue0(IfxEvadc_Adc_GroupConfig *adcGroupConfig)
{
    /*Queue0 is enabled, enable the request slot for the arbiter*/
    adcGroupConfig->arbiter.requestSlotQueue0Enabled= TRUE;

    /* Configure the Queue0 with required values */
    adcGroupConfig->queueRequest[0].requestSlotPrio = IfxEvadc_RequestSlotPriority_highest;
    adcGroupConfig->queueRequest[0].requestSlotStartMode = IfxEvadc_RequestSlotStartMode_cancelInjectRepeat;
    adcGroupConfig->queueRequest[0].triggerConfig.gatingMode = IfxEvadc_GatingMode_always;             //No gate signal is required
    adcGroupConfig->queueRequest[0].triggerConfig.triggerMode = IfxEvadc_TriggerMode_uponFallingEdge;
    adcGroupConfig->queueRequest[0].triggerConfig.triggerSource = IfxEvadc_TriggerSource_8;               //GTM ADC trigger 0

    adcGroupConfig->inputClass[0].sampleTime = 5e-8;
    adcGroupConfig->inputClass[1].sampleTime = 5e-8;

    /*  Modified Illd IfxEvadc cfg.h  */
    //#define IFXEVADC_ANALOG_FREQUENCY_MAX            (53e+6)   //(20000000)
    adcGroupConfig->analogFrequency = (40e+6);         //40Mhz
}

/** /brief
 *
 * This function initialize the ADC Group1 Queue0 for the ADC current measurements
 * with below topology
 * Three phase current sense with (per phase) low-side shunt resistors.
 * G2.Queue0    Priority-Highest    Triggered by ATOM0-CH7 (GTM ADC trigger 0)
 *
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup2Queue0(IfxEvadc_Adc_GroupConfig *adcGroupConfig)
{
    /*Queue0 is enabled, enable the request slot for the arbiter*/
    adcGroupConfig->arbiter.requestSlotQueue0Enabled= TRUE;

    /* Configure the Queue0 with required values */
    adcGroupConfig->queueRequest[0].requestSlotPrio = IfxEvadc_RequestSlotPriority_highest;
    adcGroupConfig->queueRequest[0].requestSlotStartMode = IfxEvadc_RequestSlotStartMode_cancelInjectRepeat;
    adcGroupConfig->queueRequest[0].triggerConfig.gatingMode = IfxEvadc_GatingMode_always;             //No gate signal is required
    adcGroupConfig->queueRequest[0].triggerConfig.triggerMode = IfxEvadc_TriggerMode_uponFallingEdge;
    adcGroupConfig->queueRequest[0].triggerConfig.triggerSource = IfxEvadc_TriggerSource_8;               //GTM ADC trigger 0

    adcGroupConfig->inputClass[0].sampleTime = 5e-8;
    adcGroupConfig->inputClass[1].sampleTime = 5e-8;

    /*  Modified Illd IfxEvadc cfg.h  */
    //#define IFXEVADC_ANALOG_FREQUENCY_MAX            (53e+6)   //(20000000)
    adcGroupConfig->analogFrequency = (40e+6);         //40Mhz
}

/**
 * This function initialize the ADC Group2 Queue0 for the ADC current measurements
 * with below topology
 * Three phase current sense with (per phase) low-side shunt resistors.
 * G3.Queue0    Priority-Highest    Triggered by ATOM0-CH7 (GTM ADC trigger 0)
 *
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup3Queue0(IfxEvadc_Adc_GroupConfig *adcGroupConfig)
{
    /*Queue0 is enabled, enable the request slot for the arbiter*/
    adcGroupConfig->arbiter.requestSlotQueue0Enabled= TRUE;

    /* Configure the Queue0 with required values */
    adcGroupConfig->queueRequest[0].requestSlotPrio = IfxEvadc_RequestSlotPriority_highest;
    adcGroupConfig->queueRequest[0].requestSlotStartMode = IfxEvadc_RequestSlotStartMode_cancelInjectRepeat;
    adcGroupConfig->queueRequest[0].triggerConfig.gatingMode = IfxEvadc_GatingMode_always;             //No gate signal is required
    adcGroupConfig->queueRequest[0].triggerConfig.triggerMode = IfxEvadc_TriggerMode_uponFallingEdge;
    adcGroupConfig->queueRequest[0].triggerConfig.triggerSource = IfxEvadc_TriggerSource_8;               //GTM ADC trigger 0

    adcGroupConfig->inputClass[0].sampleTime = 5e-8;
    adcGroupConfig->inputClass[1].sampleTime = 5e-8;

    /*  Modified Illd IfxEvadc cfg.h  */
    //#define IFXEVADC_ANALOG_FREQUENCY_MAX            (53e+6)   //(20000000)
    adcGroupConfig->analogFrequency = (40e+6);         //40Mhz
}

#endif /* EVADC_INITCURSENSELSTRISHUTMON_H_ */

/*
 * Evadc_InitTempBatteryTriMon.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef EVADC_INITTEMPBATTERYTRIMON_H_
#define EVADC_INITTEMPBATTERYTRIMON_H_

#include "Evadc_Init.h"



/** /brief
 * This function initialize the ADC channels for the ADC current measurements
 * with below topology
 * Three phase current sense with (per phase) low-side shunt resistors.
 * AN34/35    EVADCG8.CH2/TEMP_2  CH3/BATTERY   Queue0
 * AN11       EVADCG1.CH3/TEMP_1                Queue0
 *
 * /param encoder Reference to structure that contains instance data members
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_INLINE void PmsmFoc_Evadc_initTempBatteryChannels(MotorControl* const motorCtrl)
{
    {
    	IfxEvadc_Adc_ChannelConfig adcChConfig;

    	/* Initialize the channel AN11 (G1.CH3)  */
        IfxEvadc_Adc_initChannelConfig (&adcChConfig, &adcEvadc.adcGroup1);

        adcChConfig.channelId = IfxEvadc_ChannelId_3;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_3;
        adcChConfig.resultPriority = INTERRUPT_PRIORITY_EVADC_G1;
        IfxEvadc_Adc_initChannel (&motorCtrl->tempBatterySense.TemperaturePower.adcChannel, &adcChConfig);
        IfxEvadc_Adc_addToQueue (&motorCtrl->tempBatterySense.TemperaturePower.adcChannel, IfxEvadc_RequestSource_queue0, IFXEVADC_QUEUE_REFILL|(1<<7));
    }

    {
    	IfxEvadc_Adc_ChannelConfig adcChConfig;

        /* Initialize the channel AN11 (G8.CH2)  */
        IfxEvadc_Adc_initChannelConfig (&adcChConfig, &adcEvadc.adcGroup8);

        adcChConfig.channelId = IfxEvadc_ChannelId_2;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_2;
        IfxEvadc_Adc_initChannel (&motorCtrl->tempBatterySense.TemperatureMos.adcChannel, &adcChConfig);

        /* Initialize the channel AN35 (G8.CH3)  */
        adcChConfig.channelId = IfxEvadc_ChannelId_3;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_3;
        adcChConfig.resultPriority = INTERRUPT_PRIORITY_EVADC_G8;
        IfxEvadc_Adc_initChannel (&motorCtrl->tempBatterySense.VoltageBattery.adcChannel, &adcChConfig);
        IfxEvadc_Adc_addToQueue (&motorCtrl->tempBatterySense.TemperatureMos.adcChannel, IfxEvadc_RequestSource_queue0, IFXEVADC_QUEUE_REFILL|(1<<7));
        IfxEvadc_Adc_addToQueue (&motorCtrl->tempBatterySense.VoltageBattery.adcChannel, IfxEvadc_RequestSource_queue0, IFXEVADC_QUEUE_REFILL);
    }
}




/** /brief
 * This function initialize the ADC Group0 Queue0 for the ADC current measurements
 * with below topology
 * Three phase current sense with (per phase) low-side shunt resistors.
 * G0.Queue0    Priority-Low    Triggered by TOM0-CH7 (GTM ADC trigger 1)
 *
 * /param adcGroupConfig Reference to structure that contains instance data members
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup1Queue0(IfxEvadc_Adc_GroupConfig *adcGroupConfig)
{
    /*Queue0 is enabled, enable the request slot for the arbiter*/
    adcGroupConfig->arbiter.requestSlotQueue0Enabled= TRUE;

    /* Configure the Queue0 with required values */
    adcGroupConfig->queueRequest[0].requestSlotPrio = IfxEvadc_RequestSlotPriority_low;
    adcGroupConfig->queueRequest[0].requestSlotStartMode = IfxEvadc_RequestSlotStartMode_waitForStart;
    adcGroupConfig->queueRequest[0].triggerConfig.gatingMode = IfxEvadc_GatingMode_always;             //No gate signal is required
//    adcGroupConfig->queueRequest[1].triggerConfig.triggerMode = IfxEvadc_TriggerMode_uponFallingEdge;
//    adcGroupConfig->queueRequest[1].triggerConfig.triggerSource = IfxEvadc_TriggerSource_8;               //GTM ADC trigger 0

    adcGroupConfig->inputClass[0].sampleTime = 1e-8;
    adcGroupConfig->inputClass[1].sampleTime = 1e-8;

    /*  Modified Illd IfxEvadc cfg.h  */
    //#define IFXEVADC_ANALOG_FREQUENCY_MAX            (53e+6)   //(20000000)
    adcGroupConfig->analogFrequency = (40e+6);         //40Mhz

}

/** /brief
 * This function initialize the ADC Group0 Queue0 for the ADC current measurements
 * with below topology
 * Three phase current sense with (per phase) low-side shunt resistors.
 * G0.Queue0    Priority-Highest    Triggered by TOM0-CH7 (GTM ADC trigger 1)
 *
 * /param adcGroupConfig Reference to structure that contains instance data members
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup8Queue0(IfxEvadc_Adc_GroupConfig *adcGroupConfig)
{
    /*Queue0 is enabled, enable the request slot for the arbiter*/
    adcGroupConfig->arbiter.requestSlotQueue0Enabled= TRUE;

    /* Configure the Queue0 with required values */
    adcGroupConfig->queueRequest[0].requestSlotPrio = IfxEvadc_RequestSlotPriority_low;
    adcGroupConfig->queueRequest[0].requestSlotStartMode = IfxEvadc_RequestSlotStartMode_waitForStart;
    adcGroupConfig->queueRequest[0].triggerConfig.gatingMode = IfxEvadc_GatingMode_always;             //No gate signal is required
//    adcGroupConfig->queueRequest[1].triggerConfig.triggerMode = IfxEvadc_TriggerMode_uponFallingEdge;
//    adcGroupConfig->queueRequest[1].triggerConfig.triggerSource = IfxEvadc_TriggerSource_8;               //GTM ADC trigger 0

    adcGroupConfig->inputClass[0].sampleTime = 1e-8;
    adcGroupConfig->inputClass[1].sampleTime = 1e-8;

    /*  Modified Illd IfxEvadc cfg.h  */
    //#define IFXEVADC_ANALOG_FREQUENCY_MAX            (53e+6)   //(20000000)
    adcGroupConfig->analogFrequency = (40e+6);         //40Mhz
}


#endif /* EVADC_INITTEMPBATTERYTRIMON_H_ */

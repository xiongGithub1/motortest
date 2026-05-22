/*
 * Evadc_InitFPT183TriMon.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef EVADC_INITFPT183TRIMON_H_
#define EVADC_INITFPT183TRIMON_H_

#include "Evadc_Init.h"
#include "PmsmFoc_Functions.h"

/** /brief
 * This function initialize the ADC channels for the ADC current measurements
 * with below topology
 * Four fpt183 channel.
 * P40.0/P40.1/P40.2/P40.3   EVADCG3.CH0/1/2/3   Queue1
 */
IFX_INLINE void PmsmFoc_Evadc_initFPT183Channels(MotorControl* const motorCtrl)
{

    IfxEvadc_Adc_ChannelConfig adcChConfig;

    {   /* Initialize the channel P40.0 (G3.CH0)  */
        IfxEvadc_Adc_initChannelConfig (&adcChConfig, &adcEvadc.adcGroup3);

        adcChConfig.channelId = IfxEvadc_ChannelId_0;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_0;
        IfxEvadc_Adc_initChannel (&motorCtrl->fptSense.curFPT183_ch1.adcChannel, &adcChConfig);

        /* Initialize the channel P40.1 (G3.CH1)  */
        adcChConfig.channelId = IfxEvadc_ChannelId_1;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_1;
        IfxEvadc_Adc_initChannel (&motorCtrl->fptSense.curFPT183_ch2.adcChannel, &adcChConfig);

        /* Initialize the channel P40.2 (G3.CH2)  */
        adcChConfig.channelId = IfxEvadc_ChannelId_2;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_2;
        IfxEvadc_Adc_initChannel (&motorCtrl->fptSense.curFPT183_ch3.adcChannel, &adcChConfig);

        /* Initialize the channel P40.3 (G3.CH3)  */
        adcChConfig.channelId = IfxEvadc_ChannelId_3;
        adcChConfig.resultRegister = IfxEvadc_ChannelResult_3;
        adcChConfig.resultPriority = INTERRUPT_PRIORITY_EVADC_FPT183;
        IfxEvadc_Adc_initChannel (&motorCtrl->fptSense.curFPT183_ch4.adcChannel, &adcChConfig);

        IfxEvadc_Adc_addToQueue (&motorCtrl->fptSense.curFPT183_ch1.adcChannel, IfxEvadc_RequestSource_queue1, IFXEVADC_QUEUE_REFILL|(1<<7));
        IfxEvadc_Adc_addToQueue (&motorCtrl->fptSense.curFPT183_ch2.adcChannel, IfxEvadc_RequestSource_queue1, IFXEVADC_QUEUE_REFILL);
        IfxEvadc_Adc_addToQueue (&motorCtrl->fptSense.curFPT183_ch3.adcChannel, IfxEvadc_RequestSource_queue1, IFXEVADC_QUEUE_REFILL);
        IfxEvadc_Adc_addToQueue (&motorCtrl->fptSense.curFPT183_ch4.adcChannel, IfxEvadc_RequestSource_queue1, IFXEVADC_QUEUE_REFILL);
    }
}


/** /brief
 * This function initialize the ADC channels for the FPT183 measurements
 * P40.0/1/2/3    EVADCG3.CH0/1/2/3     Queue1
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup3Queue1(IfxEvadc_Adc_GroupConfig *adcGroupConfig)
{
    /*Queue1 is enabled, enable the request slot for the arbiter*/
    adcGroupConfig->arbiter.requestSlotQueue1Enabled= TRUE;

    /* Configure the Queue0 with required values */
    adcGroupConfig->queueRequest[1].requestSlotPrio = IfxEvadc_RequestSlotPriority_low;
    adcGroupConfig->queueRequest[1].requestSlotStartMode = IfxEvadc_RequestSlotStartMode_waitForStart;
    adcGroupConfig->queueRequest[1].triggerConfig.gatingMode = IfxEvadc_GatingMode_always;             //No gate signal is required
//    adcGroupConfig->queueRequest[1].triggerConfig.triggerMode = IfxEvadc_TriggerMode_uponFallingEdge;
//    adcGroupConfig->queueRequest[1].triggerConfig.triggerSource = IfxEvadc_TriggerSource_8;               //GTM ADC trigger 0

    adcGroupConfig->inputClass[0].sampleTime = 1e-8;
    adcGroupConfig->inputClass[1].sampleTime = 1e-8;

    /*  Modified Illd IfxEvadc cfg.h  */
    //#define IFXEVADC_ANALOG_FREQUENCY_MAX            (53e+6)   //(20000000)
    adcGroupConfig->analogFrequency = (40e+6);         //40Mhz

}

#endif /* EVADC_INITFPT183TRIMON_H_ */

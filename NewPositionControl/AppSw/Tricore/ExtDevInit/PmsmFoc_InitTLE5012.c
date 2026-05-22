/*
 * PmsmFoc_InitTLE5012.c
 *
 *  Created on: 2023骞�鏈�4鏃�
 *      Author: zhaopinyong
 */
#include "PmsmFoc_InitTLE5012.h"
#include "Qspi_Init.h"
#include "PmsmFoc_Functions.h"
#include "tle5012b.h"

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
App_QspiCpu_tle5012 g_QspiCpu_5012; /**< \brief Qspi global data */

void IfxQspi_Masterinit_tle5012(void)
{
    IfxQspi_SpiMaster_Config        spiMasterConfig;
    IfxQspi_SpiMaster_ChannelConfig spiMasterChannelConfig;

    {
        /* create module config */
        IfxQspi_SpiMaster_initModuleConfig(&spiMasterConfig, &MODULE_QSPI2);

        /* set the maximum baudrate */
        spiMasterConfig.base.maximumBaudrate = 50.0e6;
        spiMasterConfig.base.mode            = SpiIf_Mode_master;

        /* ISR priorities and interrupt target */
        spiMasterConfig.base.erPriority  = ISR_PRIORITY_QSPI2_ERR;
        spiMasterConfig.base.isrProvider = (IfxSrc_Tos)IfxCpu_getCoreIndex();

        /* pin configuration */
        const IfxQspi_SpiMaster_Pins spiPins =
        {
            &SPI_2_CLOCK_PIN,  IfxPort_OutputMode_pushPull,
            &SPI_2_MOSI_PIN,  IfxPort_OutputMode_pushPull,
            &SPI_2_MISO_PIN,  IfxPort_InputMode_pullDown,
            IfxPort_PadDriver_cmosAutomotiveSpeed1
        };
        spiMasterConfig.pins = &spiPins;

        /* initialize module */
        IfxQspi_SpiMaster_initModule(&g_QspiCpu_5012.drivers.spiMaster, &spiMasterConfig);

        {
            IfxQspi_configPT1Event(spiMasterConfig.qspi, IfxQspi_PhaseTransitionEvent_endOfFrame);		/*  EOF  Set end of frame to PT event  */
            IfxQspi_enablePT1Event(spiMasterConfig.qspi, TRUE);
        }
    }

    {
        /* create channel config 0*/
        IfxQspi_SpiMaster_initChannelConfig(&spiMasterChannelConfig,
            &g_QspiCpu_5012.drivers.spiMaster);

        /* set the baudrate for this channel */
        spiMasterChannelConfig.base.baudrate = IFX_TLE5012_BAUDRATE;
        spiMasterChannelConfig.base.mode.dataWidth = IFX_TLE5012_DATAWIDTH;
        spiMasterChannelConfig.base.mode.shiftClock = SpiIf_ShiftClock_shiftTransmitDataOnLeadingEdge;	//CPH = 1, because Taking the invert of  iLLD

        spiMasterChannelConfig.base.mode.csLeadDelay = SpiIf_SlsoTiming_1;		//leading delay
        spiMasterChannelConfig.base.mode.csInactiveDelay = SpiIf_SlsoTiming_2;	//idle delay

        const IfxQspi_SpiMaster_Output slsOutput = {
            &TLE5012_SPI_CS_PIN, IfxPort_OutputMode_pushPull,         /* Slave Select Pin (CS)  */
            IfxPort_PadDriver_cmosAutomotiveSpeed1                          /* Pad driver mode  */
        };

        spiMasterChannelConfig.sls.output.pin    = slsOutput.pin;
        spiMasterChannelConfig.sls.output.mode   = slsOutput.mode;
        spiMasterChannelConfig.sls.output.driver = slsOutput.driver;

        /* initialize channel */
        IfxQspi_SpiMaster_initChannel(&g_QspiCpu_5012.drivers.spiMasterChannel,
            &spiMasterChannelConfig);
    }

    IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI2, g_QspiCpu_5012.drivers.spiMasterChannel.bacon.U);  /* Set to the last frame data  */
}




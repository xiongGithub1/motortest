/*
 * PmsmFoc_InitTLF35584.c
 *
 *  Created on: 2023骞�鏈�4鏃�
 *      Author: zhaopinyong
 */
#include "PmsmFoc_InitTLF35584.h"
#include "IfxQspi_reg.h"

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
App_QspiCpu_tlf35584 g_QspiCpu_35584;

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/

/*
 ** ============================================================================
 ** @Function
 ** @Description
 ** @Parameters
 ** @Returns
 ** @Date
 ** ============================================================================
 */
void IfxQspi_Masterinit_tlf35584(void)
{
    IfxQspi_SpiMaster_Config        spiMasterConfig;
    IfxQspi_SpiMaster_ChannelConfig spiMasterChannelConfig;

    {
		/* create SPI module config */
		IfxQspi_SpiMaster_initModuleConfig(&spiMasterConfig, &SPI_1_MODULE);

		/* set the maximum baudrate */
		spiMasterConfig.base.maximumBaudrate = 50.0e6;

		/* ISR priorities and interrupt target */
		spiMasterConfig.base.txPriority    = 0;//ISR_PRIORITY_QSPI1_TX;
		spiMasterConfig.base.rxPriority    = 0;//ISR_PRIORITY_QSPI1_RX;
		spiMasterConfig.base.erPriority    = ISR_PRIORITY_QSPI1_ERR;
		spiMasterConfig.base.isrProvider   = SPI_1_HOST_CPU;

		/* pin configuration */
		const IfxQspi_SpiMaster_Pins spiPins =
		{
			&SPI_1_CLOCK_PIN,  IfxPort_OutputMode_pushPull,
			&SPI_1_MOSI_PIN,  IfxPort_OutputMode_pushPull,
			&SPI_1_MISO_PIN,  IfxPort_InputMode_pullDown,
			IfxPort_PadDriver_cmosAutomotiveSpeed1
		};
		spiMasterConfig.pins = &spiPins;

		/* initialize module */
		IfxQspi_SpiMaster_initModule(&g_QspiCpu_35584.drivers.spiMaster, &spiMasterConfig);
    }

    {
        IfxQspi_configPT1Event(spiMasterConfig.qspi, IfxQspi_PhaseTransitionEvent_endOfFrame);		/*  EOF  Set end of frame to PT event  */
        IfxQspi_enablePT1Event(spiMasterConfig.qspi, TRUE);
    }

    {
        /* create channel config 0*/
        IfxQspi_SpiMaster_initChannelConfig(&spiMasterChannelConfig,
            &g_QspiCpu_35584.drivers.spiMaster);

        /* set the baudrate for this channel */
        spiMasterChannelConfig.base.baudrate = IFX_TLF35584_BAUDRATE;

 //       spiMasterChannelConfig.base.mode.clockPolarity = SpiIf_ClockPolarity_idleLow;			//CPOL = 0   Idle level low
        spiMasterChannelConfig.base.mode.shiftClock = SpiIf_ShiftClock_shiftTransmitDataOnTrailingEdge;	//CPH = 0, because Taking the invert of  iLLD
 //       spiMasterChannelConfig.base.mode.dataHeading = SpiIf_DataHeading_msbFirst;				//MSB = 1  Shift MSB first
        spiMasterChannelConfig.base.mode.dataWidth = IFX_TLF35584_DATAWIDTH;						//DL = 16-1   Data Length x-1

 //       spiMasterChannelConfig.base.mode.csLeadDelay = SpiIf_SlsoTiming_0;		//leading delay
        spiMasterChannelConfig.base.mode.csTrailDelay = SpiIf_SlsoTiming_2;			//trailing delay
        spiMasterChannelConfig.base.mode.csInactiveDelay = SpiIf_SlsoTiming_2;		//idle delay

        const IfxQspi_SpiMaster_Output slsOutput = {&TLF35584_SPI_CS_PIN,
                                                    IfxPort_OutputMode_pushPull,
                                                    IfxPort_PadDriver_cmosAutomotiveSpeed1};

        spiMasterChannelConfig.sls.output.pin    = slsOutput.pin;
        spiMasterChannelConfig.sls.output.mode   = slsOutput.mode;
        spiMasterChannelConfig.sls.output.driver = slsOutput.driver;

        /* initialize channel */
        IfxQspi_SpiMaster_initChannel(&g_QspiCpu_35584.drivers.spiMasterChannel,
            &spiMasterChannelConfig);
    }

    IfxQspi_writeBasicConfigurationEndStream(&SPI_1_MODULE, g_QspiCpu_35584.drivers.spiMasterChannel.bacon.U);  /* Set to the last frame data  */
}


void TLF35584_spi_interface(uint16 *pTx, uint16 *pRx)
{
	/* Master transfer */
	IfxQspi_writeTransmitFifo(g_QspiCpu_35584.drivers.spiMaster.qspi, *pTx);

	while(IfxQspi_getPT1Event(g_QspiCpu_35584.drivers.spiMaster.qspi));
	Ifx_SizeT count   = (Ifx_SizeT)IfxQspi_getReceiveFifoLevel(g_QspiCpu_35584.drivers.spiMaster.qspi);
	IfxQspi_read16(g_QspiCpu_35584.drivers.spiMaster.qspi, pRx, count);

	IfxQspi_clearPT1Event(g_QspiCpu_35584.drivers.spiMaster.qspi);
}

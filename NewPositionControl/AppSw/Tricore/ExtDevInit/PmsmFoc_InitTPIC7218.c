/*
 * PmsmFoc_InitTPIC7218.c
 *
 *  Created on:
 *      Author: zhaopinyong
 */

#include "PmsmFoc_InitTPIC7218.h"
#include "Stm.h"
#include "IfxGpt12.h"

App_QspiCpu_tpic7218 g_QspiCpu_7218;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
void IfxQspi_Masterinit_tpic7218(void)
{
	IfxQspi_SpiMaster_Config        spiMasterConfig;
	{
		/* create module config */
		IfxQspi_SpiMaster_initModuleConfig(&spiMasterConfig, &MODULE_QSPI0);

		/* set the maximum baudrate */
		spiMasterConfig.base.maximumBaudrate = 50.0e6;
		spiMasterConfig.base.mode            = SpiIf_Mode_master;

	    /* ISR priorities and interrupt target */
		spiMasterConfig.base.txPriority    = 0;
		spiMasterConfig.base.rxPriority    = 0;
		spiMasterConfig.base.erPriority  = ISR_PRIORITY_QSPI0_ERR;
		spiMasterConfig.base.isrProvider = (IfxSrc_Tos)IfxCpu_getCoreIndex();

		/* pin configuration */
		const IfxQspi_SpiMaster_Pins spiPins =
		{
			&SPI_0_CLOCK_PIN,  IfxPort_OutputMode_pushPull,
			&SPI_0_MOSI_PIN,  IfxPort_OutputMode_pushPull,
			&SPI_0_MISO_PIN,  IfxPort_InputMode_pullUp,
			IfxPort_PadDriver_cmosAutomotiveSpeed2
		};
		spiMasterConfig.pins = &spiPins;

		/* initialize module */
		IfxQspi_SpiMaster_initModule(&g_QspiCpu_7218.drivers.spiMaster, &spiMasterConfig);

        {
            IfxQspi_configPT1Event(spiMasterConfig.qspi, IfxQspi_PhaseTransitionEvent_endOfFrame);		/*  EOF  Set end of frame to PT event  */
            IfxQspi_enablePT1Event(spiMasterConfig.qspi, TRUE);
        }
	}

	{
		/* create channel config 0*/
		IfxQspi_SpiMaster_ChannelConfig spiMasterChannelConfig;

		IfxQspi_SpiMaster_initChannelConfig(&spiMasterChannelConfig,
			&g_QspiCpu_7218.drivers.spiMaster);

		/* set the baudrate for this channel */
		spiMasterChannelConfig.base.baudrate = IFX_TPIC_BAUDRATE;
		spiMasterChannelConfig.base.mode.dataWidth = IFX_TPIC_DATAWIDTH;
		spiMasterChannelConfig.base.mode.shiftClock = SpiIf_ShiftClock_shiftTransmitDataOnLeadingEdge;	//CPH = 1, because Taking the invert of  iLLD

		spiMasterChannelConfig.base.mode.csLeadDelay = SpiIf_SlsoTiming_1;		//leading delay
		spiMasterChannelConfig.base.mode.csTrailDelay = SpiIf_SlsoTiming_1;		//trailing delay
		spiMasterChannelConfig.base.mode.csInactiveDelay = SpiIf_SlsoTiming_1;	//idle delay

		spiMasterChannelConfig.channelBasedCs = IfxQspi_SpiMaster_ChannelBasedCs_enabled;

		const IfxQspi_SpiMaster_Output slsOutput = {
			&TPIC7218_SPI_CS_PIN, IfxPort_OutputMode_pushPull,         /* Slave Select Pin (CS)  */
			IfxPort_PadDriver_cmosAutomotiveSpeed2                          /* Pad driver mode  */
		};

		spiMasterChannelConfig.sls.output = slsOutput;

		/* initialize channel */
		IfxQspi_SpiMaster_initChannel(&g_QspiCpu_7218.drivers.spiMasterChannel,
			&spiMasterChannelConfig);

		IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel.bacon.U);  /* Set to the last frame data  */
	}

	{
		IfxQspi_SpiMaster_ChannelConfig spiMasterChannelConfig_1;

		/* create channel config 1*/
		IfxQspi_SpiMaster_initChannelConfig(&spiMasterChannelConfig_1,
			&g_QspiCpu_7218.drivers.spiMaster);

		/* set the baudrate for this channel */
		spiMasterChannelConfig_1.base.baudrate = IFX_TPIC_BAUDRATE;
		spiMasterChannelConfig_1.base.mode.dataWidth = IFX_TPIC_DATAWIDTH;
		spiMasterChannelConfig_1.base.mode.shiftClock = SpiIf_ShiftClock_shiftTransmitDataOnLeadingEdge;	//CPH = 1, because Taking the invert of  iLLD
		spiMasterChannelConfig_1.base.mode.csLeadDelay = SpiIf_SlsoTiming_1;		//leading delay
		spiMasterChannelConfig_1.base.mode.csTrailDelay = SpiIf_SlsoTiming_1;		//trailing delay
		spiMasterChannelConfig_1.base.mode.csInactiveDelay = SpiIf_SlsoTiming_1;	//idle delay

		spiMasterChannelConfig_1.channelBasedCs = IfxQspi_SpiMaster_ChannelBasedCs_enabled;

		const IfxQspi_SpiMaster_Output slsOutput = {
			&TPIC7218_SPI_CS_PIN_1, IfxPort_OutputMode_pushPull,         /* Slave Select Pin (CS)  */
			IfxPort_PadDriver_cmosAutomotiveSpeed1                          /* Pad driver mode  */
		};
		spiMasterChannelConfig_1.sls.output = slsOutput;

		/* initialize channel */
		IfxQspi_SpiMaster_initChannel(&g_QspiCpu_7218.drivers.spiMasterChannel_1,
			&spiMasterChannelConfig_1);

		IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel_1.bacon.U);  /* Set to the last frame data  */
	}
}

/*
 ** ============================================================================
 ** @Function      TPIC7218  Send and receive data
 ** @Description   Since the 7218 has two slave machines, the two chip selection signals need to be processed separately
 ** @Parameters    pData:  A pointer to data
 **                cs:     Select the signal from the chip
 ** @Returns
 ** @Date
 ** ============================================================================
 */
void TPIC7218_spi_interface(Data_7218 *pData, uint8 cs)
{

	cs>=1 ? 1:0;

	/* Master transfer 1# 8bit*/
	{
		if(cs==0)
		{
			IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel.bacon.U);
			IfxQspi_write8(g_QspiCpu_7218.drivers.spiMaster.qspi, g_QspiCpu_7218.drivers.spiMasterChannel.channelId, &pData[cs].spi0TxBuffer[0], 1);
		}
		else
		{
			IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel_1.bacon.U);
			IfxQspi_write8(g_QspiCpu_7218.drivers.spiMaster.qspi, g_QspiCpu_7218.drivers.spiMasterChannel_1.channelId, &pData[cs].spi0TxBuffer[0], 1);
		}

		while(IfxQspi_getPT1Event(g_QspiCpu_7218.drivers.spiMaster.qspi));
		Ifx_SizeT count   = (Ifx_SizeT)IfxQspi_getReceiveFifoLevel(g_QspiCpu_7218.drivers.spiMaster.qspi);
		IfxQspi_read8(g_QspiCpu_7218.drivers.spiMaster.qspi, &pData[cs].spi0RxBuffer[0], count);

		IfxQspi_clearPT1Event(g_QspiCpu_7218.drivers.spiMaster.qspi);
	}

	delay_us(3);	/* requirement delay time 2-28us with data format   */

	/* Master transfer 2# 8bit*/
	{
		if(cs==0)
		{
			IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel.bacon.U);
			IfxQspi_write8(g_QspiCpu_7218.drivers.spiMaster.qspi, g_QspiCpu_7218.drivers.spiMasterChannel.channelId, &pData[cs].spi0TxBuffer[1], 1);
		}
		else
		{
			IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel_1.bacon.U);
			IfxQspi_write8(g_QspiCpu_7218.drivers.spiMaster.qspi, g_QspiCpu_7218.drivers.spiMasterChannel_1.channelId, &pData[cs].spi0TxBuffer[1], 1);
		}

		while(IfxQspi_getPT1Event(g_QspiCpu_7218.drivers.spiMaster.qspi));
		Ifx_SizeT count   = (Ifx_SizeT)IfxQspi_getReceiveFifoLevel(g_QspiCpu_7218.drivers.spiMaster.qspi);
		IfxQspi_read8(g_QspiCpu_7218.drivers.spiMaster.qspi, &pData[cs].spi0RxBuffer[1], count);

		IfxQspi_clearPT1Event(g_QspiCpu_7218.drivers.spiMaster.qspi);
	}
//	delay_us(5);
}

void TPIC7218_spi_interface_interrupt(Data_7218 *pData, uint8 cs, boolean enable)
{
	if(enable==TRUE)
	{
		cs>=1 ? 1:0;

		/* Master transfer 1# 8bit*/
		if(g_QspiCpu_7218.spi_count == 0)
		{
			g_QspiCpu_7218.spi_count = 1;

			if(cs==0)
			{
				IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel.bacon.U);
				IfxQspi_write8(g_QspiCpu_7218.drivers.spiMaster.qspi, g_QspiCpu_7218.drivers.spiMasterChannel.channelId, &pData[cs].spi0TxBuffer[0], 1);
			}
			else
			{
				IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel_1.bacon.U);
				IfxQspi_write8(g_QspiCpu_7218.drivers.spiMaster.qspi, g_QspiCpu_7218.drivers.spiMasterChannel_1.channelId, &pData[cs].spi0TxBuffer[0], 1);
			}

			while(IfxQspi_getPT1Event(g_QspiCpu_7218.drivers.spiMaster.qspi));
			Ifx_SizeT count   = (Ifx_SizeT)IfxQspi_getReceiveFifoLevel(g_QspiCpu_7218.drivers.spiMaster.qspi);
			IfxQspi_read8(g_QspiCpu_7218.drivers.spiMaster.qspi, &pData[cs].spi0RxBuffer[0], count);

			IfxQspi_clearPT1Event(g_QspiCpu_7218.drivers.spiMaster.qspi);
		}
		else if(g_QspiCpu_7218.spi_count == 1)  /* Master transfer 2# 8bit*/
		{
			/* disable timer   */
			IfxGpt12_T2_run(&MODULE_GPT120, IfxGpt12_TimerRun_stop);

			if(cs==0)
			{
				IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel.bacon.U);
				IfxQspi_write8(g_QspiCpu_7218.drivers.spiMaster.qspi, g_QspiCpu_7218.drivers.spiMasterChannel.channelId, &pData[cs].spi0TxBuffer[1], 1);
			}
			else
			{
				IfxQspi_writeBasicConfigurationEndStream(&MODULE_QSPI0, g_QspiCpu_7218.drivers.spiMasterChannel_1.bacon.U);
				IfxQspi_write8(g_QspiCpu_7218.drivers.spiMaster.qspi, g_QspiCpu_7218.drivers.spiMasterChannel_1.channelId, &pData[cs].spi0TxBuffer[1], 1);
			}

			while(IfxQspi_getPT1Event(g_QspiCpu_7218.drivers.spiMaster.qspi));
			Ifx_SizeT count   = (Ifx_SizeT)IfxQspi_getReceiveFifoLevel(g_QspiCpu_7218.drivers.spiMaster.qspi);
			IfxQspi_read8(g_QspiCpu_7218.drivers.spiMaster.qspi, &pData[cs].spi0RxBuffer[1], count);

			IfxQspi_clearPT1Event(g_QspiCpu_7218.drivers.spiMaster.qspi);

			g_QspiCpu_7218.enable = FALSE;
			g_QspiCpu_7218.spi_count = 0;
			g_QspiCpu_7218.busy = FALSE;
		}
	}
	else
	{
		g_QspiCpu_7218.spi_count = 0;
		g_QspiCpu_7218.busy = FALSE;
	}
}



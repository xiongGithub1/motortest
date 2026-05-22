/*
 * PmsmFoc_InitTLE9180.c
 *
 *  Created on: 2023骞�鏈�3鏃�
 *      Author: zhaopinyong
 */





#include "PmsmFoc_InitTLE9180.h"
#include "Qspi_Init.h"
#include "IfxPort_PinMap.h"
#include "Configuration.h"
#include "PmsmFoc_UserConfig.h"
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
TLE9180_SPI tle9180_spi;
IfxTLE9180 ifxTLE9180;

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/


/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
void PmsmFoc_Tle9180_InitSpiChannel(void)
// Configure SPI Channels for Motor Control Module
{   // Configuration for TLE9180 communication
    /* create channel config */
    IfxQspi_SpiMaster_ChannelConfig spiChConfig;
    IfxQspi_SpiMaster_initChannelConfig(&spiChConfig, &tle9180_spi.spiMaster);

    /* set the baudrate for this channel */
    spiChConfig.base.baudrate = IFX_TLE9180_BAUDRATE;

    /* set the transfer data width */
    spiChConfig.base.mode.dataWidth = IFX_TLE9180_DATAWIDTH;

//    spiChConfig.base.mode.clockPolarity = SpiIf_ClockPolarity_idleLow;			//CPOL = 0   Idle level low
//    spiChConfig.base.mode.shiftClock = SpiIf_ShiftClock_shiftTransmitDataOnTrailingEdge;	//CPH = 0, because Taking the invert of  iLLD
//    spiChConfig.base.mode.dataHeading = SpiIf_DataHeading_msbFirst;				//MSB = 1  Shift MSB first

    spiChConfig.base.mode.csLeadDelay = SpiIf_SlsoTiming_1;
    spiChConfig.base.mode.csTrailDelay = SpiIf_SlsoTiming_1;
//    spiChConfig.base.mode.csInactiveDelay = SpiIf_SlsoTiming_7;
    spiChConfig.base.mode.shiftClock = SpiIf_ShiftClock_shiftTransmitDataOnTrailingEdge;

    const IfxQspi_SpiMaster_Output slsOutput = {&TLE9180_SPI_CS_PIN,
                                                IfxPort_OutputMode_pushPull,
                                                IfxPort_PadDriver_cmosAutomotiveSpeed1};
    spiChConfig.sls.output.pin    = slsOutput.pin;
    spiChConfig.sls.output.mode   = slsOutput.mode;
    spiChConfig.sls.output.driver = slsOutput.driver;

//    spiChConfig.channelBasedCs= IfxQspi_SpiMaster_ChannelBasedCs_enabled;

    /* initialize channel */
    IfxQspi_SpiMaster_initChannel(&tle9180_spi.spiMasterChannel, &spiChConfig);

    IfxQspi_writeBasicConfigurationEndStream(tle9180_spi.spiMaster.qspi, tle9180_spi.spiMasterChannel.bacon.U);   /* Set to the last frame data  */
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛歜rief Initialization for TLE9180
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
void PmsmFoc_Tle9180_Init(void)
{
	IfxTLE9180_Config tleConfig;

    PmsmFoc_Tle9180_InitSpiChannel();		/* spi channel config  */

    tleConfig.pins.enable   = &TLE9180_ENABLE_PIN;
    tleConfig.pins.error    = &TLE9180_ERROR_PIN;
    tleConfig.pins.inhibit  = &TLE9180_INHIBIT_PIN;
    tleConfig.pins.safeOff  = &TLE9180_SAFEOFF_PIN;

    tleConfig.spiChannel = &tle9180_spi.spiMasterChannel;
    tleConfig.spiIf.spiExchange = (IfxTLE9180_SpiExchangeIfPtrType)&IfxQspi_SpiMaster_exchange;     //For TLF9180 only SPI Exchange API is required

    ifxTLE9180.errorConfigFlag = IfxTLE9180_Init(&ifxTLE9180, &tleConfig);    			/* chip config  */
}










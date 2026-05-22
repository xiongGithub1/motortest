/*
 * TLE9180.c
 *
 *  Created on: 2023骞�鏈�3鏃�
 *      Author: zhaopinyong
 */


#include "Bsp.h"
#include "TLE9180.h"
#include "Stm.h"
#include "CRC.h"
#include <string.h>
#include "Configuration.h"
#include "IfxPort_PinMap.h"
#include "PmsmFoc_UserConfig.h"
#include "PmsmFoc_Functions.h"

#define STUP_COMMANDS_SIZE 					20
#define CONTROL_COMMANDS_SIZE 				5
#define ERR_STATUS_SIZE 					14
#define READ_MODE_AND_CLEAR_ERR_SIZE 		3
#define READ_COMMANDS_SIZE 					20
#define ERR_COUNT							10

static IfxTLE9180_SpiTx IfxTLE9180_startupConfig[] =
{
	/*  vcc_select=3.3v  */
    { .B.C=1, .B.ADDRESS= 0x01, .B.DATA= 0x80, .B.CRC= 0},   /**< \brief Config General Configuration 1 */
	/*  1, Disable Overvoltage Detection of High-side Buffer Capacitors
	 *  2, Disable Load Dump Overvoltage Detection at pin VDHP
	 *  3, Disable Shutdown at VDHP
	 *  4, Enable 3 VDHx sense pins
	 *  5, Enable Current Sense Amplifier 1,2,3  */
    { .B.C=1, .B.ADDRESS= 0x02, .B.DATA= 0x7F, .B.CRC= 0},   /**< \brief Config General Configuration 2 */
	/*  1, Active Phase Cut Off (APC) Active low   */
	{ .B.C=1, .B.ADDRESS= 0x03, .B.DATA= 0x18, .B.CRC= 0},   /**< \brief Config General Configuration 3 */
	/*  1, Default parameter setting  */
	{ .B.C=1, .B.ADDRESS= 0x04, .B.DATA= 0x56, .B.CRC= 0},   /**< \brief Config General Configuration 4 */
	/*  Vs Over voltage Threshold 28.05V */
	{ .B.C=1, .B.ADDRESS= 0x05, .B.DATA= 0x37, .B.CRC= 0},   /**< \brief Config General Configuration 5     */
	/*  1, VDHP Over voltage Threshold 60.07v   */
    { .B.C=1, .B.ADDRESS= 0x06, .B.DATA= 0xC0, .B.CRC= 0},   /**< \brief Config VDHP Over & Under voltage Thresholds */
	/*  1, CB Under voltage Threshold 9.07v
	 *  2, VCC Over voltage Threshold is 10% of VCC supply voltage
	 *  3, VCC Under voltage Threshold is 10% of VCC supply voltage  */
    { .B.C=1, .B.ADDRESS= 0x07, .B.DATA= 0x9A, .B.CRC= 0},   /**< \brief Config VDHP Over & Under voltage Thresholds */
	/*  1, Default parameter setting  */
    { .B.C=1, .B.ADDRESS= 0x08, .B.DATA= 0x30, .B.CRC= 0},   /**< \brief Config Charge Pump/High-side Buffer Failure Modes */
	/*  1, Default parameter setting  */
	{ .B.C=1, .B.ADDRESS= 0x09, .B.DATA= 0x70, .B.CRC= 0},
	/*  1, Default parameter setting  */
    { .B.C=1, .B.ADDRESS= 0x0A, .B.DATA= 0x10, .B.CRC= 0},   /**< \brief Config Vs & VDHP & VCC Undervoltage Failure Modes */
	/*  1, Default parameter setting  */
    { .B.C=1, .B.ADDRESS= 0x0B, .B.DATA= 0x20, .B.CRC= 0},   /**< \brief Config Vs & VDHP & VCC Overvoltage Failure Modes */
	/*  1, Default parameter setting  */
	{ .B.C=1, .B.ADDRESS= 0x0C, .B.DATA= 0x60, .B.CRC= 0},
	/*  1, dead timer for high-side is 600ns  */
	{ .B.C=1, .B.ADDRESS= 0x0D, .B.DATA= 0x0E, .B.CRC= 0},
	/*  1, dead timer for low-side is 600ns  */
	{ .B.C=1, .B.ADDRESS= 0x0E, .B.DATA= 0x0E, .B.CRC= 0},
	/*  1, Default parameter setting  */
	{ .B.C=1, .B.ADDRESS= 0x0F, .B.DATA= 0x85, .B.CRC= 0},
	/*  1, Default parameter setting  */
	{ .B.C=1, .B.ADDRESS= 0x10, .B.DATA= 0x50, .B.CRC= 0},
	/*  1, Default parameter setting  */
	{ .B.C=1, .B.ADDRESS= 0x11, .B.DATA= 0x0E, .B.CRC= 0},
	/*  1, Default parameter setting  */
	{ .B.C=1, .B.ADDRESS= 0x12, .B.DATA= 0x02, .B.CRC= 0},
	/*  1, Default parameter setting  */
    { .B.C=1, .B.ADDRESS= 0x13, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Config Overcurrent Failure Modes */
	/*  1, CRC8 Signature Byte  */
    { .B.C=1, .B.ADDRESS= 0x00, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Config Configuration Signature */
};

static IfxTLE9180_SpiTx IfxTLE9180_controlConfig[] =
{
	/*  1, Current Sense Amplifier1-Gain1 is 26.90
	 *  2, Current Sense Amplifier2-Gain1 is 26.90  */
    { .B.C=1, .B.ADDRESS= 0x20,
    		.B.DATA= 0,//0x33, 		//15.71  26.9
			.B.CRC= 0},   /**< \brief Config Current Sense Amplifier 1&2 - Gain 1 */
	/*  1, Current Sense Amplifier1-Gain2 is 26.90
     *  2, Current Sense Amplifier2-Gain2 is 26.90  */
    { .B.C=1, .B.ADDRESS= 0x21,
    		.B.DATA= 0,//0x33,
			.B.CRC= 0},   /**< \brief Config Current Sense Amplifier 1&2 - Gain 2 */
	/*  1, Current Sense Amplifier3-Gain2 is 26.90
	 *  2, Current Sense Amplifier3-Gain1 is 26.90  */
    { .B.C=1, .B.ADDRESS= 0x22,
    		.B.DATA= 0,//0x33,
			.B.CRC= 0},   /**< \brief Config Current Sense Amplifier 3 - Gain 1&2 */
	/*  1, Zero Current Output Voltage Offset is 2.5v */
    { .B.C=1, .B.ADDRESS= 0x23, .B.DATA= 0x9F, .B.CRC= 0},    /**< \brief Config Current Sense Amplifier Zero Current Offset */

    { .B.C=0, .B.ADDRESS= 0x32, .B.DATA= 0x0, .B.CRC= 0}
};

static IfxTLE9180_SpiTx sscTxStartup_ErrDecetion_Buffer[] =
{
		{ .B.C=0, .B.ADDRESS= 0x40, .B.DATA= 0x00, .B.CRC= 0},  	/* Om_over  */
		{ .B.C=0, .B.ADDRESS= 0x42, .B.DATA= 0x00, .B.CRC= 0},  	/* Ser  */
		{ .B.C=0, .B.ADDRESS= 0x43, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_i_1  */
		{ .B.C=0, .B.ADDRESS= 0x44, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_i_2  */
		{ .B.C=0, .B.ADDRESS= 0x45, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_e  */
		{ .B.C=0, .B.ADDRESS= 0x46, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_sd  */
		{ .B.C=0, .B.ADDRESS= 0x47, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_scd  */
		{ .B.C=0, .B.ADDRESS= 0x48, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_indiag  */
		{ .B.C=0, .B.ADDRESS= 0x49, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_osf  */
		{ .B.C=0, .B.ADDRESS= 0x4A, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_spiconf  */
		{ .B.C=0, .B.ADDRESS= 0x4B, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_op_12  */
		{ .B.C=0, .B.ADDRESS= 0x4C, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_op_3  */
		{ .B.C=0, .B.ADDRESS= 0x4D, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_outp  */
		{ .B.C=0, .B.ADDRESS= 0x32, .B.DATA= 0x00, .B.CRC= 0},  	/* nop  */
};

static IfxTLE9180_SpiTx sscTxViewMode_ClearErrFlag[3] = {
		{ .B.C=0, .B.ADDRESS= 0x40, .B.DATA= 0x00, .B.CRC= 0},  	/* Om_over  */
		{ .B.C=0, .B.ADDRESS= 0x41, .B.DATA= 0x00, .B.CRC= 0},  	/* Err_over  */
		{ .B.C=0, .B.ADDRESS= 0x42, .B.DATA= 0x00, .B.CRC= 0},  	/* Ser  */
};

IfxTLE9180_SpiTx IfxTLE9180_readCommands[] =
{
    { .B.C=0, .B.ADDRESS= 0x25, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Short Circuit Detection Threshold LS1 */
    { .B.C=0, .B.ADDRESS= 0x26, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Short Circuit Detection Threshold LS2 */
    { .B.C=0, .B.ADDRESS= 0x27, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Short Circuit Detection Threshold LS3 */
    { .B.C=0, .B.ADDRESS= 0x28, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Short Circuit Detection Threshold HS1 */
    { .B.C=0, .B.ADDRESS= 0x29, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Short Circuit Detection Threshold HS2 */
    { .B.C=0, .B.ADDRESS= 0x2A, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Short Circuit Detection Threshold HS3 */
    { .B.C=0, .B.ADDRESS= 0x2B, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Limp Home Activation status */
    { .B.C=0, .B.ADDRESS= 0x2C, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Shift Phase Voltage Feedback and CSA Gain */
    { .B.C=0, .B.ADDRESS= 0x2D, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Passive Rectification Threshold */
    { .B.C=0, .B.ADDRESS= 0x2E, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Active Rectification Threshold */
    { .B.C=0, .B.ADDRESS= 0x2F, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Rectification Filter Time */
    { .B.C=0, .B.ADDRESS= 0x30, .B.DATA= 0x00, .B.CRC= 0},   /**< \brief Read Rectification Accuracy */
    { .B.C=0, .B.ADDRESS= 0x00, .B.DATA= 0x00, .B.CRC= 0}    /**< \brief Read Configuration Signature */
};

void Tle9180_ENA_Reset(IfxTLE9180 *handle)
{
	IfxTLE9180_activateEnable(handle);			//ENA reset
	delay_us(10);
	IfxTLE9180_deactivateEnable(handle);
	delay_us(10);
}

boolean IfxTLE9180_port_init(IfxTLE9180 *handle)
{
    boolean result = TRUE;


    IfxPort_setPinMode(handle->pins.inhibit->port, handle->pins.inhibit->pinIndex, IfxPort_Mode_outputPushPullGeneral);
    IfxPort_setPinMode(handle->pins.enable->port, handle->pins.enable->pinIndex, IfxPort_Mode_outputPushPullGeneral);
    IfxPort_setPinMode(handle->pins.safeOff->port, handle->pins.safeOff->pinIndex, IfxPort_Mode_outputPushPullGeneral);
    IfxPort_setPinMode(handle->pins.error->port, handle->pins.error->pinIndex, IfxPort_Mode_inputNoPullDevice);

    /* init buffer area */
	memset((void *)(&handle->receiveBuffer[0].U), 0, 0x68);

    IfxTLE9180_activateInhibit(handle);	/* Set INH to low level and device goes into sleep mode */
    delay_ms(1);
    IfxTLE9180_activateSafeOff(handle);	/* Set SOFF and EN to low level and device to close FETs */
    IfxTLE9180_deactivateEnable(handle);
    IfxTLE9180_deactivateInhibit(handle);  /* Set INH to high level and device goes into idle mode */
    delay_ms(1);

	do{
		result = IfxTLE9180_getErrorState(handle);		//waitting the ERR port into high
		delay_us(10);		//delay us
		//add cycle index ...


	}while(!result);

    return result;
}

//void Tle9180_spi_interface(IfxTLE9180 *handle, uint32 *pdata)
//{
//	boolean result = FALSE;
//
//	handle->transmit.U = *pdata;
//
//	while(result!=TRUE)
//	{
//		result = (handle->spiIf.spiExchange(handle->spiMasterChannel, (void*)&handle->transmit.U, &handle->receive.U, 1) == 0);
//	}
//	Get_Rx(handle);
//}

void TLE9180_spi_interface(IfxTLE9180 *handle, uint32 *pdata)
{
	handle->transmit.U = *pdata;

	/* Master transfer */
	IfxQspi_writeTransmitFifo(tle9180_spi.spiMaster.qspi, handle->transmit.U);

	while(IfxQspi_getPT1Event(tle9180_spi.spiMaster.qspi));
	Ifx_SizeT count   = (Ifx_SizeT)IfxQspi_getReceiveFifoLevel(tle9180_spi.spiMaster.qspi);
	IfxQspi_read32(tle9180_spi.spiMaster.qspi, &handle->receive.U, count);

	IfxQspi_clearPT1Event(tle9180_spi.spiMaster.qspi);

	Get_Rx(handle);
}


void Get_Rx(IfxTLE9180 *handle)
{
	handle->transmitBuffer[handle->transmit.B.ADDRESS].U = handle->transmit.U;
	handle->receiveBuffer[handle->receive.B.ADDRESS].U = handle->receive.U;
}

void spi_nop(IfxTLE9180 *handle)
{
	uint32 pTx = calcCRC_3(0x320000);
	TLE9180_spi_interface(handle, &pTx);
}

boolean IfxTLE9180_loadStarup_SpiTest(IfxTLE9180 *handle)
{
	boolean result = FALSE;

	spi_nop(handle);

	if(handle->receiveBuffer[0x32].B.ADDRESS == 0x32)		//To read whether the empty register is correct
	{
		result = TRUE;
	}
	else
	{
		delay_us(10);
		Tle9180_ENA_Reset(handle);
	}

	return result;
}

boolean IfxTLE9180_loadStartupConfiguration(IfxTLE9180 *handle)
{
    boolean result = FALSE;

    int i;
    for(i=0; i<(STUP_COMMANDS_SIZE-1); i++)		//add CRC3
	{
    	IfxTLE9180_startupConfig[i].U = calcCRC_3(IfxTLE9180_startupConfig[i].U);
	}
    IfxTLE9180_startupConfig[STUP_COMMANDS_SIZE-1].U = calcCRC_8(&IfxTLE9180_startupConfig[0].U, STUP_COMMANDS_SIZE-1);		//add CRC8
    IfxTLE9180_startupConfig[STUP_COMMANDS_SIZE-1].U = (IfxTLE9180_startupConfig[STUP_COMMANDS_SIZE-1].U << 8) | 0x800000;
    IfxTLE9180_startupConfig[STUP_COMMANDS_SIZE-1].U = calcCRC_3(IfxTLE9180_startupConfig[STUP_COMMANDS_SIZE-1].U);		//add CRC3

    for(int i=0; i<STUP_COMMANDS_SIZE; i++)
    {
    	TLE9180_spi_interface(handle, &IfxTLE9180_startupConfig[i].U);
    }

    delay_us(1);		//Device CRC timing

    spi_nop(handle);

    if(handle->receiveBuffer[0].B.CONFVALID == TRUE)	/* if configuration registers were valid */
    {
    	IfxTLE9180_deactivateSafeOff(handle);		/*Set SOFF to high level and device goes into normal or self-test mode */

		for(i=0; i<READ_MODE_AND_CLEAR_ERR_SIZE; i++)		/* add CRC3 */
		{
			sscTxViewMode_ClearErrFlag[i].U = calcCRC_3(sscTxViewMode_ClearErrFlag[i].U);
			TLE9180_spi_interface(handle, &sscTxViewMode_ClearErrFlag[i].U);
		}

		if(((handle->receiveBuffer[0x40].B.DATA) & 0x80) == 0x80)
		{
			result = TRUE;
		}
	}
	else
	{

	}

    return(result);
}


boolean IfxTLE9180_loadStarup_ReadErrorStatus(IfxTLE9180 *handle)
{
	boolean result = FALSE;

	int i;
	for(i=0; i<ERR_STATUS_SIZE; i++)		//add CRC3
	{
		sscTxStartup_ErrDecetion_Buffer[i].U = calcCRC_3(sscTxStartup_ErrDecetion_Buffer[i].U);
		TLE9180_spi_interface(handle, &sscTxStartup_ErrDecetion_Buffer[i].U);
	}

	//add error bit Judgment and treatment
	uint8 err_cp,err_sd;
	err_cp = handle->receiveBuffer[0x44].B.DATA;
	err_sd = handle->receiveBuffer[0x46].B.DATA;

	if((err_cp&0x18) != 0 || (err_sd&0x82) != 0)	//err_cp and err_sd are equal zero
	{
		delay_ms(5);
		Tle9180_ENA_Reset(handle);
		delay_us(500);
	}
	else
	{
		if((err_sd&0x4) == 1)		//sd_ov_cp
		{
			Tle9180_ENA_Reset(handle);
			delay_us(500);
		}
	}

	uint32 pTx;
	pTx = calcCRC_3(0x460000);		//read "Shutdown errors" register at addr 0x46
	TLE9180_spi_interface(handle, &pTx);

	spi_nop(handle);

	if(((handle->receiveBuffer[0x46].B.DATA) & 0x10) == 0)
	{
		result = TRUE;
	}
	else
	{
		pTx = calcCRC_3(0x650000);				//read CB Measurement Result
		TLE9180_spi_interface(handle, &pTx);

		spi_nop(handle);
	}
	return result;
}



boolean IfxTLE9180_loadStarup_ReadErrorStatus_again(IfxTLE9180 *handle)
{
	boolean result = FALSE;

	int i;
	for(i=0; i<ERR_STATUS_SIZE; i++)		//add CRC3
	{
		sscTxStartup_ErrDecetion_Buffer[i].U = calcCRC_3(sscTxStartup_ErrDecetion_Buffer[i].U);
		TLE9180_spi_interface(handle, &sscTxStartup_ErrDecetion_Buffer[i].U);
	}

	//add error bit Judgment and treatment
	uint8 err_cp,err_sd;
	err_cp = handle->receiveBuffer[0x44].B.DATA;
	err_sd = handle->receiveBuffer[0x46].B.DATA;

	if((err_cp&0x18) != 0 || err_sd != 0)	//err_cp and err_sd are equal zero
	{
		delay_ms(5);
		IfxTLE9180_activateInhibit(handle);		//It needs to be reinitialized, and set INH to low level and device goes into sleep mode
	}
	else
	{
		result = TRUE;
	}

	return result;
}

void IfxTLE9180_ReadOnlyErrorStatus(IfxTLE9180 *handle)
{
	int i;
	for(i=0; i<ERR_STATUS_SIZE; i++)		//add CRC3
	{
		sscTxStartup_ErrDecetion_Buffer[i].U = calcCRC_3(sscTxStartup_ErrDecetion_Buffer[i].U);
		TLE9180_spi_interface(handle, &sscTxStartup_ErrDecetion_Buffer[i].U);
	}
}

boolean IfxTLE9180_loadControlConfiguration(IfxTLE9180 *handle)
{
    int i;
	for(i=0; i<CONTROL_COMMANDS_SIZE; i++)		//add CRC3
	{
		IfxTLE9180_controlConfig[i].U = calcCRC_3(IfxTLE9180_controlConfig[i].U);
		TLE9180_spi_interface(handle, &IfxTLE9180_controlConfig[i].U);
	}
	spi_nop(handle);

	return((handle->receiveBuffer[0x23].B.DATA == handle->transmitBuffer[0x23].B.DATA) ? 1:0);
}

boolean IfxTLE9180_readRegister(IfxTLE9180 *handle)
{
    boolean result;
    uint8 status=0;



    result= (status == 0)?TRUE:FALSE;

    return(result);
}

uint8 IfxTLE9180_Init(IfxTLE9180 *handle, const IfxTLE9180_Config *config)
{
	boolean err = FALSE;
	uint8 i;

	handle->pins= config->pins;
	handle->spiIf= config->spiIf;
	handle->spiMasterChannel= config->spiChannel;

    IfxTLE9180_port_init(handle);

	for(i=0; i<ERR_COUNT; i++)
	{
		err = IfxTLE9180_loadStarup_SpiTest(handle);	/* Is the SPI communication correctly */
		if(err == TRUE)break;
		else if(i==(ERR_COUNT-1))
		{
			if(err == FALSE)
			{return 2;}
		}
	}

	for(i=0; i<ERR_COUNT; i++)
	{
		err = IfxTLE9180_loadStarup_SpiTest(handle);	/* Is the SPI communication correctly */
		if(err == TRUE)break;
		else if(i==(ERR_COUNT-1))
		{
			if(err == FALSE)
			{return 3;}
		}
	}

	for(i=0; i<ERR_COUNT; i++)
	{
		err =  IfxTLE9180_loadStarup_ReadErrorStatus(handle);	/* Is the error flag correctly  */
		if(err == TRUE)break;
		else if(i==(ERR_COUNT-1))
		{
			if(err == FALSE)
			{return 4;}
		}
	}

	for(i=0; i<ERR_COUNT; i++)
	{
		err =  IfxTLE9180_loadStarup_ReadErrorStatus_again(handle);	/* Is the error flag correctly twice, restart initialize if an error was detected */
		if(err == TRUE)break;
		else if(i==(ERR_COUNT-1))
		{
			if(err == FALSE)
			{return 5;}
		}
	}

	for(i=0; i<ERR_COUNT; i++)
	{
		err =  IfxTLE9180_loadStartupConfiguration(handle);	/* Entry normal after configured chip */
		if(err == TRUE)break;
		else if(i==(ERR_COUNT-1))
		{
			if(err == FALSE)
			{return 6;}
		}
	}

	for(i=0; i<ERR_COUNT; i++)
	{
		err =  IfxTLE9180_loadControlConfiguration(handle);	/* setting control register */
		if(err == TRUE)break;
		else if(i==(ERR_COUNT-1))
		{
			if(err == FALSE)
			{return 7;}
		}
	}

	IfxTLE9180_deactivateEnable(&ifxTLE9180);		/*  tle9180 disable output  */

	return FALSE;
}





/*
 * PmsmFoc_InitTLE5012.h
 *
 *  Created on: 2023骞�鏈�4鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_INITTLE5012_H_
#define PMSMFOC_INITTLE5012_H_

#include "Qspi_Init.h"
#include "Configuration.h"

#define SPI2_BUFFER_SIZE 					(1U)
#define IFX_TLE5012_BAUDRATE                (8.0e6)
#define IFX_TLE5012_DATAWIDTH               (32U)

/** \brief QspiCpu global data */

typedef struct
{
	uint32 spi2TxBuffer[SPI2_BUFFER_SIZE];
	uint32 spi2RxBuffer[SPI2_BUFFER_SIZE];
}Data_5012;

typedef struct
{
    struct
    {
        IfxQspi_SpiMaster         spiMaster;        /**< \brief Spi Master handle */
        IfxQspi_SpiMaster_Channel spiMasterChannel; /**< \brief Spi Master Channel handle */
    }drivers;

    Data_5012 pData;

} App_QspiCpu_tle5012;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/


IFX_EXTERN App_QspiCpu_tle5012 g_QspiCpu_5012;


/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
IFX_EXTERN void IfxQspi_Masterinit_tle5012(void);

IFX_INLINE void TLE5012_spi_interface(Data_5012 *pData)
{
	Ifx_SizeT count = 0;
	/* Master transfer */
	IfxQspi_writeTransmitFifo(g_QspiCpu_5012.drivers.spiMaster.qspi, pData->spi2TxBuffer[0]);

	while(IfxQspi_getPT1Event(g_QspiCpu_5012.drivers.spiMaster.qspi));
	IfxQspi_clearPT1Event(g_QspiCpu_5012.drivers.spiMaster.qspi);

	while(count == 0)
	{
		count   = (Ifx_SizeT)IfxQspi_getReceiveFifoLevel(g_QspiCpu_5012.drivers.spiMaster.qspi);
	}

	IfxQspi_read32(g_QspiCpu_5012.drivers.spiMaster.qspi, pData->spi2RxBuffer, count);
	IfxQspi_clearPT1Event(g_QspiCpu_5012.drivers.spiMaster.qspi);
}

#endif /* PMSMFOC_INITTLE5012_H_ */

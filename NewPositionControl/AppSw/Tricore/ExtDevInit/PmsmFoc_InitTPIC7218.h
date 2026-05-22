/*
 * PmsmFoc_InitTPIC7218.h
 *
 *  Created on:
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_INITPTIC7218_H_
#define PMSMFOC_INITPTIC7218_H_

#include "Qspi_Init.h"
#include "Configuration.h"
#include "TPIC7218.h"
#include "Qspi_Init.h"
#include "Configuration.h"

#define SPI0_BUFFER_SIZE 				(2U)
#define IFX_TPIC_BAUDRATE				(8.0e6)
#define IFX_TPIC_DATAWIDTH				(8U)

/** \brief QspiCpu global data */

typedef struct
{
	uint8 spi0TxBuffer[SPI0_BUFFER_SIZE];
	uint8 spi0RxBuffer[SPI0_BUFFER_SIZE];
}Data_7218;

typedef struct
{
    struct
    {
        IfxQspi_SpiMaster         spiMaster;        	/**< \brief Spi Master handle */
        IfxQspi_SpiMaster_Channel spiMasterChannel; 	/**< \brief Spi Master Channel handle */
        IfxQspi_SpiMaster_Channel spiMasterChannel_1; 	/**< \brief Spi Master Channel handle */
    }drivers;

    Data_7218 pData[2];

    uint8 spi_count;
    boolean enable;
    uint8 cs;
    boolean busy;

} App_QspiCpu_tpic7218;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/


IFX_EXTERN App_QspiCpu_tpic7218 g_QspiCpu_7218;


/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
IFX_EXTERN void IfxQspi_Masterinit_tpic7218(void);
IFX_EXTERN void TPIC7218_spi_interface(Data_7218 *pData, uint8 cs);
IFX_EXTERN void TPIC7218_spi_interface_interrupt(Data_7218 *pData, uint8 cs, boolean enable);
#endif /* PMSMFOC_INITTPIC7218_H_ */



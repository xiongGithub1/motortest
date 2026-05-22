/*
 * PmsmFoc_InitTLF35584.h
 *
 *  Created on: 2023骞�鏈�4鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_INITTLF35584_H_
#define PMSMFOC_INITTLF35584_H_

#include "Qspi_Init.h"
#include "Configuration.h"
#include "TLF35584.h"

#define SPI1_BUFFER_SIZE 					1   /**< \brief Tx/Rx Buffer size */
#define IFX_TLF35584_BAUDRATE               (1.0e6)
#define IFX_TLF35584_DATAWIDTH              (16U)

/** \brief QspiCpu global data */
typedef struct
{
    struct
    {
        IfxQspi_SpiMaster         spiMaster;        /**< \brief Spi Master handle */
        IfxQspi_SpiMaster_Channel spiMasterChannel; /**< \brief Spi Master Channel handle */
    }drivers;

} App_QspiCpu_tlf35584;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
IFX_EXTERN App_QspiCpu_tlf35584 g_QspiCpu_35584;


/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
IFX_EXTERN void IfxQspi_Masterinit_tlf35584(void);
void tlf35584_port_init(void);
void TLF35584_spi_interface(uint16 *pTx, uint16 *pRx);

#endif

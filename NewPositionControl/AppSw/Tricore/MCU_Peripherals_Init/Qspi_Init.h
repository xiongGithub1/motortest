/*
 * Qspi_Init.h
 *
 *  Created on: 2023骞�鏈�3鏃�
 *      Author: zhaopinyong
 */

#ifndef QSPI_INIT_H_
#define QSPI_INIT_H_

#include "IfxQspi_SpiMaster.h"
#include "IfxDma.h"
#include "PmsmFoc_UserConfig.h"
#include "Configuration.h"
#include "ConfigurationIsr.h"

#define SPI_2_USE_DMA			FLASE

extern IfxQspi_SpiMaster        spiMasterQspi0;
extern IfxQspi_SpiMaster        spiMasterQspi1;
//extern IfxQspi_SpiMaster        spiMasterQspi2;
//extern IfxQspi_SpiMaster        spiMasterQspi3;

#define SPI_0_MODULE            MODULE_QSPI0
#define SPI_0_HOST_CPU          IfxSrc_Tos_cpu0
#define SPI_0_CLOCK_PIN         TPIC7218_SPI_CLOCK_PIN
#define SPI_0_MOSI_PIN          TPIC7218_SPI_MOSI_PIN
#define SPI_0_MISO_PIN          TPIC7218_SPI_MISO_PIN

#define SPI_1_MODULE            MODULE_QSPI1
#define SPI_1_HOST_CPU          IfxSrc_Tos_cpu0
#define SPI_1_CLOCK_PIN         TLF35584_SPI_CLOCK_PIN
#define SPI_1_MOSI_PIN          TLF35584_SPI_MOSI_PIN
#define SPI_1_MISO_PIN          TLF35584_SPI_MISO_PIN

#define SPI_2_MODULE            MODULE_QSPI2
#define SPI_2_HOST_CPU          IfxSrc_Tos_cpu0
#define SPI_2_CLOCK_PIN         TLE5012_SPI_CLOCK_PIN
#define SPI_2_MOSI_PIN          TLE5012_SPI_MOSI_PIN
#define SPI_2_MISO_PIN          TLE5012_SPI_MISO_PIN

#define SPI_3_MODULE            MODULE_QSPI3
#define SPI_3_HOST_CPU          IfxSrc_Tos_cpu0
#define SPI_3_CLOCK_PIN         TLE9180_SPI_CLOCK_PIN
#define SPI_3_MOSI_PIN          TLE9180_SPI_MOSI_PIN
#define SPI_3_MISO_PIN          TLE9180_SPI_MISO_PIN

IFX_INLINE volatile Ifx_SRC_SRCR *IfxQspi_getPTSrc(Ifx_QSPI *qspi)
{
    uint32 index = IfxQspi_getIndex(qspi);
    return &MODULE_SRC.QSPI.QSPI[index].PT;
}

IFX_INLINE void IfxQspi_clearPT1Event(Ifx_QSPI *qspi)
{
    qspi->FLAGSCLEAR.B.PT1C = 1;
}

IFX_INLINE boolean IfxQspi_getPT1Event(Ifx_QSPI *qspi)
{
    return (qspi->STATUS.B.PT1F == 0) ? TRUE : FALSE;
}


typedef void (*IfxQspi_writeTransmitFifoIfPtrType)(void *, uint32);
typedef boolean (*IfxQspi_getPT1EventIfPtrType)(void *);
typedef uint8 (*IfxQspi_getReceiveFifoLevelIfPtrType)(void *);
typedef void (*IfxQspi_read16IfPtrType)(void *, void *, Ifx_SizeT);
typedef void (*IfxQspi_clearPT1EventIfPtrType)(void *);


typedef struct
{
    IfxQspi_writeTransmitFifoIfPtrType IfxQspi_writeTransmitFifo;
    IfxQspi_getPT1EventIfPtrType IfxQspi_getPT1Event;
    IfxQspi_getReceiveFifoLevelIfPtrType IfxQspi_getReceiveFifoLevel;
    IfxQspi_read16IfPtrType IfxQspi_read16;
    IfxQspi_clearPT1EventIfPtrType IfxQspi_clearPT1Event;
}IfxSpiInterfaces;


/** /brief
 *
 * /param
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_EXTERN void PmsmFoc_Qspi_initQspi(void);
IFX_EXTERN void PmsmFoc_Qspi_initQspi2(void);

#endif /* QSPI_INIT_H_ */

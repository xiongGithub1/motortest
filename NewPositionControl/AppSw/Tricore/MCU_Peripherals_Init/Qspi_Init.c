/*
 * Qspi_Init.c
 *
 *  Created on: 2023骞�鏈�3鏃�
 *      Author: zhaopinyong
 */

#include "Qspi_Init.h"
#include "PmsmFoc_InitTLE9180.h"
#include "PmsmFoc_InitTLE5012.h"
#include "PmsmFoc_InitTPIC7218.h"
#include "PmsmFoc_InitTLF35584.h"

/*
 *  PTIC7218   QSPI0
 *  TLF35584   QSPI1
 *  TLE5012B   QSPI2
 *  TLE9180    QSPI3
 */

//IfxQspi_SpiMaster           spiMasterQspi0;
//IfxQspi_SpiMaster           spiMasterQspi1;
//IfxQspi_SpiMaster           spiMasterQspi2;
//IfxQspi_SpiMaster           spiMasterQspi3;

/*
 ** ============================================================================
 ** @Function    锛歜rief Initialize QSPI1 Module
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Qspi_initQspi0(void)
{
    /* disable interrupts */
    boolean interruptState = IfxCpu_disableInterrupts();

    /* nRST release */
//    tpic7218_nRST_setHigh();

    IfxQspi_Masterinit_tpic7218();

    /* enable interrupts again */
    IfxCpu_restoreInterrupts(interruptState);
}

/*
 ** ============================================================================
 ** @Function    锛歜rief Initialize QSPI1 Module
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Qspi_initQspi1(void)
{
    /* disable interrupts */
    boolean interruptState = IfxCpu_disableInterrupts();

    IfxQspi_Masterinit_tlf35584();

    /* enable interrupts again */
    IfxCpu_restoreInterrupts(interruptState);
}

IFX_INLINE void PmsmFoc_Qspi_initQspi2(void)
{
    /* disable interrupts */
    boolean interruptState = IfxCpu_disableInterrupts();

    IfxQspi_Masterinit_tle5012();

    /* enable interrupts again */
    IfxCpu_restoreInterrupts(interruptState);
}

/*
 ** ============================================================================
 ** @Function    锛歜rief Initialize QSPI3 Module
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Qspi_initQspi3(void)
{
    /* create SPI4 module config */
    IfxQspi_SpiMaster_Config        spiConfig;
    IfxQspi_SpiMaster_initModuleConfig(&spiConfig, &SPI_3_MODULE);

    /* pin configuration */
    const IfxQspi_SpiMaster_Pins spiPins =
    {
        &SPI_3_CLOCK_PIN,  IfxPort_OutputMode_pushPull,
        &SPI_3_MOSI_PIN,  IfxPort_OutputMode_pushPull,
        &SPI_3_MISO_PIN,  IfxPort_InputMode_pullDown,
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    };

    /* set the maximum baudrate */
    spiConfig.base.maximumBaudrate = 50.0e6;

    /* ISR priorities and interrupt target */
    spiConfig.base.txPriority    = 0;			/*  disable interrupt  */
    spiConfig.base.rxPriority    = 0;			/*  disable interrupt  */
    spiConfig.base.erPriority    = ISR_PRIORITY_QSPI3_ERR;
    spiConfig.base.isrProvider   = SPI_3_HOST_CPU;
#if (SPI_3_USE_DMA == TRUE)
    spiConfig.dma.txDmaChannelId = SPI_3_TX_DMA_CH;
    spiConfig.dma.rxDmaChannelId = SPI_3_RX_DMA_CH;
    spiConfig.dma.useDma         = TRUE;
#endif
    spiConfig.pins = &spiPins;

    /* initialize module */
    IfxQspi_SpiMaster_initModule(&tle9180_spi.spiMaster, &spiConfig);

    IfxQspi_configPT1Event(tle9180_spi.spiMaster.qspi, IfxQspi_PhaseTransitionEvent_endOfFrame);		/*  EOF  Set end of frame to PT event  */
    IfxQspi_enablePT1Event(tle9180_spi.spiMaster.qspi, TRUE);

//  IfxPort_setPinPadDriver(spiConfig.pins->mrst->pin.port, spiConfig.pins->mrst->pin.pinIndex, spiConfig.pins->pinDriver);

//  {
//      volatile Ifx_SRC_SRCR *src = IfxQspi_getErrorSrc(&MODULE_QSPI3);
//      IfxSrc_init(src, SPI_3_HOST_CPU, INTERRUPT_QSPI4_ERR);
//      IfxSrc_enable(src);
//  }
}

/*
 ** ============================================================================
 ** @Function    锛歜rief Initialize Used SPI Modules
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
void PmsmFoc_Qspi_initQspi(void)
{
    PmsmFoc_Qspi_initQspi0();
    PmsmFoc_Qspi_initQspi1();
    PmsmFoc_Qspi_initQspi2();
    PmsmFoc_Qspi_initQspi3();		/*  tle9180  */
}


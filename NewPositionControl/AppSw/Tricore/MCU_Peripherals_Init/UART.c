/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include "UART.h"
#include "IfxAsclin_Asc.h"
#include "IfxCpu_Irq.h"
#include "Ifx_Assert.h"
#include "IfxDma_Dma.h"
#include "DMA.h"
#include "Configuration.h"

/*********************************************************************************************************************/
/*------------------------------------------------------Macros-------------------------------------------------------*/
/*********************************************************************************************************************/
/* DMA related Macros */

/* DMA Channel used in this example (0 lowest prio -- 127 highest prio) */
/* When DMA is used as Service Provider, the channel's priority should be equal to the UART related IR priority */
#define DMA_CHANNEL             INTPRIO_ASCLIN0_RX

/* Start address of the DLMU0 - AURIX TC33x */
#define DEST_ADDR               0x90000000

/* ASCLIN UART related Macros */
#define SERIAL_BAUDRATE         8.0e6                      /* Set the baud rate                                    */
#define UART_RX_BUFFER_SIZE     64                          /* Definition of the RX buffer size                     */
#define UART_TX_BUFFER_SIZE     64                          /* Definition of the TX buffer size                     */

/* Definition of the interrupt priorities */
#define INTPRIO_ASCLIN0_TX      14                          /* Triggered when AscLin transmits                      */
#define INTPRIO_ASCLIN0_RX      15                          /* Triggered when AscLin receives                       */
#define INTPRIO_DMA             16                          /* Triggered when a DMA transaction is finished         */

/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/
uint32 g_correctTransactions = 0;                       /* Incremented when a correct DMA transaction is finished   */

IfxDma_Dma_Channel g_chn;                               /* DMA channel handle                                       */

static IfxAsclin_Asc g_ascHandle;                       /* Declaration of the ASC handle                            */

/* Declaration of the FIFOs parameters */
static uint8 g_ascTxBuffer[UART_TX_BUFFER_SIZE + sizeof(Ifx_Fifo) + 8];
static uint8 g_ascRxBuffer[UART_RX_BUFFER_SIZE + sizeof(Ifx_Fifo) + 8];

uint8 g_txData[32] =
{
	'A', 'A', 'A', 'A',
	'B', 'B', 'B', 'B',
	'C', 'C', 'C', 'C',
	'D', 'D', 'D', 'D',
	'E', 'E', 'E', 'E',
	'F', 'F', 'F', 'F',
	'G', 'G', 'G', 'G',
	'H', 'H', 'H', 'H',
};

Ifx_SizeT g_count;

/*********************************************************************************************************************/
/*---------------------------------------------Function Implementations----------------------------------------------*/
/*********************************************************************************************************************/
/* Interrupt triggered when the Tx PIN of the UART sends data */
IFX_INTERRUPT(asclin0TxISR, 0, INTPRIO_ASCLIN0_TX);

void asclin0TxISR(void)
{
    IfxAsclin_Asc_isrTransmit(&g_ascHandle);
}

/* Interrupt triggered when the DMA finishes a transaction */
IFX_INTERRUPT(prio_DMA, 0, INTPRIO_DMA);

void prio_DMA(void)
{
    g_correctTransactions++;
}

/* This function initializes the ASCLIN UART module */
void asclin_uart_init(void)
{
    /* Initialize an instance of IfxAsclin_Asc_Config with default values */
    IfxAsclin_Asc_Config ascConfig;
    IfxAsclin_Asc_initModuleConfig(&ascConfig, &MODULE_ASCLIN0);

    /* Set the desired baud rate */
    ascConfig.baudrate.baudrate = SERIAL_BAUDRATE;

    /* ISR priorities and interrupt service provider */
    ascConfig.interrupt.txPriority = INTPRIO_ASCLIN0_TX;
    ascConfig.interrupt.rxPriority = INTPRIO_ASCLIN0_RX;
    ascConfig.interrupt.typeOfService = IfxSrc_Tos_cpu0;

    /* FIFO configuration */
    ascConfig.txBuffer = &g_ascTxBuffer;
    ascConfig.txBufferSize = UART_TX_BUFFER_SIZE;

    ascConfig.rxBuffer = &g_ascRxBuffer;
    ascConfig.rxBufferSize = UART_RX_BUFFER_SIZE;

    /* Pin configuration */
    const IfxAsclin_Asc_Pins pins =
    {
        NULL_PTR,       IfxPort_InputMode_pullUp,       /* CTS port pin not used   */
        &UART_PIN_RX,   IfxPort_InputMode_pullUp,       /* RX port pin             */
        NULL_PTR,       IfxPort_OutputMode_pushPull,    /* RTS port pin not used   */
        &UART_PIN_TX,   IfxPort_OutputMode_pushPull,    /* TX port pin             */
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    };
    ascConfig.pins = &pins;

    IfxAsclin_Asc_initModule(&g_ascHandle, &ascConfig); /* Initialize module with above parameters   */

//    /* Modification of the TOS for the Rx related interruption */
//    /* Change from CPU0 (previously defined above) to DMA */
//    volatile Ifx_SRC_SRCR *src;
//    src = IfxAsclin_getSrcPointerRx(ascConfig.asclin);
//
//    /* Assign DMA as Service Provider when INTPRIO_ASCLIN0_RX is triggered */
//    IfxSrc_init(src, IfxSrc_Tos_dma, INTPRIO_ASCLIN0_RX);
//
//    IfxAsclin_enableRxFifoFillLevelFlag(ascConfig.asclin, TRUE);
//    IfxSrc_enable(src);
}
/* Transmit data stored in the global variable g_txData[] on the UART via TX */
void UART_send_data(const void *data, sint16 *count)
{
    IfxAsclin_Asc_write(&g_ascHandle, data, count, TIME_INFINITE); /* Transmit data via TX */
}



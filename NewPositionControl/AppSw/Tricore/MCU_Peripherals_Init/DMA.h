/*
 * DMA_TIM.h
 *
 *  Created on: 2023.12.10
 *      Author: zhaopinyong
 */

#ifndef DMA_TIM_H_
#define DMA_TIM_H_


#include "Ifx_Types.h"
#include "IfxDma_Dma.h"
#include "IfxDma.h"

#define NO_FAILURE                  0                            /* No failure value                                */


extern uint32 g_dmaDesAddressPFB1[2];
extern uint32 g_dmaDesAddressPFB2[2];
extern uint32 g_dmaDesAddressPFB3[2];

extern uint32 g_dmaDesAddressUSART_TX[10];
extern uint32 g_dmaDesAddressUSART_RX[10];

/*********************************************************************************************************************/
/*--------------------------------------------------Data Structures--------------------------------------------------*/
/*********************************************************************************************************************/
typedef struct
{
    IfxDma_Dma                dmaHandle;                         /* Module handle to HW module SFR set              */
    IfxDma_Dma_Config         dmaConfig;                         /* Module configuration structure                  */
    IfxDma_Dma_ChannelConfig  dmaChNCfg;                         /* DMA whole channel configurations                */
    IfxDma_Dma_Channel        dmaChannel;                        /* DMA channel configuration set                   */
    uint32                    successfulDmaTransaction;          /* Number of successful DMA transactions           */
    uint32                    failedDmaTransaction;              /* Number of failed DMA transactions               */
    void                     *pSourceAddressForDmaTransfer;      /* DMA data source address - reload value          */
    void                     *pDestinationAddressForDmaTransfer; /* DMA data destination address - reload v.        */
} dmaParams;

extern void DMA_TIMinit(void);
void DMA_TLE9180_PFB1_init(void);
void DMA_TLE9180_PFB2_init(void);
void DMA_TLE9180_PFB3_init(void);
void DMA_ASC_USART_init(void);

#endif /* DMA_TIM_H_ */

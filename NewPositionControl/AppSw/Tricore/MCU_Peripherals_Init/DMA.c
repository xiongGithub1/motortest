/*
 * DMA_TIM.c
 *
 *  Created on: 2023.12.10
 *      Author: zhaopinyong
 */

#include "DMA.h"
#include "Configuration.h"
#include "DMA_Config.h"
#include "Gtm_TimInit.h"
#include "IfxAsclin.h"

dmaParams g_DMA;                                    /* Global DMA configuration and control structure   */

#pragma align 32
uint32 g_dmaDesAddressPFB1[2];
uint32 g_dmaDesAddressPFB2[2];
uint32 g_dmaDesAddressPFB3[2];
#pragma align 32

#pragma align 32
uint32 g_dmaDesAddressUSART_TX[10] =
{
		0,
		1,
		2,
		3,
		4,
		5,
		6,
		7,
		8,
		0x7F800000,
};

uint32 g_dmaDesAddressUSART_RX[10];
#pragma align 32

void DMA_TIMinit(void)
{
	DMA_TLE9180_PFB1_init();
	DMA_TLE9180_PFB2_init();
	DMA_TLE9180_PFB3_init();
}


/* Initialize the DMA module */
void DMA_TLE9180_PFB1_init(void)
{
    /* Load default module configuration into configuration structure */
    IfxDma_Dma_initModuleConfig(&g_DMA.dmaConfig, &MODULE_DMA);

    /* Initialize module with configuration. */
    IfxDma_Dma_initModule(&g_DMA.dmaHandle, &g_DMA.dmaConfig);

    /* Get/initialize DMA channel configuration for all DMA channels otherwise use &g_Dma.dmaChannel as target */
    IfxDma_Dma_initChannelConfig(&g_DMA.dmaChNCfg, &g_DMA.dmaHandle);

    /* Set desired DMA channel: Channel 0 is used */
    g_DMA.dmaChNCfg.channelId = DMA_CHANNEL_PFB1;

    /* Hardware request enable */
    g_DMA.dmaChNCfg.hardwareRequestEnabled = TRUE;

    g_DMA.dmaChNCfg.destinationAddress = (uint32)g_dmaDesAddressPFB1;
    g_DMA.dmaChNCfg.destinationAddressCircularRange = IfxDma_ChannelIncrementCircular_8;
    g_DMA.dmaChNCfg.destinationCircularBufferEnabled = TRUE;
    g_DMA.dmaChNCfg.transferCount = 2;

    g_DMA.dmaChNCfg.shadowControl = IfxDma_ChannelShadow_dstDirectWrite;
    g_DMA.dmaChNCfg.shadowAddress = (uint32)g_dmaDesAddressPFB1;

    g_DMA.dmaChNCfg.operationMode = IfxDma_ChannelOperationMode_continuous;
    g_DMA.dmaChNCfg.requestMode = IfxDma_ChannelRequestMode_completeTransactionPerRequest;
    g_DMA.dmaChNCfg.moveSize = IfxDma_ChannelMoveSize_32bit;
    g_DMA.dmaChNCfg.blockMode = IfxDma_ChannelMove_1;

	g_DMA.dmaChNCfg.sourceAddress = 0xF0102000u;	//GTM_TIM2_CH1_GPR0;
	g_DMA.dmaChNCfg.sourceAddressCircularRange  = IfxDma_ChannelIncrementCircular_8;
	g_DMA.dmaChNCfg.sourceCircularBufferEnabled = TRUE;

    /* Setup the specific DMA channel configuration */
    IfxDma_Dma_initChannel(&g_DMA.dmaChannel, &g_DMA.dmaChNCfg);
}

void DMA_TLE9180_PFB2_init(void)
{
    /* Load default module configuration into configuration structure */
    IfxDma_Dma_initModuleConfig(&g_DMA.dmaConfig, &MODULE_DMA);

    /* Initialize module with configuration. */
    IfxDma_Dma_initModule(&g_DMA.dmaHandle, &g_DMA.dmaConfig);

    /* Get/initialize DMA channel configuration for all DMA channels otherwise use &g_Dma.dmaChannel as target */
    IfxDma_Dma_initChannelConfig(&g_DMA.dmaChNCfg, &g_DMA.dmaHandle);

    /* Set desired DMA channel: Channel 0 is used */
    g_DMA.dmaChNCfg.channelId = DMA_CHANNEL_PFB2;

    /* Hardware request enable */
    g_DMA.dmaChNCfg.hardwareRequestEnabled = TRUE;

    g_DMA.dmaChNCfg.destinationAddress = (uint32)g_dmaDesAddressPFB2;
    g_DMA.dmaChNCfg.destinationAddressCircularRange = IfxDma_ChannelIncrementCircular_8;
    g_DMA.dmaChNCfg.destinationCircularBufferEnabled = TRUE;
    g_DMA.dmaChNCfg.transferCount = 2;

    g_DMA.dmaChNCfg.shadowControl = IfxDma_ChannelShadow_dstDirectWrite;
    g_DMA.dmaChNCfg.shadowAddress = (uint32)g_dmaDesAddressPFB2;

    g_DMA.dmaChNCfg.operationMode = IfxDma_ChannelOperationMode_continuous;
    g_DMA.dmaChNCfg.requestMode = IfxDma_ChannelRequestMode_completeTransactionPerRequest;
    g_DMA.dmaChNCfg.moveSize = IfxDma_ChannelMoveSize_32bit;
    g_DMA.dmaChNCfg.blockMode = IfxDma_ChannelMove_1;

	g_DMA.dmaChNCfg.sourceAddress = 0xF0102080u;  //GTM_TIM2_CH1_GPR0;
	g_DMA.dmaChNCfg.sourceAddressCircularRange  = IfxDma_ChannelIncrementCircular_8;
	g_DMA.dmaChNCfg.sourceCircularBufferEnabled = TRUE;

    /* Setup the specific DMA channel configuration */
    IfxDma_Dma_initChannel(&g_DMA.dmaChannel, &g_DMA.dmaChNCfg);
}

void DMA_TLE9180_PFB3_init(void)
{
    /* Load default module configuration into configuration structure */
    IfxDma_Dma_initModuleConfig(&g_DMA.dmaConfig, &MODULE_DMA);

    /* Initialize module with configuration. */
    IfxDma_Dma_initModule(&g_DMA.dmaHandle, &g_DMA.dmaConfig);

    /* Get/initialize DMA channel configuration for all DMA channels otherwise use &g_Dma.dmaChannel as target */
    IfxDma_Dma_initChannelConfig(&g_DMA.dmaChNCfg, &g_DMA.dmaHandle);

    /* Set desired DMA channel: Channel 0 is used */
    g_DMA.dmaChNCfg.channelId = DMA_CHANNEL_PFB3;

    /* Hardware request enable */
    g_DMA.dmaChNCfg.hardwareRequestEnabled = TRUE;

    g_DMA.dmaChNCfg.destinationAddress = (uint32)g_dmaDesAddressPFB3;
    g_DMA.dmaChNCfg.destinationAddressCircularRange = IfxDma_ChannelIncrementCircular_8;
    g_DMA.dmaChNCfg.destinationCircularBufferEnabled = TRUE;
    g_DMA.dmaChNCfg.transferCount = 2;

    g_DMA.dmaChNCfg.shadowControl = IfxDma_ChannelShadow_dstDirectWrite;
    g_DMA.dmaChNCfg.shadowAddress = (uint32)g_dmaDesAddressPFB3;

    g_DMA.dmaChNCfg.operationMode = IfxDma_ChannelOperationMode_continuous;
    g_DMA.dmaChNCfg.requestMode = IfxDma_ChannelRequestMode_completeTransactionPerRequest;
    g_DMA.dmaChNCfg.moveSize = IfxDma_ChannelMoveSize_32bit;
    g_DMA.dmaChNCfg.blockMode = IfxDma_ChannelMove_1;

	g_DMA.dmaChNCfg.sourceAddress = 0xF0102100u;  //GTM_TIM2_CH2_GPR0;
	g_DMA.dmaChNCfg.sourceAddressCircularRange  = IfxDma_ChannelIncrementCircular_8;
	g_DMA.dmaChNCfg.sourceCircularBufferEnabled = TRUE;

    /* Setup the specific DMA channel configuration */
    IfxDma_Dma_initChannel(&g_DMA.dmaChannel, &g_DMA.dmaChNCfg);
}

void DMA_ASC_USART_init(void)
{
    /* Load default module configuration into configuration structure */
    IfxDma_Dma_initModuleConfig(&g_DMA.dmaConfig, &MODULE_DMA);

    /* Initialize module with configuration. */
    IfxDma_Dma_initModule(&g_DMA.dmaHandle, &g_DMA.dmaConfig);

    /* Get/initialize DMA channel configuration for all DMA channels otherwise use &g_Dma.dmaChannel as target */
    IfxDma_Dma_initChannelConfig(&g_DMA.dmaChNCfg, &g_DMA.dmaHandle);

    /* Set desired DMA channel: Channel 0 is used */
    g_DMA.dmaChNCfg.channelId = DMA_CHANNEL_USART;

    /* Hardware request enable */
    g_DMA.dmaChNCfg.hardwareRequestEnabled = TRUE;
    g_DMA.dmaChNCfg.destinationAddress = 0xF0000644u; //(uint32)ASCLIN0_TXDATA.B.DATA;

    g_DMA.dmaChNCfg.destinationAddressCircularRange = IfxDma_ChannelIncrementCircular_none;
    g_DMA.dmaChNCfg.destinationCircularBufferEnabled = TRUE;

    g_DMA.dmaChNCfg.transferCount = 2;

    g_DMA.dmaChNCfg.shadowControl = IfxDma_ChannelShadow_dstDirectWrite;
    g_DMA.dmaChNCfg.shadowAddress = 0xF0000644u;	//(uint32)ASCLIN0_TXDATA.B.DATA;

    g_DMA.dmaChNCfg.operationMode = IfxDma_ChannelOperationMode_continuous;
    g_DMA.dmaChNCfg.requestMode = IfxDma_ChannelRequestMode_completeTransactionPerRequest;
    g_DMA.dmaChNCfg.moveSize = IfxDma_ChannelMoveSize_32bit;
    g_DMA.dmaChNCfg.blockMode = IfxDma_ChannelMove_4;

	g_DMA.dmaChNCfg.sourceAddress = (uint32)g_dmaDesAddressUSART_TX;
	g_DMA.dmaChNCfg.sourceAddressCircularRange  = IfxDma_ChannelIncrementCircular_32;
	g_DMA.dmaChNCfg.sourceCircularBufferEnabled = TRUE;

    /* Setup the specific DMA channel configuration */
    IfxDma_Dma_initChannel(&g_DMA.dmaChannel, &g_DMA.dmaChNCfg);
}



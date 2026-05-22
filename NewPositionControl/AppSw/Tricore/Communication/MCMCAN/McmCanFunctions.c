/*
 * McmCanFunctions.c
 *
 *  Created on: 2023Äê6ÔÂ19ÈÕ
 *      Author: zhaopinyong
 */

#include "McmCanFunctions.h"
#include "Main_Program.h"
#include <testfiles/UpperComputerData.h>
/* Definition of CAN FD use cases */
const canFdUseCaseConfigType        g_useCaseConf[4] =
{
   {0, CAN_NODE0_TX_ID0, IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8 },
   {0, CAN_NODE0_TX_ID1, IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8 },
   {0, CAN_NODE0_TX_ID2, IfxCan_MessageIdLength_standard, IfxCan_FrameMode_fdLong, IfxCan_DataLengthCode_32 },
   {0, CAN_NODE0_TX_ID102, IfxCan_MessageIdLength_standard, IfxCan_FrameMode_fdLongAndFast, IfxCan_DataLengthCode_64 }
};

/* Definition of Message Objects use cases */
IfxCan_Filter g_filterStandardIdConfiguration[NUMBER_OF_STND_ID_FILTERS] =
{
    { 0, IfxCan_FilterElementConfiguration_storeInRxBuffer,  IfxCan_FilterType_classic,   0x130, 0x7FF,  IfxCan_RxBufferId_0 },
    { 1, IfxCan_FilterElementConfiguration_storeInRxBuffer,  IfxCan_FilterType_classic,   0x281, 0x7FF,  IfxCan_RxBufferId_1 },
    { 2, IfxCan_FilterElementConfiguration_storeInRxBuffer,  IfxCan_FilterType_classic,   0x381, 0x7FF,  IfxCan_RxBufferId_2 },
    { 3, IfxCan_FilterElementConfiguration_storeInRxBuffer,  IfxCan_FilterType_classic,   0x481, 0x7FF,  IfxCan_RxBufferId_3 },
    { 4, IfxCan_FilterElementConfiguration_storeInRxBuffer,  IfxCan_FilterType_classic,   0x104, 0x7FF,  IfxCan_RxBufferId_4 },
    { 5, IfxCan_FilterElementConfiguration_storeInRxBuffer,  IfxCan_FilterType_classic,   0x105, 0x7FF,  IfxCan_RxBufferId_5 },
    { 6, IfxCan_FilterElementConfiguration_storeInRxBuffer,  IfxCan_FilterType_classic,   0x106, 0x7FF,  IfxCan_RxBufferId_6 },
    { 7, IfxCan_FilterElementConfiguration_storeInRxBuffer,  IfxCan_FilterType_classic,   0x107, 0x7FF,  IfxCan_RxBufferId_7 }
};


/*
 ** ============================================================================
 ** @Function     Interrupt callback function
 ** @Description
 ** @Parameters
 ** @Returns
 ** @Date
 ** ============================================================================
 */
uint32  ooop;

void can0node0IsrRxHandler(void)
{
	IfxCan_Node_clearInterruptFlag(g_CanBasic.drivers.canNode[0].node, IfxCan_Interrupt_messageStoredToDedicatedRxBuffer);

	ooop++;

	Can0node0_RxBuffer();
}

/*
 ** ============================================================================
 ** @Function     Interrupt callback function
 ** @Description
 ** @Parameters
 ** @Returns
 ** @Date
 ** ============================================================================
 */
void can0node1IsrRxHandler(void)
{
	IfxCan_Node_clearInterruptFlag(g_CanBasic.drivers.canNode[1].node, IfxCan_Interrupt_messageStoredToDedicatedRxBuffer);
	Can0node1_RxBuffer();
}

void Can0node0_TxBuffer(void)
{
	static uint32 i=0;

	uint32 txdata[8] = {0xaaaaaaaa, ++i, 0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x55555555, 0x66666666};
//	CanTxBuffer(&g_CanBasic.drivers.canNode[0], &g_useCaseConf[3], &txdata[0]);
}

void Can0node1_TxBuffer(void)
{
	static uint32 i=0;

	uint32 txdata[8] = {0xaaaaaaaa, ++i, 0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x55555555, 0x66666666};
//	CanTxBuffer(&g_CanBasic.drivers.canNode[1], &g_useCaseConf[3], &txdata[0]);
}


uint32* Can0node0_RxBuffer(void)
{
//#if (ISR_PRIORITY_CAN0_NODE0_RX>0)
	IfxCan_RxBufferId rxBufferId = IfxCan_RxBufferId_0;
//
//    while(!IfxCan_Node_isRxBufferNewDataUpdated(g_CanBasic.drivers.canNode[0].node, rxBufferId))
//    {
//        rxBufferId++;
//    }
//
//    g_CanBasic.drivers.canRxMsgObj[0][rxBufferId].bufferNumber = (uint8)rxBufferId;
//
//    return CanRxBuffer(&g_CanBasic.drivers.canNode[0], &g_CanBasic.drivers.canRxMsgObj[0][rxBufferId], (uint32*)&g_CanBasic.Data.canNode0MsgData[rxBufferId][0]);

//#else

    for(uint8 i=0;i<NUMBER_OF_STND_ID_FILTERS;i++)
    {
    	if(IfxCan_Node_isRxBufferNewDataUpdated(g_CanBasic.drivers.canNode[0].node, i))
    	{
    		g_CanBasic.CAN_Rx_flag = 1;
    		g_CanBasic.drivers.canRxMsgObj[0][i].bufferNumber = i;
    		return CanRxBuffer(&g_CanBasic.drivers.canNode[0], &g_CanBasic.drivers.canRxMsgObj[0][i], (uint32*)&g_CanBasic.Data.canNode0MsgData[i][0]);
    	}
    }
    return NULL;

//#endif
}

uint32* Can0node1_RxBuffer(void)
{
#if (ISR_PRIORITY_CAN0_NODE1_RX>0)
	IfxCan_RxBufferId rxBufferId = IfxCan_RxBufferId_0;

    while(!IfxCan_Node_isRxBufferNewDataUpdated(g_CanBasic.drivers.canNode[1].node, rxBufferId))
    {
        rxBufferId++;
    }

    g_CanBasic.drivers.canRxMsgObj[1][rxBufferId].bufferNumber = (uint8)rxBufferId;

    return CanRxBuffer(&g_CanBasic.drivers.canNode[1], &g_CanBasic.drivers.canRxMsgObj[1][rxBufferId], (uint32*)&g_CanBasic.Data.canNode1MsgData[rxBufferId]);

#endif
}
/*
 ** ============================================================================
 ** @Function     IFX_INLINE function
 ** @Description
 **               CanTxBuffer(&g_CanBasic.drivers.canNode[0], &g_CanBasic.drivers.canRxMsgObj, &g_CanBasic.Data.canNode0Msg0Data[0]);
 ** @Parameters
 ** @Returns
 ** @Date
 ** ============================================================================
 */


uint32* CanRxBuffer(IfxCan_Can_Node *node, IfxCan_Message *msg, uint32 *rxData)
{
    IfxCan_Can_readMessage(node, msg, rxData);
    if(msg->messageId==0x100){
    	UpperComputer_rxFd_Data=rxData;
//    	parsingDataF();
    }
    if(msg->messageId==0x281){
    	captureCardData1=rxData;
    }
    if(msg->messageId==0x381){
    	captureCardData2=rxData;
    }
    return rxData;
}

/*
 ** ============================================================================
 ** @Function    IFX_INLINE function
 ** @Description
 **               uint32 txdata[8] = {0xaaaa, 0x5555, 0, 0, 0, 0, 0, 0};
 **               CanTxBuffer(&g_CanBasic.drivers.canNode[0], &g_useCaseConf[0], &txdata[0]);
 **
 ** @Parameters   type: Compatible with classic CAN, CANFD or CAN2.0 is available
 **               g_useCaseConf[x]: You can select different types by x
 ** @Returns
 ** @Date
 ** ============================================================================
 */
void CanTxBuffer(IfxCan_Can_Node *node, const canFdUseCaseConfigType *type, uint32 *txdata)
{
	IfxCan_Message msg;

	/* msg */
	IfxCan_Can_initMessage(&msg);
	msg.bufferNumber = type->number;
	msg.dataLengthCode = type->messageLen;
	msg.frameMode = type->frameMode;
	msg.messageId = type->messageId;
	msg.messageIdLength = type->messageIdLength;

	/* send msg to node */
	IfxCan_Can_sendMessage(node, &msg, &txdata[0]);
}

/* bus off and error handler  */
void CAN0node0_B0Handler(void)
{
	Ifx_CAN   *canSfr =  &MODULE_CAN0;

	if (CAN0_IR0.B.BO == 1)
	{
		if ((CAN0_PSR0.B.BO == 1) && (CAN0_CCCR0.B.INIT == 1))
		{
			Ifx_CAN_N *nodeSfr = IfxCan_getNodePointer(canSfr,(IfxCan_NodeId)0);
			//cancel all pending request
			IfxCan_Node_setTxBufferCancellationRequest(nodeSfr,IfxCan_TxBufferId_0);

			CAN0_ECR0.B.TEC = 0x00;
			CAN0_ECR0.B.REC = 0x00;
			//CAN1_PSR0.B.EW = 0x0;

			CAN0_CCCR0.U &= ~(0x03);
		}

		CAN0_IR0.U = 0x02000000;
        if(CAN0_IR0.B.BO == 1)
        {
        	CAN0_IR0.U = 0x02000000;
        }

        ErrFlag.CAN0_node0Fault = 1;
	}
}





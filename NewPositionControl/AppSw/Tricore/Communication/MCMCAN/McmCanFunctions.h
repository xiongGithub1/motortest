/*
 * McmCanFunctions.h
 *
 *  Created on: 2023Äê6ÔÂ19ÈÕ
 *      Author: zhaopinyong
 */

#ifndef MCMCANFUNCTIONS_H_
#define MCMCANFUNCTIONS_H_

#include "McmCAN.h"

#define     CAN_NODE0_TX_ID0     	0x111
#define     CAN_NODE0_TX_ID1     	0x112
#define     CAN_NODE0_TX_ID2     	0x113
#define     CAN_NODE0_TX_ID3     	0x114
#define     CAN_NODE0_RX_ID0        0x115
#define     CAN_NODE0_RX_ID1        0x116
#define     CAN_NODE0_RX_ID2        0x117

#define     CAN_NODE1_TX_ID0     	0x121
#define     CAN_NODE1_TX_ID1     	0x122
#define     CAN_NODE1_TX_ID2     	0x123
#define     CAN_NODE1_TX_ID3        0x124

#define     CAN_NODE0_TX_ID102     	0x102

typedef struct
{
	uint8	number : 8;
    uint32 messageId : 29;                              /* Define the standard or extended message ID value          */
    IfxCan_MessageIdLength messageIdLength;             /* Define the length of the message ID                       */
    IfxCan_FrameMode frameMode : 2;                     /* Define frame mode to be used                              */
    IfxCan_DataLengthCode messageLen : 4;               /* Define length of the transmitted data (number of bytes)   */
} canFdUseCaseConfigType;

IFX_EXTERN const canFdUseCaseConfigType	g_useCaseConf[4];

IFX_EXTERN IfxCan_Filter g_filterStandardIdConfiguration[NUMBER_OF_STND_ID_FILTERS];


IFX_EXTERN void CanTxBuffer(IfxCan_Can_Node *node, const canFdUseCaseConfigType *type, uint32 *txdata);
IFX_EXTERN uint32* CanRxBuffer(IfxCan_Can_Node *node, IfxCan_Message *msg, uint32 *Data);

IFX_EXTERN void Can0node0_TxBuffer(void);
IFX_EXTERN void Can0node1_TxBuffer(void);
IFX_EXTERN uint32* Can0node0_RxBuffer(void);
IFX_EXTERN uint32* Can0node1_RxBuffer(void);
IFX_EXTERN void can0node0IsrRxHandler(void);
IFX_EXTERN void can0node1IsrRxHandler(void);

IFX_EXTERN void CAN0node0_B0Handler(void);
extern uint32 * UpperComputer_rxFd_Data;
#endif /* MCMCANFUNCTIONS_H_ */

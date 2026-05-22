/*
 * McmCAN.c
 *
 *  Created on: 2023Äê6ÔÂ19ÈÕ
 *      Author: zhaopinyong
 */

#include "McmCAN.h"
#include "ConfigurationIsr.h"
#include "McmCanFunctions.h"

/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/
App_McmCanBasic g_CanBasic;

void initMcmcan(void)
{
	/* disable interrupts */
	boolean interruptState = IfxCpu_disableInterrupts();
	IfxCan_Can_Config canConfig;
	IfxCan_Can_initModuleConfig(&canConfig, &MODULE_CAN0);

	/* initialize module */
	IfxCan_Can_initModule(&g_CanBasic.drivers.can[0], &canConfig);

	initMcmcan0Node0_tle9252();
	initMcmcan0Node1_tle9251();
	/* enable interrupts again */
	IfxCpu_restoreInterrupts(interruptState);
}

void initMcmcan0Node0_tle9252(void)
{
	/* create node configuration */
	/*CAN 0 Node0 */
	IfxCan_Can_NodeConfig nodeConfig;
	IfxCan_Can_initNodeConfig(&nodeConfig, &g_CanBasic.drivers.can[0]);

	/* nodeConfig */
	nodeConfig.nodeId = IfxCan_NodeId_0;
	nodeConfig.frame.type = IfxCan_FrameType_transmitAndReceive;
	nodeConfig.frame.mode = IfxCan_FrameMode_fdLongAndFast; /*  CANFD   */
	nodeConfig.txConfig.txBufferDataFieldSize = IfxCan_DataFieldSize_64; /*   64 Byte   */
	nodeConfig.baudRate.baudrate = 0.5e+6;
	nodeConfig.fastBaudRate.baudrate = 2e+6;

	nodeConfig.filterConfig.standardListSize = NUMBER_OF_STND_ID_FILTERS;
	nodeConfig.filterConfig.messageIdLength = IfxCan_MessageIdLength_both;
	nodeConfig.filterConfig.standardFilterForNonMatchingFrames = IfxCan_NonMatchingFrame_reject;
//	nodeConfig.filterConfig.standardFilterForNonMatchingFrames = IfxCan_NonMatchingFrame_acceptToRxFifo0;

	/* rxConfig */
	nodeConfig.rxConfig.rxBufferDataFieldSize = IfxCan_DataFieldSize_64;

	/* nodeConfig.pins */
	IfxCan_Can_Pins pins;
	pins.rxPin = &TLE9252_RXD;
	pins.rxPinMode = IfxPort_InputMode_pullUp;
	pins.txPin = &TLE9252_TXD;
	pins.txPinMode = IfxPort_OutputMode_pushPull;
	pins.padDriver = IfxPort_PadDriver_cmosAutomotiveSpeed2;
	nodeConfig.pins = &pins;

#if(ISR_PRIORITY_CAN0_NODE0_RX>0)
	{
		/* For interrupt configuration user needs to configure the priority and select one of the 16 interrupt lines*/
		nodeConfig.interruptConfig.reint.priority = ISR_PRIORITY_CAN0_NODE0_RX;
		nodeConfig.interruptConfig.reint.interruptLine = IfxCan_InterruptLine_1;
		nodeConfig.interruptConfig.reint.typeOfService = IfxCpu_Irq_getTos(IfxCpu_getCoreIndex());
		nodeConfig.interruptConfig.messageStoredToDedicatedRxBufferEnabled = TRUE;
	}
#endif

//	{ /* The bus off interrupt line is always open for easy loop viewing  */
//		nodeConfig.interruptConfig.boff.priority = ISR_PRIORITY_CAN0_NODE0_BO;
//		nodeConfig.interruptConfig.boff.interruptLine = IfxCan_InterruptLine_2;
//		nodeConfig.interruptConfig.boff.typeOfService = IfxCpu_Irq_getTos(IfxCpu_getCoreIndex());
//	}

	/* initialize module */
	IfxCan_Can_initNode(&g_CanBasic.drivers.canNode[nodeConfig.nodeId], &nodeConfig);

	{
#if(ISR_PRIORITY_CAN0_NODE0_BO>0)
		/* Whether the bus shutdown is interrupted  */
		Ifx_CAN_N *nodeSfr = IfxCan_getNodePointer(g_CanBasic.drivers.canNode[nodeConfig.nodeId].can, nodeConfig.nodeId);
		/* enable configuration change CCCR.CCE = 1 */
		IfxCan_Node_enableConfigurationChange(nodeSfr);
		/* Enable interrupts in CAN */
		IfxCan_Node_enableInterrupt(nodeSfr, IfxCan_Interrupt_busOffStatus);
		/* disable configuration change CCCR.CCE = 0 */
		IfxCan_Node_disableConfigurationChange(nodeSfr);
#endif
	}

	/* Initialise the filter structure */
	for (int i = 0; i < NUMBER_OF_STND_ID_FILTERS; i++)
	{
		IfxCan_Can_setStandardFilter(&g_CanBasic.drivers.canNode[0], &g_filterStandardIdConfiguration[i]);
	}

	Tle9252PortModeSet();
	Tle9252EnterNormalMode();
}

void initMcmcan0Node1_tle9251(void)
{
	/* create node configuration */
	/*CAN 0 Node1 */
	IfxCan_Can_NodeConfig nodeConfig;
	IfxCan_Can_initNodeConfig(&nodeConfig, &g_CanBasic.drivers.can[0]);

	/* nodeConfig */
	nodeConfig.nodeId = IfxCan_NodeId_1;
	nodeConfig.frame.type = IfxCan_FrameType_transmitAndReceive;
	nodeConfig.frame.mode = IfxCan_FrameMode_fdLongAndFast; /*  CAN   */
	nodeConfig.txConfig.txBufferDataFieldSize = IfxCan_DataFieldSize_64; /*   8 Byte   */
	nodeConfig.baudRate.baudrate = 0.5e+6;
	nodeConfig.fastBaudRate.baudrate = 2e+6;

    nodeConfig.filterConfig.standardListSize = NUMBER_OF_STND_ID_FILTERS;
    nodeConfig.filterConfig.messageIdLength = IfxCan_MessageIdLength_both;
    nodeConfig.filterConfig.standardFilterForNonMatchingFrames = IfxCan_NonMatchingFrame_reject;

	/* rxConfig */
	nodeConfig.rxConfig.rxBufferDataFieldSize = IfxCan_DataFieldSize_64;


	/* nodeConfig.pins */
	IfxCan_Can_Pins pins;
	pins.rxPin = &TLE9251_RXD;
	pins.rxPinMode = IfxPort_InputMode_pullUp;
	pins.txPin = &TLE9251_TXD;
	pins.txPinMode = IfxPort_OutputMode_pushPull;
	pins.padDriver = IfxPort_PadDriver_cmosAutomotiveSpeed2;
	nodeConfig.pins = &pins;

#if (ISR_PRIORITY_CAN0_NODE1_RX > 0)
	{
		/* For interrupt configuration user needs to configure the priority and select one of the 16 interrupt lines*/
		nodeConfig.interruptConfig.reint.priority = ISR_PRIORITY_CAN0_NODE1_RX;
		nodeConfig.interruptConfig.reint.interruptLine = IfxCan_InterruptLine_3;
		nodeConfig.interruptConfig.reint.typeOfService = IfxCpu_Irq_getTos(IfxCpu_getCoreIndex());
		nodeConfig.interruptConfig.messageStoredToDedicatedRxBufferEnabled = TRUE;
	}
#endif

//	{ /* The bus off interrupt line is always open for easy loop viewing  */
//		nodeConfig.interruptConfig.boff.priority = ISR_PRIORITY_CAN0_NODE0_BO;
//		nodeConfig.interruptConfig.boff.interruptLine = IfxCan_InterruptLine_4;
//		nodeConfig.interruptConfig.boff.typeOfService = IfxCpu_Irq_getTos(IfxCpu_getCoreIndex());
//	}

	IfxCan_Can_initNode(&g_CanBasic.drivers.canNode[nodeConfig.nodeId], &nodeConfig);

	/* Initialise the filter structure */
    for(int i = 0; i < NUMBER_OF_STND_ID_FILTERS; i++)
    {
        IfxCan_Can_setStandardFilter(&g_CanBasic.drivers.canNode[1], &g_filterStandardIdConfiguration[i]);
    }
	Tle9251EnterNormalMode();
}

void Mcmcan_deinit(void)
{
	IfxCan_disableModule(&MODULE_CAN0);
}


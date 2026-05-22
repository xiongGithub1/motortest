/*
 * SENT.c
 *
 *  Created on: 2023Äê10ÔÂ9ÈÕ
 *      Author: zhaopinyong
 */

#include <stdio.h>
#include "Cpu0_Main.h"
#include <Cpu/Std/IfxCpu.h>
#include "SENT.h"
#include "McmCanFunctions.h"
#include "Main_Init.h"
#include "PmsmFoc_Functions.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define WATCH_DOG_ENABLED FALSE /*By default Watch Dog is disabled, change it
								 *to TRUE if Watch Dog is needed*/
/*
 * 150 *11MPa=1650
 * 11MPa/20Mpa *4096=2252
 * 2252/1650=1.365333
 * */
#define sentPToadPreParameter 1.365333
/******************************************************************************/

App_Sent MotorPressureSent; /**< MotorPressure */
App_Sent displacementPressureSent; /**/
uint32 tempPressureData = 0;

uint32 TestPressureData = 0;
uint32 temperatureData=0;
static void MotorPressureSentInterruptHandler(IfxSent_Sent_Channel *channel);
static void displacementPressureSentInterruptHandler(IfxSent_Sent_Channel *channel);

static void SentWDIHandler(App_Sent *app);

IFX_INTERRUPT(ISR_MotorPressureSent_ch, 0, ISR_PRIORITY_MotorPressureSensorSENT_CH);
IFX_INTERRUPT(ISR_displacementPressureSent_ch, 0, ISR_PRIORITY_displacementPressureSensorSENT_CH);

void ISR_MotorPressureSent_ch(void)
{
	IfxCpu_enableInterrupts();
	MotorPressureSentInterruptHandler(&MotorPressureSent.sentChannel);

}
void ISR_displacementPressureSent_ch(void)
{
	IfxCpu_enableInterrupts();
	displacementPressureSentInterruptHandler(&displacementPressureSent.sentChannel);
}

void SentWDIHandler(App_Sent *app)
{
	app->sentWatchDogLapseCount++;
}

void SentWDIHandler1(App_Sent *app)
{
	app->sentWatchDogLapseCount++;
}

static void MotorPressureSentInterruptHandler(IfxSent_Sent_Channel *channel)
{
	Ifx_SENT_CH_INTSTAT interruptStatus = IfxSent_Sent_getAndClearInterruptStatus(channel);

	if (interruptStatus.U)
	{
		/* check for error conditions */
		if (interruptStatus.U & IFXSENT_INTERRUPT_STATUS_ERROR_FLAGS)
		{
			/* Receive Buffer Overflow
			 * This bit is set after a frame has been received while the old one was
			 * not read from RDRx. I.e. the kernel wants to set any of the two
			 * interrupts RSI and RDI and finds any of these two interrupts already
			 * set. The old data is overwritten by the new data.
			 */
			if (interruptStatus.B.RBI)
			{
				MotorPressureSent.errors[0]++;
			}

			/* Transmit Buffer Underflow
			 * This bit is set after data has been completely transferred (PLEN
			 * exceeded) and no new data was written to SCRx.
			 */
			if (interruptStatus.B.TBI)
			{
				MotorPressureSent.errors[1]++;
			}

			/* Frequency Range Error
			 * This bit is set after a Synchronization / Calibration pulse was
			 * received that deviates more than +- 25% from the nominal value.
			 * The referring data is ignored.
			 */
			if (interruptStatus.B.FRI)
			{
				MotorPressureSent.errors[2]++;
			}

			/* Frequency Drift Error
			 * This bit is set after a subsequent Synchronization / Calibration
			 * pulse was received that deviates more than 1.5625% (1/64) from its
			 * predecessor.
			 */
			if (interruptStatus.B.FDI)
			{
				MotorPressureSent.errors[3]++;
			}

			/* Wrong Number of Nibbles
			 * This bit is set after a more nibbles have been received than expected
			 * or a Synchronization / Calibration Pulse is received too early thus
			 * too few nibbles have been received
			 */
			if (interruptStatus.B.NNI)
			{
				MotorPressureSent.errors[4]++;
			}

			/* Nibbles Value out of Range
			 * This bit is set after a too long or too short nibble pulse has been
			 * received. I.e. value < 0 or value > 15.
			 */
			if (interruptStatus.B.NVI)
			{
				MotorPressureSent.errors[5]++;
			}

			/* CRC Error
			 * This bit is set if the CRC check fails.
			 */
			if (interruptStatus.B.CRCI)
			{
				MotorPressureSent.errors[6]++;
			}

			/* Wrong Status and Communication Nibble Error
			 * In standard Serial Frame Mode (RCR.ESF is cleared), this bit is set
			 * if the Status and Communication nibble shows a start bit in a frame
			 * other than frame number n x 16.
			 * In Extended Serial Frame Mode this bit is without function.
			 */
			if (interruptStatus.B.WSI)
			{
				MotorPressureSent.errors[7]++;
			}

			/* Serial Data CRC Error
			 * This bit is set if the CRC of the serial message fails.
			 * In Extended Serial Message Format, this includes a check of the Serial
			 * Communication Nibble for correct 0 values of bit 3 in frames 7, 13 and 18.
			 */
			if (interruptStatus.B.SCRI)
			{
				MotorPressureSent.errors[8]++;
			}

			/* Watch Dog Error
			 * This bit is set if the Watch Dog Timer of the channel expires.
			 */
			if (interruptStatus.B.WDI && WATCH_DOG_ENABLED)
			{
				MotorPressureSent.errors[9]++;
				SentWDIHandler(&MotorPressureSent);
			}
		}

		/* transaction events */

		/* Receive Data
		 * RDI is activated when a received frame is moved to a Receive Data
		 * Register RDR. Both RDI and RSI will be issued together in normal use
		 * cases where the frame size is not bigger than 8 nibbles and CRC is
		 * correct or not checked (if RCRx.CDIS is cleared).
		 */
		if (interruptStatus.B.RDI)
		{
			/* Ignore RDI bit, useful only when Frame Length is greater than
			 * 8 nibbles since it can indicate that end of frame
			 */

		}

		/* Receive Success
		 * This bit is set at the successfully received end of a frame.
		 * Depending on bit RCRx.CDIS this indicates a successful check of the CRC.
		 */
		if (interruptStatus.B.RSI)
		{
			/* decode incoming frame */
			IfxSent_Sent_Frame frame;
			IfxSent_Sent_readChannelSerialDataFrame(channel, &frame);
			MotorPressureSent.sentRawData = frame.data;
			MotorPressureSent.sentStatus = frame.statusNibble;

			tempPressureData = (tempPressureData | (MotorPressureSent.sentRawData & 0x0000000F)) << 8;
			tempPressureData = (tempPressureData | (MotorPressureSent.sentRawData & 0x000000F0));
			tempPressureData = (tempPressureData | ((MotorPressureSent.sentRawData & 0x00000F00) >> 8));
			temperatureData = (temperatureData | (displacementPressureSent.sentRawData & 0x0000F000) >> 12);
			temperatureData = (temperatureData | (displacementPressureSent.sentRawData & 0x000F0000) >> 12);
			temperatureData = (temperatureData | (displacementPressureSent.sentRawData & 0x00F00000) >> 12);
			MotorPressureSent.sentPressureData = tempPressureData;
			MotorPressureSent.sentTemperatureData = temperatureData;
			if (tempPressureData < 190)
			{
				MotorPressureSent.pressureValue = 0;
				MotorPressureSent.sentPressureData = 0;
			}
			else
			{
//				MotorPressureSent.sentPressureData = (uint32) (tempPressureData - 195) * sentPToadPreParameter;
//				MotorPressureSent.pressureValue = (float32) ((float32) (tempPressureData - 195) / 130);
				//taijia
				MotorPressureSent.sentPressureData = (uint32) (tempPressureData - 190) * sentPToadPreParameter;
				MotorPressureSent.pressureValue = (float32) ((float32) (tempPressureData - 190) / 150.0f);
			}
			tempPressureData = 0;
			temperatureData=0;

			/* increment counter */
			++MotorPressureSent.interruptCounter;
			g_motorControl.motorSentPressure = MotorPressureSent;
		}

		/* Transfer Data
		 * This bit is set after the trigger condition was detected. Data to be
		 * transferred has been moved internally. Thus a new value can be written
		 * to SCRx. This can be used for back to back transfers.
		 */
		if (interruptStatus.B.TDI)
		{
		}

		/* Serial Data Received
		 * This bit is set after all serial data bits have been received via the
		 * Status and Communication nibble. Depending on bit RCRx.SCDIS this
		 * indicates a successful check of the CRC.
		 */
		if (interruptStatus.B.SDI)
		{
			/* decode incoming message */
			//           IfxSent_Sent_SerialMessageFrame message;
//			IfxSent_Sent_readChannelSerialMessageFrame(channel, &message);
		}
	}
}

static void displacementPressureSentInterruptHandler(IfxSent_Sent_Channel *channel)
{
	Ifx_SENT_CH_INTSTAT interruptStatus = IfxSent_Sent_getAndClearInterruptStatus(channel);

	if (interruptStatus.U)
	{
		/* check for error conditions */
		if (interruptStatus.U & IFXSENT_INTERRUPT_STATUS_ERROR_FLAGS)
		{
			/* Receive Buffer Overflow
			 * This bit is set after a frame has been received while the old one was
			 * not read from RDRx. I.e. the kernel wants to set any of the two
			 * interrupts RSI and RDI and finds any of these two interrupts already
			 * set. The old data is overwritten by the new data.
			 */
			if (interruptStatus.B.RBI)
			{
				displacementPressureSent.errors[0]++;
			}

			/* Transmit Buffer Underflow
			 * This bit is set after data has been completely transferred (PLEN
			 * exceeded) and no new data was written to SCRx.
			 */
			if (interruptStatus.B.TBI)
			{
				displacementPressureSent.errors[1]++;
			}

			/* Frequency Range Error
			 * This bit is set after a Synchronization / Calibration pulse was
			 * received that deviates more than +- 25% from the nominal value.
			 * The referring data is ignored.
			 */
			if (interruptStatus.B.FRI)
			{
				displacementPressureSent.errors[2]++;
			}

			/* Frequency Drift Error
			 * This bit is set after a subsequent Synchronization / Calibration
			 * pulse was received that deviates more than 1.5625% (1/64) from its
			 * predecessor.
			 */
			if (interruptStatus.B.FDI)
			{
				displacementPressureSent.errors[3]++;
			}

			/* Wrong Number of Nibbles
			 * This bit is set after a more nibbles have been received than expected
			 * or a Synchronization / Calibration Pulse is received too early thus
			 * too few nibbles have been received
			 */
			if (interruptStatus.B.NNI)
			{
				displacementPressureSent.errors[4]++;
			}

			/* Nibbles Value out of Range
			 * This bit is set after a too long or too short nibble pulse has been
			 * received. I.e. value < 0 or value > 15.
			 */
			if (interruptStatus.B.NVI)
			{
				displacementPressureSent.errors[5]++;
			}

			/* CRC Error
			 * This bit is set if the CRC check fails.
			 */
			if (interruptStatus.B.CRCI)
			{
				displacementPressureSent.errors[6]++;
			}

			/* Wrong Status and Communication Nibble Error
			 * In standard Serial Frame Mode (RCR.ESF is cleared), this bit is set
			 * if the Status and Communication nibble shows a start bit in a frame
			 * other than frame number n x 16.
			 * In Extended Serial Frame Mode this bit is without function.
			 */
			if (interruptStatus.B.WSI)
			{
				displacementPressureSent.errors[7]++;
			}

			/* Serial Data CRC Error
			 * This bit is set if the CRC of the serial message fails.
			 * In Extended Serial Message Format, this includes a check of the Serial
			 * Communication Nibble for correct 0 values of bit 3 in frames 7, 13 and 18.
			 */
			if (interruptStatus.B.SCRI)
			{
				displacementPressureSent.errors[8]++;
			}

			/* Watch Dog Error
			 * This bit is set if the Watch Dog Timer of the channel expires.
			 */
			if (interruptStatus.B.WDI && WATCH_DOG_ENABLED)
			{
				displacementPressureSent.errors[9]++;
				SentWDIHandler1(&displacementPressureSent);
			}
		}

		/* transaction events */

		/* Receive Data
		 * RDI is activated when a received frame is moved to a Receive Data
		 * Register RDR. Both RDI and RSI will be issued together in normal use
		 * cases where the frame size is not bigger than 8 nibbles and CRC is
		 * correct or not checked (if RCRx.CDIS is cleared).
		 */
		if (interruptStatus.B.RDI)
		{
			/* Ignore RDI bit, useful only when Frame Length is greater than
			 * 8 nibbles since it can indicate that end of frame
			 */

		}
		/* Receive Success
		 * This bit is set at the successfully received end of a frame.
		 * Depending on bit RCRx.CDIS this indicates a successful check of the CRC.
		 */
		if (interruptStatus.B.RSI)
		{
			/* decode incoming frame */
			IfxSent_Sent_Frame frame;
			IfxSent_Sent_readChannelSerialDataFrame(channel, &frame);
			displacementPressureSent.sentRawData = frame.data;
			displacementPressureSent.sentStatus = frame.statusNibble;
//			temp = reverseHexData(frame.data);
			tempPressureData = (tempPressureData | (displacementPressureSent.sentRawData & 0x0000000F)) << 8;
			tempPressureData = (tempPressureData | (displacementPressureSent.sentRawData & 0x000000F0));
			tempPressureData = (tempPressureData | ((displacementPressureSent.sentRawData & 0x00000F00) >> 8));
			temperatureData = (temperatureData | (displacementPressureSent.sentRawData & 0x0000F000) >> 12);
			temperatureData = (temperatureData | (displacementPressureSent.sentRawData & 0x000F0000) >> 12);
			temperatureData = (temperatureData | (displacementPressureSent.sentRawData & 0x00F00000) >> 12);
			displacementPressureSent.sentPressureData = tempPressureData;
			displacementPressureSent.sentTemperatureData = temperatureData;
			if (tempPressureData < 193)
			{
				displacementPressureSent.pressureValue = 0;
			}
			else
			{
				displacementPressureSent.pressureValue = (float32) ((float32) (tempPressureData - 190) / 150.0f);
			}
			tempPressureData = 0;

			/* increment counter */
			++displacementPressureSent.interruptCounter;
			g_motorControl.displacementSentPressure=displacementPressureSent;
		}

		/* Transfer Data
		 * This bit is set after the trigger condition was detected. Data to be
		 * transferred has been moved internally. Thus a new value can be written
		 * to SCRx. This can be used for back to back transfers.
		 */
		if (interruptStatus.B.TDI)
		{
		}

		/* Serial Data Received
		 * This bit is set after all serial data bits have been received via the
		 * Status and Communication nibble. Depending on bit RCRx.SCDIS this
		 * indicates a successful check of the CRC.
		 */
		if (interruptStatus.B.SDI)
		{
			/* decode incoming message */
		}
	}
}

void motorPressureSensorSentBasic_init(void)
{
	IfxSent_Sent_Config sentConfig;
	IfxSent_Sent_ChannelConfig sentChannelConfig;
	const IfxSent_Sent_Pins sentPins = {
	/* Channel 6 */
	//IfxSent_SENT8B_P00_9_IN  IfxSent_SENT6B_P00_7_IN IfxSent_SENT7B_P00_8_IN
			&IfxSent_SENT7B_P00_8_IN, IfxPort_InputMode_pullUp, /* SENT input */

//        &IfxSent_SPC0_P00_1_OUT,  IfxPort_OutputMode_openDrain, /* SENT output */
			NULL_PTR, IfxPort_OutputMode_openDrain, IfxPort_PadDriver_cmosAutomotiveSpeed1 };

	/* disable interrupts */
	boolean interruptState = IfxCpu_disableInterrupts();

	/* clear interrupt counters and global result of this testcase */
	MotorPressureSent.interruptCounter = 0;
	int i = 0;
	for (; i < 9; i++)
	{
		MotorPressureSent.errors[i] = 0;
	}
	MotorPressureSent.sentWatchDogLapseCount = 0;
	/* create module config */
	IfxSent_Sent_initModuleConfig(&sentConfig, &MODULE_SENT);
	/* initialize module */
	IfxSent_Sent_initModule(&MotorPressureSent.sent, &sentConfig);

	/* create channel config */
	IfxSent_Sent_initChannelConfig(&sentChannelConfig, &MotorPressureSent.sent);
#if !defined(SIMULATION)
//    sentChannelConfig.receiveControl.alternateCrcSelected = TRUE;
//    sentChannelConfig.receiveControl.statusNibbleEnabled  = TRUE;
	sentChannelConfig.receiveControl.suspendTriggered = TRUE;
#endif

	if (WATCH_DOG_ENABLED == TRUE)
	{
		sentChannelConfig.watchDogTimerLimit = 1000;/*Watchdog Timer Value*/
		sentChannelConfig.enabledInterrupts.ALL = sentChannelConfig.enabledInterrupts.ALL | 0x2000;/*Enable Watch Dog Interrupt*/
	}

	/*enable serialDataReceiveInterrupt*/
	sentChannelConfig.enabledInterrupts.enable.serialDataReceiveInterrupt = 1;
	/* define tUnit of the external sensor */
//	sentChannelConfig.tUnit = 6.0E-6;//BOSCH
//	sentChannelConfig.tUnit = 5.2E-6;
	sentChannelConfig.tUnit = 3.0E-6;//BYD
	/*frame length in nibbles*/
	sentChannelConfig.receiveControl.frameLength = 6;

	/* 0: \brief Specifies frame check mode against past sync pulse
	 1:brief Specifies frame check mode against future sync pulse */
	sentChannelConfig.receiveControl.frameCheckMode = 0;
	/* CRC is disabled CRC nibble can be read from SDSx. The CPU must perform the CRC on the current data by SW*/
//	sentChannelConfig.receiveControl.serialDataDisabledCrcDisabled = TRUE;
	/* CRC is disabled CRC nibble can be read from RSRx. The CPU must perform the CRC on the current data by SW.  */
	sentChannelConfig.receiveControl.crcModeDisabled = TRUE;
	/* Augmentation is switched off for both 4-bit message CRC and the 4-bit CRC of the serial messages (legacy, 16 frames) */
	sentChannelConfig.receiveControl.crcMethodDisabled = TRUE;
	/* enhanced (18 frames, 4 or 8 bit ID, 12 or 16 bit data, 6 bit CRC) */
//	sentChannelConfig.receiveControl.extendedSerialFrameMode = 1;
	/* Drift Errors disabled */
	sentChannelConfig.receiveControl.driftErrorsDisabled = TRUE;

	/* pin configuration */
	{
		sentChannelConfig.pins = &sentPins;

		/* set channel */
		sentChannelConfig.channelId = (IfxSent_ChannelId) 7;

	}
	/* ISR priorities and interrupt target */
	sentChannelConfig.interrupt.priority = ISR_PRIORITY_MotorPressureSensorSENT_CH;
	sentChannelConfig.interrupt.isrProvider = 0;
	sentChannelConfig.interuptNodeControl.receiveSuccessInterruptNode = 0;
	/* initialize channel */
	IfxSent_Sent_initChannel(&MotorPressureSent.sentChannel, &sentChannelConfig);
	/* enable interrupts again */
	IfxCpu_restoreInterrupts(interruptState);
}

void displacementPressureSensorSentBasic_init(void)
{
	IfxSent_Sent_Config sentConfig;
	IfxSent_Sent_ChannelConfig sentChannelConfig;

	const IfxSent_Sent_Pins sentPins = {
	/* Channel 6 */
	//IfxSent_SENT8B_P00_9_IN  IfxSent_SENT6B_P00_7_IN IfxSent_SENT7B_P00_8_IN
			&IfxSent_SENT8B_P00_9_IN, IfxPort_InputMode_pullUp, /* SENT input */
//        &IfxSent_SPC0_P00_1_OUT,  IfxPort_OutputMode_openDrain, /* SENT output */
			NULL_PTR, IfxPort_OutputMode_openDrain, IfxPort_PadDriver_cmosAutomotiveSpeed1 };

	/* disable interrupts */
	boolean interruptState = IfxCpu_disableInterrupts();

	/* clear interrupt counters and global result of this testcase */
	displacementPressureSent.interruptCounter = 0;
	int i = 0;
	for (; i < 9; i++)
	{
		displacementPressureSent.errors[i] = 0;
	}
	displacementPressureSent.sentWatchDogLapseCount = 0;
	/* create module config */
	IfxSent_Sent_initModuleConfig(&sentConfig, &MODULE_SENT);
	/* initialize module */
	IfxSent_Sent_initModule(&displacementPressureSent.sent, &sentConfig);

	/* create channel config */
	IfxSent_Sent_initChannelConfig(&sentChannelConfig, &displacementPressureSent.sent);
#if !defined(SIMULATION)
//    sentChannelConfig.receiveControl.alternateCrcSelected = TRUE;
//    sentChannelConfig.receiveControl.statusNibbleEnabled  = TRUE;
	sentChannelConfig.receiveControl.suspendTriggered = TRUE;
#endif

	if (WATCH_DOG_ENABLED == TRUE)
	{
		sentChannelConfig.watchDogTimerLimit = 1000;/*Watchdog Timer Value*/
		sentChannelConfig.enabledInterrupts.ALL = sentChannelConfig.enabledInterrupts.ALL | 0x2000;/*Enable Watch Dog Interrupt*/
	}

	/*enable serialDataReceiveInterrupt*/
	sentChannelConfig.enabledInterrupts.enable.serialDataReceiveInterrupt = 1;
	/* define tUnit of the external sensor */
//	sentChannelConfig.tUnit = 6.0E-6;
//	sentChannelConfig.tUnit = 5.2E-6;
	sentChannelConfig.tUnit = 3.0E-6;
	/*frame length in nibbles*/
	sentChannelConfig.receiveControl.frameLength = 6;

	/* 0: \brief Specifies frame check mode against past sync pulse
	 1:brief Specifies frame check mode against future sync pulse */
	sentChannelConfig.receiveControl.frameCheckMode = 0;
	/* CRC is disabled CRC nibble can be read from SDSx. The CPU must perform the CRC on the current data by SW*/
//	sentChannelConfig.receiveControl.serialDataDisabledCrcDisabled = TRUE;
	/* CRC is disabled CRC nibble can be read from RSRx. The CPU must perform the CRC on the current data by SW.  */
	sentChannelConfig.receiveControl.crcModeDisabled = TRUE;
	/* Augmentation is switched off for both 4-bit message CRC and the 4-bit CRC of the serial messages (legacy, 16 frames) */
	sentChannelConfig.receiveControl.crcMethodDisabled = TRUE;
	/* enhanced (18 frames, 4 or 8 bit ID, 12 or 16 bit data, 6 bit CRC) */
//	sentChannelConfig.receiveControl.extendedSerialFrameMode = 1;
	/* Drift Errors disabled */
	sentChannelConfig.receiveControl.driftErrorsDisabled = TRUE;

	/* pin configuration */
	{
		sentChannelConfig.pins = &sentPins;

		/* set channel */
		sentChannelConfig.channelId = (IfxSent_ChannelId) 8;

	}
	/* ISR priorities and interrupt target */
	sentChannelConfig.interrupt.priority = ISR_PRIORITY_displacementPressureSensorSENT_CH;
	sentChannelConfig.interrupt.isrProvider = 0;
	sentChannelConfig.interuptNodeControl.receiveSuccessInterruptNode = 1;
	/* initialize channel */
	IfxSent_Sent_initChannel(&displacementPressureSent.sentChannel, &sentChannelConfig);
	/* enable interrupts again */
	IfxCpu_restoreInterrupts(interruptState);
}

void SentBasic_run(void)
{
	/* wait until 3 interrupts have been executed for all channels */
	MotorPressureSent.interruptCounter = 0;
	displacementPressureSent.interruptCounter = 0;

}


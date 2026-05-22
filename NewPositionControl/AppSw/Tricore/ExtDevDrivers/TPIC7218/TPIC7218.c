/*
 * TLE5012.c
 *
 *  Created on: 2023骞�鏈�4鏃�
 *      Author: zhaopinyong
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include <Qspi/SpiMaster/IfxQspi_SpiMaster.h>
#include "TPIC7218.h"
#include "PmsmFoc_InitTPIC7218.h"
#include "IfxGpt12.h"


/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define TLF_BUFFER_SIZE 1   /**< \brief Tx/Rx Buffer size */

TPIC7218_SFR tpic7218_sfr;

uint8 tpic7218data[30];

uint8 tpic7218_read(uint8 address, uint8 cs)
{
	uint8 pTx[2];

	pTx[0] = 0x80 | address;
	pTx[1] = 0x80;

	g_QspiCpu_7218.pData[cs].spi0TxBuffer[0] = pTx[0];
	g_QspiCpu_7218.pData[cs].spi0TxBuffer[1] = pTx[1];

	TPIC7218_spi_interface(g_QspiCpu_7218.pData, cs);

	tpic7218data[address] = (uint8)g_QspiCpu_7218.pData[cs].spi0RxBuffer[1];

	return (uint8)g_QspiCpu_7218.pData[cs].spi0RxBuffer[1];
}


uint8 tpic7218_write(uint8 address, uint8 data, uint8 cs)
{
	uint8 pTx[2];

	pTx[0] = address;
	pTx[1] = data;

	g_QspiCpu_7218.pData[cs].spi0TxBuffer[0] = pTx[0];
	g_QspiCpu_7218.pData[cs].spi0TxBuffer[1] = pTx[1];

	TPIC7218_spi_interface(g_QspiCpu_7218.pData, cs);

	return (uint8)g_QspiCpu_7218.pData[cs].spi0RxBuffer[1];
}

void tpic7218_read_interrupt_CMD(uint8 address, uint8 cs, boolean En)
{
	uint8 pTx[2];

	g_QspiCpu_7218.enable = En;

	if(g_QspiCpu_7218.enable == TRUE && g_QspiCpu_7218.spi_count == 0)
	{
		pTx[0] = 0x80 | address;
		pTx[1] = 0x80;

		g_QspiCpu_7218.pData[cs].spi0TxBuffer[0] = pTx[0];
		g_QspiCpu_7218.pData[cs].spi0TxBuffer[1] = pTx[1];

		g_QspiCpu_7218.cs = cs;

		g_QspiCpu_7218.busy = TRUE;
		IfxGpt12_T2_run(&MODULE_GPT120, IfxGpt12_TimerRun_start);
	}
}

boolean tpic7218_SPI_interrupt_finish(void)
{
	return (g_QspiCpu_7218.busy == FALSE) ? TRUE:FALSE;
}


void tpic7218_write_interrupt_CMD(uint8 address, uint8 data, uint8 cs, boolean En)
{
	uint8 pTx[2];

	g_QspiCpu_7218.enable = En;

	if(g_QspiCpu_7218.enable == TRUE && g_QspiCpu_7218.spi_count == 0)
	{
		pTx[0] = address;
		pTx[1] = data;

		g_QspiCpu_7218.pData[cs].spi0TxBuffer[0] = pTx[0];
		g_QspiCpu_7218.pData[cs].spi0TxBuffer[1] = pTx[1];

		g_QspiCpu_7218.cs = cs;

		g_QspiCpu_7218.busy = TRUE;

		/* enable timer   */
		IfxGpt12_T2_run(&MODULE_GPT120, IfxGpt12_TimerRun_start);
	}
}

void tpic7218_test(void)
{

//	tpic7218_write(address12, 0xA0, 0);
//	tpic7218_read(address12, 0);

	tpic7218_write_interrupt_CMD(address12, 0xA0, 0, TRUE);

	/* Wait for communication to complete  */
	while(!tpic7218_SPI_interrupt_finish());

	tpic7218_read_interrupt_CMD(address12, 0, TRUE);

	/* Wait for communication to complete  */
	while(!tpic7218_SPI_interrupt_finish());
}

void wheelSpeed1Handler(WheelSpeed* wheelSpeed)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_WHEEL];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_WHEEL_CH1);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		wheelSpeed->result[0].TimeoutCount++;
		GTM_TIM_CH->IRQ.NOTIFY.U = 0x1 << IFX_GTM_TIM_CH_IRQ_NOTIFY_TODET_OFF;
		return;
	}

	new_data_event = IfxGtm_Tim_Ch_isNewValueEvent(GTM_TIM_CH);

	if (new_data_event)
	{
		Ifx_GTM_TIM_CH_GPR0 gpr0;
		Ifx_GTM_TIM_CH_GPR1 gpr1;

		gpr0.U                  = GTM_TIM_CH->GPR0.U;
		gpr1.U                  = GTM_TIM_CH->GPR1.U;
		wheelSpeed->result[0].preiod      = gpr1.B.GPR1;
		wheelSpeed->result[0].duty        = gpr0.B.GPR0;
		wheelSpeed->result[0].CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;

		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		wheelSpeed->result[0].NewDataCount ++;
	}
}

void wheelSpeed2Handler(WheelSpeed* wheelSpeed)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_WHEEL];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_WHEEL_CH2);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		wheelSpeed->result[1].TimeoutCount++;
		GTM_TIM_CH->IRQ.NOTIFY.U = 0x1 << IFX_GTM_TIM_CH_IRQ_NOTIFY_TODET_OFF;
		return;
	}

	new_data_event = IfxGtm_Tim_Ch_isNewValueEvent(GTM_TIM_CH);

	if (new_data_event)
	{
		Ifx_GTM_TIM_CH_GPR0 gpr0;
		Ifx_GTM_TIM_CH_GPR1 gpr1;

		gpr0.U                  = GTM_TIM_CH->GPR0.U;
		gpr1.U                  = GTM_TIM_CH->GPR1.U;
		wheelSpeed->result[1].preiod      = gpr1.B.GPR1;
		wheelSpeed->result[1].duty        = gpr0.B.GPR0;
		wheelSpeed->result[1].CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;

		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		wheelSpeed->result[1].NewDataCount ++;
	}
}

void wheelSpeed3Handler(WheelSpeed* wheelSpeed)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_WHEEL];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_WHEEL_CH3);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		wheelSpeed->result[2].TimeoutCount++;
		GTM_TIM_CH->IRQ.NOTIFY.U = 0x1 << IFX_GTM_TIM_CH_IRQ_NOTIFY_TODET_OFF;
		return;
	}

	new_data_event = IfxGtm_Tim_Ch_isNewValueEvent(GTM_TIM_CH);

	if (new_data_event)
	{
		Ifx_GTM_TIM_CH_GPR0 gpr0;
		Ifx_GTM_TIM_CH_GPR1 gpr1;

		gpr0.U                  = GTM_TIM_CH->GPR0.U;
		gpr1.U                  = GTM_TIM_CH->GPR1.U;
		wheelSpeed->result[2].preiod      = gpr1.B.GPR1;
		wheelSpeed->result[2].duty        = gpr0.B.GPR0;
		wheelSpeed->result[2].CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;

		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		wheelSpeed->result[2].NewDataCount ++;
	}
}

void wheelSpeed4Handler(WheelSpeed* wheelSpeed)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_WHEEL];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_WHEEL_CH4);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		wheelSpeed->result[3].TimeoutCount++;
		GTM_TIM_CH->IRQ.NOTIFY.U = 0x1 << IFX_GTM_TIM_CH_IRQ_NOTIFY_TODET_OFF;
		return;
	}

	new_data_event = IfxGtm_Tim_Ch_isNewValueEvent(GTM_TIM_CH);

	if (new_data_event)
	{
		Ifx_GTM_TIM_CH_GPR0 gpr0;
		Ifx_GTM_TIM_CH_GPR1 gpr1;

		gpr0.U                  = GTM_TIM_CH->GPR0.U;
		gpr1.U                  = GTM_TIM_CH->GPR1.U;
		wheelSpeed->result[3].preiod      = gpr1.B.GPR1;
		wheelSpeed->result[3].duty        = gpr0.B.GPR0;
		wheelSpeed->result[3].CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;

		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		wheelSpeed->result[3].NewDataCount ++;
	}
}

void tpic7218_RegisterInitF(uint8 CS)
{
	/*{set gmr and gpr protection bit***********/
	tpic7218_write(address1D, 0x70, CS);
	/*}***********/
	/*{set gmr and gpr protection bit***********/
	tpic7218_write(address1C, 0xF0, CS);
	/*}***********/

	/*<configure 0 wsspx(4) WSStype WSSQx(0-1) bit****/
	tpic7218_write(address1B, 0x04, CS);
	/*>******/

	/*{ initialize pwm channel Q5-Q8*/
	tpic7218_write(address1A, 0x00, CS);
	tpic7218_write(address19, 0x00, CS);
	tpic7218_write(address18, 0x00, CS);
	tpic7218_write(address17, 0x00, CS);
	tpic7218_write(address16, 0x00, CS);
	tpic7218_write(address15, 0x00, CS);
	tpic7218_write(address14, 0x00, CS);
	tpic7218_write(address13, 0x00, CS);
	/*}*/

	/*{configure pwm  frequency*********/
	tpic7218_write(address10, 0x00, CS);
	delay_us(210);
	tpic7218_write(address12, 0x00, CS);
	tpic7218_write(address10, 0xF0, CS);

//	tpic7218_write(address12, 0x07, CS);
//	tpic7218_write(address10, 0xF7, CS);
	/*}  *********/
	tpic7218_read(address11, CS); //read ad11 register and clear wd_fault bit
	tpic7218_write(address11, 0x00, CS);
	tpic7218_write(address11, 0x04, CS); //Initialize GMR

	tpic7218_read(address06, CS); //clear GMR fault bit
	tpic7218_read(address00, CS); //clear  any high fault FHSD
	tpic7218_read(address1D, CS); //clear WSPx fault bit

	/*{clear WSSQ2 over current and short to ground or open load fault bit*************/
	tpic7218_read(address05, CS);
	/*--------------clear WSP2_stb fault bit ,short to battery fault-----------**/
	tpic7218_read(address08, CS);
	tpic7218_read(address0A, CS);
	tpic7218_read(address0C, CS);
	tpic7218_read(address0E, CS);
	/*--------------------------------------------------------------------------*/
	tpic7218_read(address0F, CS); //clear WSSx over current and short to ground fault bit

	/*{ clear WSLSx fault bit
	 * first disable WSSPx disable WSLSx ,then enable WSLSx and WSSPx****/
	tpic7218_write(address1B, 0x00, CS);
	tpic7218_write(address1C, 0xF0, CS);
//	  tpic7218_write(address1C,0xFF,1);
//	  tpic7218_write(address1B,0x78,1);
	/*}*/
	//open two 7218 GMR
	IfxPort_setPinMode(TPIC7218_HSMC1, IfxPort_Mode_outputPushPullGeneral); // set HSMC1 mode
	IfxPort_setPinMode(TPIC7218_HSMC2, IfxPort_Mode_outputPushPullGeneral); // set HSMC2 mode
	IfxPort_setPinState(TPIC7218_HSMC1, IfxPort_State_high);
	IfxPort_setPinState(TPIC7218_HSMC2, IfxPort_State_high);
}

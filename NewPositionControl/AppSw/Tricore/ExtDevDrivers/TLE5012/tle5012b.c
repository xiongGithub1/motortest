/*
 * tle5012b.c
 *
 *  Created on: 2023Äê7ÔÂ13ÈÕ
 *      Author: zhaopinyong
 */
#include "tle5012b.h"
#include "tle5012_a.h"
#include "tle5012_a_regdef.h"
#include "PmsmFoc_Functions.h"
#include "DFlash.h"

TLE5012_SFR tle5012_sfr;

void tle5012b_write_fast(uint16 address, uint16 data)
{
	uint32 pTx;

	pTx = address<<4;

	if(address>=0x5 && address<=0x11)
	{
		pTx = 0x5000 | (address<<4);
	}

	pTx <<=16;

	pTx |= data;

	g_QspiCpu_5012.pData.spi2TxBuffer[0] = pTx;

	TLE5012_spi_interface(&g_QspiCpu_5012.pData);
}

void tle5012b_read_AngleSpeed(Tle5012* tle5012)
{
	uint16 AngleSpeed;

	tle5012_sfr.ASPD_Type.U = tle5012b_read_fast(ASPD);

	if(tle5012_sfr.ASPD_Type.B.RD_AS)
	{
		AngleSpeed = tle5012_sfr.ASPD_Type.B.ANG_SPD;

		tle5012->AngleSpeed = (float)(AngleSpeed & 0x3FFF);
		tle5012->Direction = (AngleSpeed&0x4000==0x4000) ? 1:0;
	}
}

boolean tle5012b_ChangeAngleDirection(boolean Dir)
{
	tle5012_sfr.MOD_2_Type.U = tle5012b_read_fast(MOD_2) & 0x7FFC;

	if((tle5012_sfr.MOD_2_Type.B.ANG_DIR == counterclockwise) && (Dir == clockwise))//The existing direction is counterclockwise, the required direction is clockwise
	{
		tle5012b_write_fast(MOD_2, 0x0808);
		delay_us(150);
		tle5012b_write_fast(MOD_2, 0x0809);
	}
	else if((tle5012_sfr.MOD_2_Type.B.ANG_DIR == clockwise) && (Dir == counterclockwise))//The existing direction is clockwise, the required direction is counterclockwise
	{
		tle5012b_write_fast(MOD_2, 0x0800);
		delay_us(150);
		tle5012b_write_fast(MOD_2, 0x0801);
	}

	delay_us(150);

	tle5012_sfr.STAT_Type.U = (uint16)tle5012b_read_fast(STAT);
	tle5012_sfr.MOD_2_Type.U = (uint16)tle5012b_read_fast(MOD_2);

	g_QspiCpu_5012.pData.spi2TxBuffer[0] = 0x8020FFFF;
	TLE5012_spi_interface(&g_QspiCpu_5012.pData);

	tle5012_sfr.MOD_2_Type.B.ANG_DIR == 1 ? clockwise : counterclockwise;

	return tle5012_sfr.MOD_2_Type.B.ANG_DIR;
}

void tle5012b_ChangeAngleBasic(uint16 angleBasic)
{
	int mod_2_t, mod_3_t;
	int angle;

	mod_2_t = tle5012b_read_fast(MOD_2);
	delay_us(2);
	mod_2_t &= 0x7ffc;
	tle5012b_write_fast(MOD_2, (uint16)mod_2_t);
	delay_us(2);

	angle = (angleBasic>>3) & 0xFFF;   //15bit into 12bit
	mod_3_t = tle5012b_read_fast(MOD_3);	//read angle basic
	delay_us(2);
	uint16 lowbit_4 = mod_3_t & 0xf;		//Keep the low four bits of data
	mod_3_t = (mod_3_t>>4) & 0xfff;
	if(tle5012_sfr.MOD_2_Type.B.ANG_DIR == 0)
	{
		mod_3_t =  mod_3_t-angle;
	}
	else
	{
		mod_3_t =  mod_3_t+angle;
	}
	mod_3_t = (mod_3_t<<4) | lowbit_4;
	g_motorControl.tle5012.ANG_BASE = (uint16)mod_3_t;
	tle5012b_write_fast(MOD_3, (uint16)mod_3_t);
	delay_us(2);
	mod_2_t |= 0x1;
	tle5012b_write_fast(MOD_2, (uint16)mod_2_t);
	delay_us(2);
	mod_2_t = tle5012b_read_fast(MOD_2);
	delay_us(2);
	tle5012_sfr.MOD_2_Type.U = (uint16)mod_2_t;
	mod_3_t = tle5012b_read_fast(MOD_3);
	delay_us(2);
	tle5012_sfr.MOD_3_Type.U = (uint16)mod_3_t;

	g_QspiCpu_5012.pData.spi2TxBuffer[0] = 0x8020FFFF;
	TLE5012_spi_interface(&g_QspiCpu_5012.pData);
	delay_us(2);
}

void tle5012b_read_all(void)
{
	tle5012_sfr.STAT_Type.U = tle5012b_read_fast(STAT);
	tle5012_sfr.ACSTAT_Type.U = tle5012b_read_fast(ACSTAT);
	tle5012_sfr.AVAL_Type.U = tle5012b_read_fast(AVAL);
	tle5012_sfr.ASPD_Type.U = tle5012b_read_fast(ASPD);
	tle5012_sfr.AREV_Type.U = tle5012b_read_fast(AREV);
	tle5012_sfr.FSYNC_Type.U = tle5012b_read_fast(FSYNC);
	tle5012_sfr.MOD_1_Type.U = tle5012b_read_fast(MOD_1);
	tle5012_sfr.SIL_Type.U = tle5012b_read_fast(SIL);
	tle5012_sfr.MOD_2_Type.U = tle5012b_read_fast(MOD_2);
	tle5012_sfr.MOD_3_Type.U = tle5012b_read_fast(MOD_3);			//0xFFA for ANG_BASE
	tle5012_sfr.OFFX_Type.U = tle5012b_read_fast(OFFX);
	tle5012_sfr.OFFY_Type.U = tle5012b_read_fast(OFFY);
	tle5012_sfr.SYNCH_Type.U = tle5012b_read_fast(SYNCH);
	tle5012_sfr.IFAB_Type.U = tle5012b_read_fast(IFAB);
	tle5012_sfr.MOD_4_Type.U = tle5012b_read_fast(MOD_4);
	tle5012_sfr.TCO_Y_Type.U = tle5012b_read_fast(TCO_Y);
	tle5012_sfr.ADC_X_Type.U = tle5012b_read_fast(ADC_X);
	tle5012_sfr.ADC_Y_Type.U = tle5012b_read_fast(ADC_Y);
	tle5012_sfr.D_MAG_Type.U = tle5012b_read_fast(D_MAG);
	tle5012_sfr.T_RAW_Type.U = tle5012b_read_fast(T_RAW);
	tle5012_sfr.IIF_CNT_Type.U = tle5012b_read_fast(IIF_CNT);
	tle5012_sfr.T25O_Type.U = tle5012b_read_fast(T25O);
}


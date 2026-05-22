/*
 * tle5012b.h
 *
 *  Created on: 2023年7月13日
 *      Author: zhaopinyong
 */

#ifndef TLE5012B_H_
#define TLE5012B_H_

#include "If/SpiIf.h"
#include "Port/Std/IfxPort.h"
#include "Cpu/Std/IfxCpu_Intrinsics.h"
#include "Stm.h"
#include "tle5012b.h"
#include "tle5012_a.h"
#include "PmsmFoc_InitTLE5012.h"
#include "filter.h"

#define clockwise					1
#define counterclockwise			0

typedef enum {
	STAT = 0x0,
	ACSTAT = 0x1,
	AVAL = 0x2,
	ASPD = 0x3,
	AREV = 0x4,
	FSYNC = 0x5,
	MOD_1 = 0x6,
	SIL = 0x7,
	MOD_2 = 0x8,
	MOD_3 = 0x9,
	OFFX = 0xA,
	OFFY = 0xB,
	SYNCH = 0xC,
	IFAB = 0xD,
	MOD_4 = 0xE,
	TCO_Y = 0xF,
	ADC_X = 0x10,
	ADC_Y = 0x11,
	D_MAG = 0x14,
	T_RAW = 0x15,
	IIF_CNT = 0x20,
	T25O = 0x30,
}tle5012_registers_t;

typedef struct {
	uint16	CyclicRedundancy : 8;		//brief		[0..7]
	uint16	SensorIndicator : 4;		//brief		[8..11]
	uint16	InvalidAngleVale : 1;		//brief		[12]
	uint16	InterfaceError : 1;		//brief		[13]
	uint16	SystemError : 1;		//brief		[14]
	uint16	Reset : 1;		//brief		[15]
}Tle5012b_SscReceiveSafty_bits;

typedef union
{
	uint16 U;
	Tle5012b_SscReceiveSafty_bits B;
} Tle5012b_SscReceiveSafty_Read;

IFX_EXTERN Tle5012b_SscReceiveSafty_Read Tle5012b_ReceiveSafty_Read;

typedef struct {
	float Angle;				/* electronic Angle 0-32768 */
	float Original_Angle;		/* Original Angle 0-8192  	*/
	float anglePi;				/* electronic Angle 0-2pi */
	float AngleSpeed;
	float AngleSpeedFilter;
	float RPM;
	boolean Direction;
	uint16 ANG_BASE;
	float Temperature;
	float DisTimer;
	uint8 polePairs;
	Tle5012b_SscReceiveSafty_Read SafetyBit;
}Tle5012;

IFX_EXTERN void tle5012b_write_fast(uint16 address, uint16 data);
IFX_EXTERN void tle5012b_read_AngleSpeed(Tle5012* tle5012);
IFX_EXTERN boolean tle5012b_ChangeAngleDirection(boolean Dir);
IFX_EXTERN void tle5012b_ChangeAngleBasic(uint16 angleBasic);
IFX_EXTERN void tle5012b_read_all(void);
IFX_EXTERN boolean tle5012b_ChangeAngleDirection(boolean Dir);

IFX_INLINE uint16 tle5012b_read_fast(uint8 address)
{
	uint32 pTx;

	pTx = 0x8000 | (address << 4);

	if (address >= 0x5 && address <= 0x11)
	{
		pTx = 0xD000 | (address << 4);
	}

	pTx <<= 16;
	pTx |= 0xFFFF;

	g_QspiCpu_5012.pData.spi2TxBuffer[0] = pTx;

	TLE5012_spi_interface(&g_QspiCpu_5012.pData);

	return (uint16) g_QspiCpu_5012.pData.spi2RxBuffer[0];
}

#define M_PI		3.14159265358979323846
#define M_TWOPI     6.283185307178

IFX_INLINE void tle5012b_read_angle(Tle5012* tle5012)
{
	uint16 angle;
	float angleOldPi, error;

	tle5012_sfr.AVAL_Type.U = tle5012b_read_fast(AVAL);

	if (tle5012_sfr.AVAL_Type.B.RD_AV)
	{
		angle = tle5012_sfr.AVAL_Type.B.ANG_VAL;

		tle5012->Original_Angle = angle;	/*  range 0-32768  */
		// angle %= 8192;
		// tle5012->Angle = (float)angle;

		{
		    float mechNorm = (float)angle / 32768.0f;                    // 机械角度归一化 0-1
		    float elecNorm = mechNorm * tle5012->polePairs;              // 电角度 = 机械 * 极对数
		    elecNorm -= (float)((uint16)elecNorm);                       // 取小数部分（模1）
		    tle5012->Angle = elecNorm * 8192.0f;                         // 映射回 0-8191，兼容原系数
		}
		/* Q13 to 2pi    */
		/* Gets the last Angle value  */
		angleOldPi = tle5012->anglePi;
		tle5012->anglePi = tle5012->Angle * 7.66429044544767e-4F;

		error = tle5012->anglePi - angleOldPi;

		if (error > M_PI)
		{
			error -= M_TWOPI;
		}
		else if (error < -M_PI)
		{
			error += M_TWOPI;
		}

		tle5012->AngleSpeed = error / tle5012->DisTimer;

		filter_simple(tle5012->AngleSpeed, &tle5012->AngleSpeedFilter, FEEDWARD_50HZ_10K, FEEDBACK_50HZ_10K);
		tle5012->RPM = tle5012->AngleSpeedFilter * 9.5493 / tle5012->polePairs;  /* 9.5493 = 60/(2*pi)  */

		//		tle5012->RPM = tle5012->AngleSpeed * 9.5493 / tle5012->polePairs;  /* 9.5493 = 60/(2*pi)  */
	}
}

#endif /* TLE5012B_H_ */

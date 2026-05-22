/*
 * tpic7218_a_regdef.h
 *
 *  Created on: 2023Äê7ÔÂ16ÈÕ
 *      Author: zhaopinyong
 */

#ifndef TPIC7218_A_REGDEF_H_
#define TPIC7218_A_REGDEF_H_


typedef struct ADDRESS00_Bits			//0x0
{
	boolean	FAIL				:1;
	boolean	PORn				:1;
	boolean	HSDC1				:1;
	boolean	Erst				:1;
	boolean	FVU					:1;
	boolean	FOV					:1;
	boolean	FHSD				:1;
	boolean	HSDC2				:1;
} ADDRESS00_Bits;

typedef struct ADDRESS01_Bits			//0x01
{
	boolean	F1   				:1;
	boolean	S1				    :1;
	boolean	F2					:1;
	boolean	S2					:1;
	boolean	F3					:1;
	boolean	S3					:1;
	boolean	F4					:1;
	boolean	S4					:1;
} ADDRESS01_Bits;

typedef struct ADDRESS02_Bits			//0x02
{
	boolean	F5   				:1;
	boolean	S5				    :1;
	boolean	F6					:1;
	boolean	S6					:1;
	boolean	F7					:1;
	boolean	S7					:1;
	boolean	F8					:1;
	boolean	S8					:1;
} ADDRESS02_Bits;

typedef struct ADDRESS03_Bits			//0x03
{
	boolean	F9   				:1;
	boolean	S9				    :1;
	boolean	F10					:1;
	boolean	S10					:1;
	boolean	KI					:1;
	boolean	WS_Fail_Cnt			:1;
	boolean	OTSD				:1;
	boolean	WS_OV_Cnt			:1;
} ADDRESS03_Bits;

typedef struct ADDRESS04_Bits			//0x04
{
	boolean	WS_Cnt_OUT0   				:1;
	boolean	WS_Cnt_OUT1				    :1;
	boolean	WS_Cnt_OUT2				    :1;
	boolean	WS_Cnt_OUT3				    :1;
	boolean	WS_Cnt_OUT4				    :1;
	boolean	WS_Cnt_OUT5				    :1;
	boolean	WS_Cnt_OUT6				    :1;
	boolean	WS_Cnt_OUT7				    :1;
} ADDRESS04_Bits;

typedef struct ADDRESS05_Bits			//0x05
{
	boolean	WDCNT0   				:1;
	boolean	WDCNT1   				:1;
	boolean	WDCNT2   				:1;
	boolean	WDSTAT  			    :1;
	boolean	WSSQ1_FAULT				    :1;
	boolean	WSSQ2_FAULT				    :1;
	boolean	WSSQ1_LIMIT				    :1;
	boolean	WSSQ2_LIMIT				    :1;
} ADDRESS05_Bits;

typedef struct ADDRESS06_Bits			//0x06
{
	boolean	OCMR   				:1;
	boolean	STGMR   				:1;
	boolean	FGMR   				:1;
	boolean	LMR  			    :1;
	boolean	FGPR				    :1;
	boolean	STGPR				    :1;
	boolean	OCPR				    :1;
	boolean	VLD_DEG				    :1;
} ADDRESS06_Bits;

typedef struct ADDRESS07_Bits			//0x07
{
	boolean	WSS1DO   				:1;
	boolean	WSS1D1   				:1;
	boolean	WSS1D2   				:1;
	boolean	WSS1D3   				:1;
	boolean	WSS1D4   				:1;
	boolean	WSS1D5   				:1;
	boolean	WSS1D6   				:1;
	boolean	WSS1D7   				:1;
} ADDRESS07_Bits;

typedef struct ADDRESS08_Bits			//0x08
{
	boolean	WSS1D8   				:1;
	boolean	WSS1_New   				:1;
	boolean	WSS1_Mode   				:1;
	boolean	WSS1_STB   				:1;
	boolean	WSS1_Valid0   				:1;
	boolean	WSS1_Valid1   				:1;
	boolean	WSS1_Valid2   				:1;
	boolean	WSS1_Valid3   				:1;
} ADDRESS08_Bits;


typedef struct ADDRESS09_Bits			//0x09
{
	boolean	WSS2D0   				:1;
	boolean	WSS2D1   				:1;
	boolean	WSS2D2   				:1;
	boolean	WSS2D3   				:1;
	boolean	WSS2D4   				:1;
	boolean	WSS2D5   				:1;
	boolean	WSS2D6   				:1;
	boolean	WSS2D7   				:1;

} ADDRESS09_Bits;


typedef struct ADDRESS0A_Bits			//0x0A
{
	boolean	WSS2D8   				:1;
	boolean	WSS2_New   				:1;
	boolean	WSS2_Mode   				:1;
	boolean	WSS2_STB   				:1;
	boolean	WSS2_Valid0   				:1;
	boolean	WSS2_Valid1   				:1;
	boolean	WSS2_Valid2   				:1;
	boolean	WSS2_Valid3   				:1;

} ADDRESS0A_Bits;

typedef struct ADDRESS0B_Bits			//0x0B
{
	boolean	WSS3D0   				:1;
	boolean	WSS3D1   				:1;
	boolean	WSS3D2   				:1;
	boolean	WSS3D3   				:1;
	boolean	WSS3D4   				:1;
	boolean	WSS3D5   				:1;
	boolean	WSS3D6   				:1;
	boolean	WSS3D7   				:1;

} ADDRESS0B_Bits;

typedef struct ADDRESS0C_Bits			//0x0C
{
	boolean	WSS3D8   				:1;
	boolean	WSS3_New   				:1;
	boolean	WSS3_Mode   				:1;
	boolean	WSS3_STB   				:1;
	boolean	WSS3_Valid0   				:1;
	boolean	WSS3_Valid1   				:1;
	boolean	WSS3_Valid2   				:1;
	boolean	WSS3_Valid3   				:1;

} ADDRESS0C_Bits;

typedef struct ADDRESS0D_Bits			//0x0D
{
	boolean	WSS4D0   				:1;
	boolean	WSS4D1   				:1;
	boolean	WSS4D2   				:1;
	boolean	WSS4D3   				:1;
	boolean	WSS4D4   				:1;
	boolean	WSS4D5   				:1;
	boolean	WSS4D6   				:1;
	boolean	WSS4D7   				:1;

} ADDRESS0D_Bits;

typedef struct ADDRESS0E_Bits			//0x0E
{
	boolean	WSS4D8   				:1;
	boolean	WSS4_New   				:1;
	boolean	WSS4_Mode   				:1;
	boolean	WSS4_STB   				:1;
	boolean	WSS4_Valid0   				:1;
	boolean	WSS4_Valid1   				:1;
	boolean	WSS4_Valid2   				:1;
	boolean	WSS4_Valid3   				:1;
} ADDRESS0E_Bits;

typedef struct ADDRESS0F_Bits			//0x0F
{
	boolean	WSS1_FAULT   				:1;
	boolean	WSS2_FAULT   				:1;
	boolean	WSS3_FAULT   				:1;
	boolean	WSS4_FAULT   				:1;
	boolean	WSS1_OC   				:1;
	boolean	WSS2_OC   				:1;
	boolean	WSS3_OC   				:1;
	boolean	WSS4_OC   				:1;
} ADDRESS0F_Bits;

typedef struct ADDRESS10_Bits			//0x10
{
	boolean	GE1   				:1;
	boolean	GE2   				:1;
	boolean	GE3   				:1;
	boolean	GE4   				:1;
	boolean	GE5   				:1;
	boolean	GE6   				:1;
	boolean	GE7   				:1;
	boolean	GE8   				:1;
} ADDRESS10_Bits;

typedef struct ADDRESS11_Bits			//0x11
{
	boolean	GE9  				:1;
	boolean	GE10   				:1;
	boolean	GE_MR   				:1;
	boolean	GE_PR   				:1;
	boolean	WD_EN   				:1;
	boolean	OV_GMR   				:1;
	boolean	REASVERED_6   				:1;
	boolean	WD_FAULT   				:1;
} ADDRESS11_Bits;

typedef struct ADDRESS12_Bits			//0x12
{
	boolean	WS_Cnt_MUX0  				:1;
	boolean WS_Cnt_MUX1					:1;
	boolean	PWM_FREQ0   				:1;
	boolean	PWM_FREQ1   				:1;
	boolean	WDL0   			    		:1;
	boolean WDL1						:1;
	boolean	WDH0						:1;
	boolean WDH1						:1;
} ADDRESS12_Bits;


typedef struct ADDRESS13_Bits			//0x13
{
	boolean	PWM_Q5_0  				:1;
	boolean	PWM_Q5_1  				:1;
	boolean	PWM_Q5_2  				:1;
	boolean	PWM_Q5_3  				:1;
	boolean	PWM_Q5_4  				:1;
	boolean	PWM_Q5_5  				:1;
	boolean	PWM_Q5_6  				:1;
	boolean	PWM_Q5_7  				:1;
} ADDRESS13_Bits;

typedef struct ADDRESS14_Bits			//0x14
{
	boolean	PWM_Q5_8  				:1;
	boolean	PWM_Q5_9  				:1;
	boolean	PWM_Q5_PHASE0  				:1;
	boolean	PWM_Q5_PHASE1  				:1;
	boolean reserved				:4;
} ADDRESS14_Bits;


typedef struct ADDRESS15_Bits			//0x15
{
	boolean	PWM_Q6_0  				:1;
	boolean	PWM_Q6_1  				:1;
	boolean	PWM_Q6_2  				:1;
	boolean	PWM_Q6_3  				:1;
	boolean	PWM_Q6_4  				:1;
	boolean	PWM_Q6_5  				:1;
	boolean	PWM_Q6_6  				:1;
	boolean	PWM_Q6_7  				:1;
} ADDRESS15_Bits;

typedef struct ADDRESS16_Bits			//0x16
{
	boolean	PWM_Q6_8  				:1;
	boolean	PWM_Q6_9  				:1;
	boolean	PWM_Q6_PHASE0  				:1;
	boolean	PWM_Q6_PHASE1  				:1;
	boolean reserved				:4;
} ADDRESS16_Bits;

typedef struct ADDRESS17_Bits			//0x17
{
	boolean	PWM_Q7_0  				:1;
	boolean	PWM_Q7_1  				:1;
	boolean	PWM_Q7_2  				:1;
	boolean	PWM_Q7_3  				:1;
	boolean	PWM_Q7_4  				:1;
	boolean	PWM_Q7_5  				:1;
	boolean	PWM_Q7_6  				:1;
	boolean	PWM_Q7_7  				:1;
} ADDRESS17_Bits;

typedef struct ADDRESS18_Bits			//0x18
{
	boolean	PWM_Q7_8  				:1;
	boolean	PWM_Q7_9  				:1;
	boolean	PWM_Q7_PHASE0  				:1;
	boolean	PWM_Q7_PHASE1  				:1;
	boolean reserved				:4;
} ADDRESS18_Bits;


typedef struct ADDRESS19_Bits			//0x19
{
	boolean	PWM_Q8_0  				:1;
	boolean	PWM_Q8_1  				:1;
	boolean	PWM_Q8_2  				:1;
	boolean	PWM_Q8_3  				:1;
	boolean	PWM_Q8_4  				:1;
	boolean	PWM_Q8_5  				:1;
	boolean	PWM_Q8_6  				:1;
	boolean	PWM_Q8_7  				:1;
} ADDRESS19_Bits;

typedef struct ADDRESS1A_Bits			//0x1A
{
	boolean	PWM_Q8_8  				:1;
	boolean	PWM_Q8_9  				:1;
	boolean	PWM_Q8_PHASE0  				:1;
	boolean	PWM_Q8_PHASE1  				:1;
	boolean RESERVED				:4;
} ADDRESS1A_Bits;

typedef struct ADDRESS1B_Bits			//0x1B
{
	boolean	WSSQ1   				:1;
	boolean	WSSQ2   				:1;
	boolean	WSS_TYPE   				:1;
	boolean	WSSP1   				:1;
	boolean	WSSP2   				:1;
	boolean	WSSP3   				:1;
	boolean	WSSP4   				:1;
	boolean	RESERVED   				:1;
} ADDRESS1B_Bits;

typedef struct ADDRESS1C_Bits			//0x1C
{
	boolean	WSLS1   				:1;
	boolean	WSLS2   				:1;
	boolean	WSLS3   				:1;
	boolean	WSLS4   				:1;
	boolean	STGMR_DIS   				:1;
	boolean	OCMR_DIS   				:1;
	boolean	STGPR_DIS   				:1;
	boolean	OCPR_DIS   				:1;
} ADDRESS1C_Bits;

typedef struct ADDRESS1D_Bits			//0x1D
{
	boolean	WSP1_LIMIT   				:1;
	boolean	WSP2_LIMIT   				:1;
	boolean	WSP3_LIMIT   				:1;
	boolean	WSP4_LIMIT   				:1;
	boolean	LMR_DIS   				:1;
	boolean	FGMR_DIS   				:1;
	boolean	FGPR_DIS   				:1;
	boolean	BREF_OK   				:1;
} ADDRESS1D_Bits;
typedef union
{
	uint8							U;
	ADDRESS00_Bits					B;
} ADDRESS00;

typedef union
{
	uint8							U;
	ADDRESS01_Bits					B;
} ADDRESS01;

typedef union
{
	uint8							U;
	ADDRESS02_Bits					B;
} ADDRESS02;

typedef union
{
	uint8							U;
	ADDRESS03_Bits					B;
} ADDRESS03;

typedef union
{
	uint8							U;
	ADDRESS04_Bits					B;
} ADDRESS04;

typedef union
{
	uint8							U;
	ADDRESS05_Bits					B;
} ADDRESS05;

typedef union
{
	uint8							U;
	ADDRESS06_Bits					B;
} ADDRESS06;

typedef union
{
	uint8							U;
	ADDRESS07_Bits					B;
} ADDRESS07;

typedef union
{
	uint8							U;
	ADDRESS08_Bits					B;
} ADDRESS08;

typedef union
{
	uint8							U;
	ADDRESS09_Bits					B;
} ADDRESS09;

typedef union
{
	uint8							U;
	ADDRESS0A_Bits					B;
} ADDRESS0A;

typedef union
{
	uint8							U;
	ADDRESS0B_Bits					B;
} ADDRESS0B;

typedef union
{
	uint8							U;
	ADDRESS0C_Bits					B;
} ADDRESS0C;

typedef union
{
	uint8							U;
	ADDRESS0D_Bits					B;
} ADDRESS0D;

typedef union
{
	uint8							U;
	ADDRESS0E_Bits					B;
} ADDRESS0E;

typedef union
{
	uint8							U;
	ADDRESS0F_Bits					B;
} ADDRESS0F;

typedef union
{
	uint8							U;
	ADDRESS10_Bits					B;
} ADDRESS10;

typedef union
{
	uint8							U;
	ADDRESS11_Bits					B;
} ADDRESS11;

typedef union
{
	uint8							U;
	ADDRESS12_Bits					B;
} ADDRESS12;

typedef union
{
	uint8							U;
	ADDRESS13_Bits					B;
} ADDRESS13;

typedef union
{
	uint8							U;
	ADDRESS14_Bits					B;
} ADDRESS14;

typedef union
{
	uint8							U;
	ADDRESS15_Bits					B;
} ADDRESS15;

typedef union
{
	uint8							U;
	ADDRESS16_Bits					B;
} ADDRESS16;

typedef union
{
	uint8							U;
	ADDRESS17_Bits					B;
} ADDRESS17;

typedef union
{
	uint8							U;
	ADDRESS18_Bits					B;
} ADDRESS18;

typedef union
{
	uint8							U;
	ADDRESS19_Bits					B;
} ADDRESS19;

typedef union
{
	uint8							U;
	ADDRESS1A_Bits					B;
} ADDRESS1A;

typedef union
{
	uint8							U;
	ADDRESS1B_Bits					B;
} ADDRESS1B;

typedef union
{
	uint8							U;
	ADDRESS1C_Bits					B;
} ADDRESS1C;

typedef union
{
	uint8							U;
	ADDRESS1D_Bits					B;
} ADDRESS1D;
#endif /* TPIC7218_A_REGDEF_H_ */

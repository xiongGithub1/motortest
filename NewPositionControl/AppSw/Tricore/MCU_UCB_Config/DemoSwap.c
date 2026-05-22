/*****************************************************************************
*
*   All Contents@CopyRight Of Intron Technology LTD.
*
*   All rights reserved.
*
*   Filename:    DemoSwap.c
*
*   Description: This is source file for DemoSwap
*
*   Revision History:
*
*   Date            Author          Description
*   ----------      ----------      -----------------------------------------
*   20xx-xx-xx      xxxxxxxx        Initial created
*
*****************************************************************************/
/*****************************************************************************
*   Include Files
*****************************************************************************/
#include "DemoSwap.h"
#include "FlashUcb.h"
#include "IfxScu_reg.h"
#include "Ifx_Ssw_Infra.h"
/*****************************************************************************
*   Local Define Definitions
*****************************************************************************/

#define IFXFLASH_CMD_BASE_ADDRESS            0xAF000000
#define UCB_BMHD0_ORIG_ADDRESS               0xAF400000
#define UCB_BMHD0_ORIG_CONFIRMATION_ADDRESS  UCB_BMHD0_ORIG_ADDRESS+496


#define UCB_UNLOCKED        0x43211234
#define UCB_CONFIRMED       0x57B5327F

uint32 BMHD0_ARRAY[32][4];

/*****************************************************************************
*   Local Type Definitions
*****************************************************************************/
typedef enum
{
	SWAP_A_BANK_ACTIVE = 0,
	SWAP_B_BANK_ACTIVE,
	SWAP_ACTIVE_ILLEGAL,
}SwapActiveBank_Type;

typedef struct
{
	uint32 MARKERLx;
	uint32 MARKERHx;
	uint32 CONFIRMATIONLx;
	uint32 CONFIRMATIONHx;
}SwapUcbStruct_Type;


typedef struct
{
	uint32 SectorConfirmation;
	uint32 Reserve;
}UcbConfirmationStruct_Type;

typedef union
{
	uint8 U8[8];
	UcbConfirmationStruct_Type US;
}UcbConfirmation_Type;



typedef union
{
	uint8 U8[16];
	SwapUcbStruct_Type US;
}SwapUcb_Type;


typedef struct
{
	SwapUcb_Type UCB;
	SwapActiveBank_Type ActiveBank;
	uint32 ActiveAddress;
	uint8 ActiveMarkerNumber;
	boolean IsEraseRequiredAtNextSwap;
}DemoSwap_VariableType;
/*****************************************************************************
*   Local Macro Definitions
*****************************************************************************/

/*****************************************************************************
*   Local Function Declarations
*****************************************************************************/

/*****************************************************************************
*   Local Data Definitions
*****************************************************************************/

/*****************************************************************************
*   Global Data Definitions
*****************************************************************************/
DemoSwap_VariableType DemoSwap_U;
boolean Demo_IsBMHD0Request;
/*****************************************************************************
*   Function Definitions
*****************************************************************************/
/*****************************************************************************
*
*   Function:     DemoSwap_EnableSwap
*
*   Description:  This is Swap Function Initial
*
*****************************************************************************/
void BMHD_Init(void)
{


}
/*****************************************************************************
*
*   Function:     DemoSwap_EnableSwap
*
*   Description:  This is Swap Demo
*
*****************************************************************************/

void DisableUCBPassword(uint32 UCBID)
{
	volatile uint32 *addr=(volatile uint32 *)(IFXFLASH_CMD_BASE_ADDRESS|0x553C);
    *addr=UCBID;
    *addr=0x00;
    *addr=0x00;
    *addr=0x00;
    *addr=0x00;
    *addr=0x00;
    *addr=0x00;
    *addr=0x00;
    *addr=0x00;
}

void BMHD_Core0(void)
{
    uint8 i,j;
    uint32 *p;
	unsigned short safetyWdtPassword;

	if(TRUE == Demo_IsBMHD0Request)
	{
		 Demo_IsBMHD0Request = FALSE;
		 p=(uint32*)(UCB_BMHD0_ORIG_CONFIRMATION_ADDRESS);
		 BMHD0_ARRAY[31][0]=*p;
		if(BMHD0_ARRAY[31][0]==UCB_CONFIRMED)
		{
			DisableUCBPassword(0x00);
		    safetyWdtPassword= Ifx_Ssw_getSafetyWatchdogPassword();
			/*Disable Global Interrupt*/
			IfxCpu_disableInterrupts();
			/*Check If Erase Need*/
			/*Disable EndInit*/
			Ifx_Ssw_clearSafetyEndinit(safetyWdtPassword);
			/*Erase Logical Sector*/
			FlashUcb_eraseSector(UCB_BMHD0_ORIG_ADDRESS);
			/*Enable EndInit*/
			Ifx_Ssw_setSafetyEndinit(safetyWdtPassword);
		}
		else
		{
			 for(i=0;i<32;i++)
				 for(j=0;j<4;j++)
				 {
					 p=(uint32*)(UCB_BMHD0_ORIG_ADDRESS+i*16+j*4);
					 BMHD0_ARRAY[i][j]=*p;
				 }
			/*Enter One Time*/
			/*Get Password*/
			safetyWdtPassword= Ifx_Ssw_getSafetyWatchdogPassword();
			/*Disable Global Interrupt*/
			IfxCpu_disableInterrupts();
			/*Check If Erase Need*/
			/*Disable EndInit*/
			Ifx_Ssw_clearSafetyEndinit(safetyWdtPassword);
			/*Erase Logical Sector*/
			FlashUcb_eraseSector(UCB_BMHD0_ORIG_ADDRESS);
			/*Enable EndInit*/
			Ifx_Ssw_setSafetyEndinit(safetyWdtPassword);
				/*wait until Unbusy */
			FlashUcb_waitUnbusy();
		}
		    /*Enter Page Mode*/
	        FlashUcb_enterPageMode();

	        /*wait until unbusy */
	        FlashUcb_waitUnbusy();

	        /*Load Data*/


	        FlashUcb_loadPage2X32(UCB_UNLOCKED, 0);

			/*Disable EndInit*/
	        Ifx_Ssw_clearSafetyEndinit(safetyWdtPassword);
	        /*write page*/
	        FlashUcb_writePage(UCB_BMHD0_ORIG_CONFIRMATION_ADDRESS);
		    /*Enable EndInit*/
	        Ifx_Ssw_setSafetyEndinit(safetyWdtPassword);

	        /*wait until unbusy */
	        FlashUcb_waitUnbusy();




//	        FlashUcb_enterPageMode();
//	        FlashUcb_waitUnbusy();
//	        FlashUcb_loadPage2X32(UCB_CONFIRMED, 0);
//			/*Disable EndInit*/
//	        Ifx_Ssw_clearSafetyEndinit(safetyWdtPassword);
//	        /*write page*/
//	        FlashUcb_writePage(UCB_BMHD0_ORIG_CONFIRMATION_ADDRESS);
//		    /*Enable EndInit*/
//	        Ifx_Ssw_setSafetyEndinit(safetyWdtPassword);
//
//	        /*wait until unbusy */
//	        FlashUcb_waitUnbusy();







		    /*Enter Page Mode*/
	        FlashUcb_enterPageMode();
	        /*wait until unbusy */
	        FlashUcb_waitUnbusy();
	        /*Load Data*/
	        FlashUcb_loadPage2X32(BMHD0_ARRAY[0][0],BMHD0_ARRAY[0][1]);
			/*Disable EndInit*/
	        Ifx_Ssw_clearSafetyEndinit(safetyWdtPassword);
	        /*write page*/
	        FlashUcb_writePage(UCB_BMHD0_ORIG_ADDRESS);
		    /*Enable EndInit*/
	        Ifx_Ssw_setSafetyEndinit(safetyWdtPassword);

	        FlashUcb_waitUnbusy();

	        FlashUcb_enterPageMode();
	        /*wait until unbusy */
	        FlashUcb_waitUnbusy();
	        /*Load Data*/
	        FlashUcb_loadPage2X32(BMHD0_ARRAY[0][2],BMHD0_ARRAY[0][3]);
			/*Disable EndInit*/
	        Ifx_Ssw_clearSafetyEndinit(safetyWdtPassword);
	        /*write page*/
	        FlashUcb_writePage(UCB_BMHD0_ORIG_ADDRESS+0x08);
		    /*Enable EndInit*/
	        Ifx_Ssw_setSafetyEndinit(safetyWdtPassword);

	        FlashUcb_waitUnbusy();


//	    /*----Write MARKER-----*/
//	    /*Enter Page Mode*/
//        FlashUcb_enterPageMode();
//        /*wait until unbusy */
//        FlashUcb_waitUnbusy();
//        /*Load Data*/
//        FlashUcb_loadPage2X32(UCB_CONFIRMED, 0);
//		/*Disable EndInit*/
//        Ifx_Ssw_clearSafetyEndinit(safetyWdtPassword);
//        /*write page*/
//        FlashUcb_writePage(UCB_BMHD0_ORIG_CONFIRMATION_ADDRESS);
//	    /*Enable EndInit*/
//        Ifx_Ssw_setSafetyEndinit(safetyWdtPassword);
//
//        /*wait until unbusy */
//        FlashUcb_waitUnbusy();
//
//
//

		/*Trigger Reset*/

//		Mcu_PerformReset();
	}
}
/*End of DemoSwap.c file*/

/*
 * DFlash.c
 *
 *  Created on: 2023Äê8ÔÂ23ÈÕ
 *      Author: zhaopinyong
 */


#include "DFlash.h"

#define DFLASH_PAGE_LENGTH          IFXFLASH_DFLASH_PAGE_LENGTH /* 0x8 = 8 Bytes (smallest unit that can be			*/
#define FLASH_MODULE                0                           /* Macro to select the flash (PMU) module           */
#define DATA_FLASH_0                IfxFlash_FlashType_D0       /* Define the Data Flash Bank to be used            */
#define DFLASH_STARTING_ADDRESS     0xAF000000                  /* Address of the DFLASH where the data is written  */

#define MEM(address)                *((uint32 *)(address))      /* Macro to simplify the access to a memory address */


void DFlashReadData(uint32 addressOffsetPage, MotorControl* const motorCtrl)
{
	motorCtrl->dflash.addressOffsetPage = addressOffsetPage;
	motorCtrl->dflash.ReadData[addressOffsetPage][0] = MEM(DFLASH_STARTING_ADDRESS+addressOffsetPage*DFLASH_PAGE_LENGTH);
	motorCtrl->dflash.ReadData[addressOffsetPage][1] = MEM(DFLASH_STARTING_ADDRESS+addressOffsetPage*DFLASH_PAGE_LENGTH + 4);
}

/* This function flashes the Data Flash memory.
 * It is not needed to run this function from the PSPR, thus functions from the Program Flash memory can be called
 * inside.
 *
 * The smallest unit of an operation is a page and one page is 64bits or 8 bytes
 */
void DFlashWriteData(uint32 addressOffsetPage, MotorControl* const motorCtrl)
{
    /* --------------- ERASE PROCESS --------------- */
    /* Get the current password of the Safety WatchDog module */
    uint16 endInitSafetyPassword = IfxScuWdt_getSafetyWatchdogPassword();

    /* Erase the sector */
    IfxScuWdt_clearSafetyEndinit(endInitSafetyPassword);        /* Disable EndInit protection                       */
//    IfxFlash_eraseMultipleSectors(DFLASH_STARTING_ADDRESS, DFLASH_NUM_SECTORS); /* Erase the given sector         */
    IfxFlash_eraseSector(DFLASH_STARTING_ADDRESS + addressOffsetPage * DFLASH_PAGE_LENGTH);
    IfxScuWdt_setSafetyEndinit(endInitSafetyPassword);          /* Enable EndInit protection                        */

    /* Wait until the sector is erased */
    IfxFlash_waitUnbusy(FLASH_MODULE, DATA_FLASH_0);

    /* --------------- WRITE PROCESS --------------- */
	uint32 pageAddr = DFLASH_STARTING_ADDRESS + addressOffsetPage * DFLASH_PAGE_LENGTH; /* Get the address of the page     */

	/* Enter in page mode */
	IfxFlash_enterPageMode(pageAddr);

	/* Wait until page mode is entered */
	IfxFlash_waitUnbusy(FLASH_MODULE, DATA_FLASH_0);

	/* Load data to be written in the page */
	IfxFlash_loadPage2X32(pageAddr, motorCtrl->dflash.WriteData[addressOffsetPage][0], motorCtrl->dflash.WriteData[addressOffsetPage][1]); /* Load two words of 32 bits each            */

	/* Write the loaded page */
	IfxScuWdt_clearSafetyEndinit(endInitSafetyPassword);    /* Disable EndInit protection                       */
	IfxFlash_writePage(pageAddr);                           /* Write the page                                   */
	IfxScuWdt_setSafetyEndinit(endInitSafetyPassword);      /* Enable EndInit protection                        */

	/* Wait until the data is written in the Data Flash memory */
	IfxFlash_waitUnbusy(FLASH_MODULE, DATA_FLASH_0);
}

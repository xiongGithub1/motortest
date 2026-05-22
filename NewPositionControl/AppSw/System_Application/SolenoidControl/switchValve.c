/******************************************************************************
 *   File name: switchValve.c
 *
 *  Created on: 2023.08.21
 *      Author: honghao yuan
 ******************************************************************************/



/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Types.h"
#include "TPIC7218.h"
#include "switchValve.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/


/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/


/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/


/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

switchValveS switchValveG[6] = {{0}};
uint8 lastData=0;
uint8 valveSwitch=0;
/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/

/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:
 @ Author:honghao yuan
 @ Date:2023.08.21
 ============================================================================
 */
void initSwitchValveF(void)
{
    uint8 i;

    /*
     * these are for chip 1
     */
    switchValveG[MotorToWheelEndLeft_H].dutyActive = 100;
    switchValveG[MotorToWheelEndLeft_H].dutyKeep = 50;

    switchValveG[OutletValveFrontLeft_O].dutyActive = 100;
    switchValveG[OutletValveFrontLeft_O].dutyKeep = 50;

    switchValveG[OutletValveRearRight_P].dutyActive = 100;
    switchValveG[OutletValveRearRight_P].dutyKeep = 50;

    /*
     * these are for chip 2
     */
    switchValveG[OutletValveRearLeft_R].dutyActive = 100;
    switchValveG[OutletValveRearLeft_R].dutyKeep = 50;

    switchValveG[OutletValveFrontRight_Q].dutyActive = 100;
    switchValveG[OutletValveFrontRight_Q].dutyKeep = 50;

    switchValveG[MotorToWheelEndRight_J].dutyActive = 100;
    switchValveG[MotorToWheelEndRight_J].dutyKeep = 50;

    for(i=0; i<6; i++)
    {
        switchValveG[i].state = 0;
        switchValveG[i].counterThreshold = 1;
    }
}
/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:1ms
 @ Author:honghao yuan
 @ Date:2023.08.21
 ============================================================================
 */
void switchValveControlF(switchValveS *pP, uint8 index, uint8 *driveState)// 1ms
{
    switch(pP[index].state)
    {
        case stopCurrentM://0
            pP[index].periodTick = 0;
            pP[index].counter = 0;
            pP[index].period = 100;
            (*driveState) &= ~((uint8)1<<index);
            break;

        case activeCurrentM://1
        	pP[index].counter++;
            if(pP[index].periodTick == 0)// T = n + 1
            {
                pP[index].periodTick++;
                (*driveState) |= (uint8)1<<index;
            }
            else if(pP[index].periodTick < pP[index].period)
            {
                if(pP[index].periodTick == pP[index].dutyActive)
                {
                    (*driveState) &= ~((uint8)1<<index);
                }
                pP[index].periodTick++;
            }
            else
            {
                pP[index].periodTick = 1;
                (*driveState) |= (uint8)1<<index;
            }

            if(pP[index].counter == pP[index].counterThreshold)// 13?
            {
            	pP[index].counter=0;
                pP[index].state = keepCurrentM;
            }
            break;

        case keepCurrentM://2
            if(pP[index].periodTick < pP[index].period)
            {
                if(pP[index].periodTick == pP[index].dutyKeep)
                {
                    (*driveState) &= ~((uint8)1<<index);
                }
                pP[index].periodTick++;
            }
            else
            {
                pP[index].periodTick = 1;
                (*driveState) |= (uint8)1<<index;
            }
            break;

        default:
            break;
    }
}

/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:
 @ Author:honghao yuan
 @ Date:2023.08.21
 ============================================================================
 */

void switchValveSubroutineF(void)
{
    switchValveControlF(switchValveG, MotorToWheelEndLeft_H, &valveSwitch);
    switchValveControlF(switchValveG, OutletValveFrontLeft_O, &valveSwitch);
    switchValveControlF(switchValveG, OutletValveRearRight_P, &valveSwitch);
    switchValveControlF(switchValveG, OutletValveRearLeft_R, &valveSwitch);
    switchValveControlF(switchValveG, OutletValveFrontRight_Q, &valveSwitch);
    switchValveControlF(switchValveG, MotorToWheelEndRight_J, &valveSwitch);

    if(valveSwitch != lastData)
    {
        if((valveSwitch&0x07) != (lastData&0x07))//0000 0111
        {
            tpic7218_write_interrupt_CMD(0x10, valveSwitch|0xf8, 0, TRUE);
//            tpic7218_write(0x10,valveSwitch|0xf8,0);
        }
        if((valveSwitch&0x38) != (lastData&0x38))//0011 1000
        {
            tpic7218_write_interrupt_CMD(0x10, (valveSwitch>>3)|0xf8, 1, TRUE);
//            tpic7218_write(0x10,(valveSwitch>>3)|0xf8,1);
        }
        lastData = valveSwitch;
    }
}

/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:
 @ Author:honghao yuan
 @ Date:2023.08.21
 ============================================================================
 */
/*############################################################################*/
 /* file end */




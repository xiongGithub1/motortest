#ifndef SENT_H_
#define SENT_H_

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <Ifx_Types.h>
#include "Configuration.h"
#include "IfxSent_Sent.h"


/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
typedef struct
{
    IfxSent_Sent         sent;
    IfxSent_Sent_Channel sentChannel;
    volatile uint32      interruptCounter;
    volatile uint32      sentRawData;
    volatile uint8       sentStatus;
    volatile uint32     sentPressureData;
    volatile float32    pressureValue;
    volatile int         errors[10];
    volatile uint32		 sentWatchDogLapseCount;
    volatile float32    temperatureValue;
    volatile uint32      sentTemperatureData;
} App_Sent;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
IFX_EXTERN App_Sent MotorPressureSent;
IFX_EXTERN App_Sent displacementPressureSent;


/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
IFX_EXTERN void motorPressureSensorSentBasic_init(void);

IFX_EXTERN void displacementPressureSensorSentBasic_init(void);

IFX_EXTERN void SentBasic_run(void);



#endif /* SENT_H_ */

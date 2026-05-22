/*
 * TLE9180.h
 *
 *  Created on: 2023骞�鏈�3鏃�
 *      Author: zhaopinyong
 */

#ifndef TLE9180_TLE9180_H_
#define TLE9180_TLE9180_H_

#include "If/SpiIf.h"
#include "Port/Std/IfxPort.h"
#include "Cpu/Std/IfxCpu_Intrinsics.h"
#include "Qspi/SpiMaster/IfxQspi_SpiMaster.h"
#include "PmsmFoc_InitTLE9180.h"


/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
// SPI Configurations for TLF35584 Channel receive
//#define IFX_TLE9180_SPI_BUFFER_SIZE         (68U)
#define IFX_TLE9180_BAUDRATE                (1.0e6)   /* Max 10Mbit/s  */
#define IFX_TLE9180_DATAWIDTH               (24U)

#define BUFFER_SIZE 	0x68

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/** \brief SPI Transmit frame bit-field for TLE9180
 *
 */
typedef struct{
    unsigned CRC:3;             /** \brief [0..2] crc3 */
    unsigned :5;                /** \brief [3..7] reserved */
    unsigned DATA:8;            /** \brief [8..15] data field */
    unsigned ADDRESS:7;         /** \brief [16..22] address field */
    unsigned C:1;               /** \brief [23] read/write control */
    unsigned :8;                /** \brief [24..31] unused */
} IfxTLE9180_SpiTx_bits;

/** \brief SPI Receive frame bit-field for TLE9180
 *
 */
typedef struct{
    unsigned CRC:3;             /** \brief [0..2] crc3 */
    unsigned :1;                /** \brief [3] reserved */
    unsigned DATA:8;            /** \brief [4..11] data field */
    unsigned ADDRESS:7;         /** \brief [12..18] address field */
    unsigned SPLEVENT:1;        /** \brief [19] SPI Status Special Event Flag */
    unsigned SPIERR:1;          /** \brief [19] SPI Status SPI communication error Flag */
    unsigned CONFVALID:1;       /** \brief [19] SPI Status Config Valid Flag */
    unsigned WARNING:1;         /** \brief [19] SPI Status Warning Flag */
    unsigned ERROR:1;           /** \brief [19] SPI Status Error Flag */
    unsigned :8;                /** \brief [24..31] unused */
} IfxTLE9180_SpiRx_bits;

/** \brief SPI Transmit data structure for TLE9180
 *
 */
typedef union
{
    uint32 U;                   /** \brief Unsigned access */
    IfxTLE9180_SpiTx_bits B; /** \brief Bitfield access */
} IfxTLE9180_SpiTx;

/** \brief SPI Receive data structure for TLE9180
 *
 */
typedef union
{
    uint32 U;                   /** \brief Unsigned access */
    IfxTLE9180_SpiRx_bits B; /** \brief Bitfield access */
} IfxTLE9180_SpiRx;


typedef struct
{
    IfxPort_Pin    *inhibit;                /**< \brief Output pin Inhibit */
    IfxPort_Pin    *enable;                 /**< \brief Output pin Enable */
    IfxPort_Pin    *safeOff;                /**< \brief Output pin SafetyOff */
    IfxPort_Pin    *error;                  /**< \brief Input pin Error */
}IfxTLE9180_Pins;

typedef boolean (*IfxTLE9180_SpiExchangeIfPtrType)(void *, void *, void *, Ifx_SizeT);

typedef struct
{
    IfxTLE9180_SpiExchangeIfPtrType spiExchange;
}IfxTLE9180_spiInterfaces;

typedef enum
{
    IfxTLE9180_Possibility_none = 0,
    IfxTLE9180_Possibility_Ls = 1,
    IfxTLE9180_Possibility_Hs = 2
}IfxTLE9180_Possibility;

typedef struct
{
	uint32	            		size;
	IfxTLE9180_Pins     		pins;
	IfxQspi_SpiMaster_Channel   *spiChannel;
	IfxTLE9180_spiInterfaces 	spiIf;
}IfxTLE9180_Config;

typedef struct
{
    IfxTLE9180_SpiRx   			receiveBuffer[0x68];
    IfxTLE9180_SpiTx   			transmitBuffer[0x68];
    IfxTLE9180_SpiRx   			receive;
    IfxTLE9180_SpiTx   			transmit;
    IfxTLE9180_Pins   			pins;
    IfxTLE9180_spiInterfaces 	spiIf;
    IfxQspi_SpiMaster_Channel 	*spiMasterChannel;
    uint8						errorConfigFlag;
}IfxTLE9180;

typedef struct
{
	IfxQspi_SpiMaster         spiMaster;        /**< \brief Spi Master handle */
	IfxQspi_SpiMaster_Channel spiMasterChannel; /**< \brief Spi Master Channel handle */
} TLE9180_SPI;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

extern TLE9180_SPI tle9180_spi;
extern IfxTLE9180 ifxTLE9180;

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
IFX_STATIC boolean IfxTLE9180_port_init(IfxTLE9180 *handle);
IFX_STATIC boolean IfxTLE9180_loadStartupConfiguration(IfxTLE9180 *handle);
IFX_STATIC boolean IfxTLE9180_loadStarup_ReadErrorStatus(IfxTLE9180 *handle);
IFX_STATIC boolean IfxTLE9180_loadStarup_ReadErrorStatus_again(IfxTLE9180 *handle);
IFX_STATIC boolean IfxTLE9180_loadControlConfiguration(IfxTLE9180 *handle);
IFX_STATIC boolean IfxTLE9180_loadStarup_SpiTest(IfxTLE9180 *handle);

IFX_EXTERN uint8   IfxTLE9180_Init(IfxTLE9180 *handle, const IfxTLE9180_Config *config);
IFX_EXTERN boolean IfxTLE9180_readRegister(IfxTLE9180 *handle);
IFX_EXTERN void Tle9180_ENA_Reset(IfxTLE9180 *handle);
IFX_EXTERN void IfxTLE9180_ReadOnlyErrorStatus(IfxTLE9180 *handle);

IFX_INLINE void spi_nop(IfxTLE9180 *handle);
IFX_INLINE void Get_Rx(IfxTLE9180 *handle);
IFX_INLINE void TLE9180_spi_interface(IfxTLE9180 *handle, uint32 *pdata);


/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/

IFX_INLINE void IfxTLE9180_deactivateInhibit(IfxTLE9180* handle)
{
    IfxPort_setPinState(handle->pins.inhibit->port, handle->pins.inhibit->pinIndex, IfxPort_State_high);
}

IFX_INLINE void IfxTLE9180_activateInhibit(IfxTLE9180* handle)
{
    IfxPort_setPinState(handle->pins.inhibit->port, handle->pins.inhibit->pinIndex, IfxPort_State_low);
}

IFX_INLINE void IfxTLE9180_activateEnable(IfxTLE9180* handle)
{
    IfxPort_setPinState(handle->pins.enable->port, handle->pins.enable->pinIndex, IfxPort_State_high);
}

IFX_INLINE void IfxTLE9180_deactivateEnable(IfxTLE9180* handle)
{
    IfxPort_setPinState(handle->pins.enable->port, handle->pins.enable->pinIndex, IfxPort_State_low);
}

IFX_INLINE void IfxTLE9180_activateSafeOff(IfxTLE9180* handle)
{
    IfxPort_setPinState(handle->pins.safeOff->port, handle->pins.safeOff->pinIndex, IfxPort_State_low);
}

IFX_INLINE void IfxTLE9180_deactivateSafeOff(IfxTLE9180* handle)
{
    IfxPort_setPinState(handle->pins.safeOff->port, handle->pins.safeOff->pinIndex, IfxPort_State_high);
}

IFX_INLINE boolean IfxTLE9180_getErrorState(IfxTLE9180* handle)
{
    return (IfxPort_getPinState(handle->pins.error->port, handle->pins.error->pinIndex) ? TRUE:FALSE);
}



#endif /* TLE9180_TLE9180_H_ */

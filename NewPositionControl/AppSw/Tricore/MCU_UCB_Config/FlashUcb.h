#ifndef FLASHUCB_H
#define FLASHUCB_H 1

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include "IfxDmu_reg.h"

typedef enum
{
    IfxFlash_FlashType_D0 = 0,  /**< \brief data flash #0 */
    IfxFlash_FlashType_D1 = 1,  /**< \brief data flash #1 */
    IfxFlash_FlashType_P0 = 2,  /**< \brief program flash #0 */
    IfxFlash_FlashType_P1 = 3,  /**< \brief program flash #1 */
    IfxFlash_FlashType_P2 = 4,  /**< \brief program flash #2 */
    IfxFlash_FlashType_P3 = 5,  /**< \brief program flash #3 */
    IfxFlash_FlashType_Fa = 16  /**< \brief program flash array */
} IfxFlash_FlashType;

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/
#define FLASHUCB_CMD_BASE_ADDRESS                        (0xaf000000)

/******************************************************************************/
/*-------------------------Inline Function Prototypes-------------------------*/
/******************************************************************************/
inline void FlashUcb_enterPageMode(void);
inline void FlashUcb_eraseSector(uint32 sectorAddr);
inline void FlashUcb_writePage(uint32 pageAddr);
inline void FlashUcb_waitUnbusy(void);
inline void FlashUcb_loadPage2X32(uint32 wordL, uint32 wordU);


/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/

inline void FlashUcb_enterPageMode(void)
{
    volatile uint32 *addr1 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0x5554);

    *addr1 = 0x5D;
    __dsync();

}


inline void FlashUcb_eraseSector(uint32 sectorAddr)
{
    volatile uint32 *addr1 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0xaa50);
    volatile uint32 *addr2 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0xaa58);
    volatile uint32 *addr3 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0xaaa8);
    volatile uint32 *addr4 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0xaaa8);

    *addr1 = sectorAddr;
    *addr2 = 1;
    *addr3 = 0x80;
    *addr4 = 0x50;

    __dsync();
}


inline void FlashUcb_loadPage2X32(uint32 wordL, uint32 wordU)
{
    volatile uint32 *addr1 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0x55f0);

    *addr1 = wordL;
    addr1++;
    *addr1 = wordU;

    __dsync();
}

inline void FlashUcb_waitUnbusy(void)
{
    while (DMU_HF_STATUS.U & (1 << IfxFlash_FlashType_D0))
    {

    }
    __dsync();
}

inline void FlashUcb_writePage(uint32 pageAddr)
{
    volatile uint32 *addr1 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0xaa50);
    volatile uint32 *addr2 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0xaa58);
    volatile uint32 *addr3 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0xaaa8);
    volatile uint32 *addr4 = (volatile uint32 *)(FLASHUCB_CMD_BASE_ADDRESS | 0xaaa8);

    *addr1 = pageAddr;
    *addr2 = 0x00;
    *addr3 = 0xa0;
    *addr4 = 0xaa;

    __dsync();
}


#endif /* FLASH_UCB_H */

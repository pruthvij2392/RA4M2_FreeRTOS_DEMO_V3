#ifndef W25QXX_H_
#define W25QXX_H_

#include "comman.h"

#define TotalFrameinflash   50000

#define GET_FRAME_SIZE(n) ((n) <= 32  ? 32  : \
                           (n) <= 64  ? 64  : \
                           (n) <= 128 ? 128 : \
                           (n) <= 256 ? 256 : \
                           (n) <= 512 ? 512 : 1024)

#define DataFrameByte       GET_FRAME_SIZE(sizeof(Send))

/* Winbond SPIFalsh ID */
#define W25Q32              0XEF15
#define W25Q64              0XEF16
#define W25Q128             0XEF17
#define W25Q256             0XEF18

#define WinbondFlash    W25Q64

#if WinbondFlash == 0XEF15
    #define LastSect            1021
    #define First_MEM_Sector    1022
    #define PF_MEM_Sector       1023
#elif WinbondFlash == 0XEF16
    #define LastSect            2045
    #define First_MEM_Sector    2046
    #define PF_MEM_Sector       2047
#elif WinbondFlash == 0XEF17
    #define LastSect            4093
    #define First_MEM_Sector    4094
    #define PF_MEM_Sector       4095
#elif WinbondFlash == 0XEF18
    #define LastSect            8189
    #define First_MEM_Sector    8190
    #define PF_MEM_Sector       8191
#endif

_Static_assert(TotalFrameinflash <= (LastSect * (4096 / DataFrameByte)), "TotalFrameinflash not possible");

void FRAME_FLASH_TO_EEPROM();

uint16_t SPI_Flash_ReadID(void);
void SPI_Flash_Read(uint8_t *pBuffer, uint32_t ReadAddr, uint32_t size);
void SPI_Flash_Erase_Sector(uint32_t Dst_Addr);
void SPI_Flash_Write_NoCheck(uint8_t *pBuffer, uint32_t WriteAddr,uint32_t size);

#endif /* W25QXX_H_ */

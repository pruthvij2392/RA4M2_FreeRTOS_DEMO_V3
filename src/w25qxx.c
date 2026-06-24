#include "w25qxx.h"
#include "comman.h"
#include "stdint.h"
#include "stdio.h"
#include "string.h"

/* Winbond SPIFalsh Instruction List */
#define W25X_WriteEnable 0x06
#define W25X_WriteDisable 0x04
#define W25X_ReadStatusReg 0x05
#define W25X_FastReadData 0x0B
#define W25X_PageProgram 0x02
#define W25X_SectorErase 0x20
#define W25X_ManufactDeviceID 0x90

void FlashSectorMove(uint32_t Sect);

unsigned char SPI_Read(void);
void SPI_Write(unsigned char data);
uint8_t SPI_Flash_ReadSR(void);
void SPI_FLASH_Write_SR(uint8_t sr);
void SPI_Flash_Wait_Busy(void);
void SPI_FLASH_Write_Enable(void);
void SPI_FLASH_Write_Disable(void);
void SPI_Flash_Write_Page(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t size);
//==================================================================================================================

void FRAME_WRITE_TO_ExFLASH()
{
  if (PF.frame_idx >= (4096 / DataFrameByte))
  {
    PF.sector++;
    if (PF.FlashFull == 1)
    {
      FlashSectorMove(PF.sector);
    }
    SPI_Flash_Erase_Sector(PF.sector);
    PF.sector_addr = (uint32_t)(PF.sector * 4096);
    PF.frame_idx = 0;
  }
  PF.flash_Add = (PF.sector_addr + (PF.frame_idx * DataFrameByte));

  if (PF.flash_Add <= 0)
  {
    if (PF.FlashFull == 1)
    {
      FlashSectorMove(0);
    }
    SPI_Flash_Erase_Sector(0);
  }

  SPI_Flash_Write_NoCheck((uint8_t *)&Send, PF.flash_Add, sizeof(Send));

  PF.frame_idx++;
  PF.Massege_No++;
  if (PF.Rd_Frame_idx < TotalFrameinflash)
  {
    PF.Rd_Frame_idx++;
  }

  if (PF.Massege_No >= (TotalFrameinflash + 1))
  {
    PF.FlashFull = 1;
    PF.Massege_No = 1;
    temp.SendCnt = 1;
    PF.frame_idx = 0;
    PF.sector = 0;
    PF.sector_addr = 0;
    PF.flash_Add = 0;
  }
}

void FlashSectorMove(uint32_t Sect)
{
  uint32_t SecAdd = Sect * 4096;
  uint32_t LastSecAdd;
  uint16_t lp;
  uint8_t Data_Frame[DataFrameByte];

  SPI_Flash_Erase_Sector(LastSect); // erase last sector

  for (lp = 0; lp < (4096 / DataFrameByte); lp++)
  {
    LastSecAdd = (uint32_t)((LastSect * 4096) + (lp * DataFrameByte));
    SPI_Flash_Read(Data_Frame, SecAdd, DataFrameByte);
    vTaskDelay(2);
    SPI_Flash_Write_NoCheck(Data_Frame, LastSecAdd,
                            DataFrameByte); // move data in last sector
    SecAdd += DataFrameByte;
  }
}

//==================================================================================================================

void SPI_Write(unsigned char data)
{
  for (uint8_t im = 0; im < 8; im++)
  {
    R_IOPORT_PinWrite(&g_ioport_ctrl, MOSI_Pin,
                      (data & 0x80) ? BSP_IO_LEVEL_HIGH : BSP_IO_LEVEL_LOW);
    R_IOPORT_PinWrite(&g_ioport_ctrl, CLK_Pin, BSP_IO_LEVEL_LOW);
    R_IOPORT_PinWrite(&g_ioport_ctrl, CLK_Pin, BSP_IO_LEVEL_HIGH);
    data <<= 1;
  }
}

unsigned char SPI_Read(void)
{
  unsigned char data = 0x00, MISO_Val;
  for (uint8_t in = 0; in < 8; in++)
  {
    data <<= 1;
    R_IOPORT_PinWrite(&g_ioport_ctrl, CLK_Pin, BSP_IO_LEVEL_LOW);
    R_IOPORT_PinRead(&g_ioport_ctrl, MISO_Pin, &MISO_Val);
    if (MISO_Val)
      data |= 0x01;
    R_IOPORT_PinWrite(&g_ioport_ctrl, CLK_Pin, BSP_IO_LEVEL_HIGH);
  }
  return data;
}

uint8_t SPI_Flash_ReadSR(void)
{
  uint8_t byte = 0;
  R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_LOW);
  SPI_Write(W25X_ReadStatusReg);
  byte = SPI_Read();
  R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_HIGH);
  return byte;
}

void SPI_Flash_Wait_Busy(void)
{
  int timeout = 5000;
  while (((SPI_Flash_ReadSR() & 0x01) == 0x01) && timeout > 0)
  {
    vTaskDelay(1);
    timeout--;
  }
}

void SPI_FLASH_Write_Enable(void)
{
  R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_LOW);
  SPI_Write(W25X_WriteEnable);
  R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_HIGH);
}

void SPI_FLASH_Write_Disable(void)
{
  R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_LOW);
  SPI_Write(W25X_WriteDisable);
  R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_HIGH);
}

uint16_t SPI_Flash_ReadID(void)
{
  uint16_t Temp = 0;
  if (xSemaphoreTake(g_spi_flash_mutex, portMAX_DELAY) == pdTRUE)
  {
    R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_LOW);
    SPI_Write(W25X_ManufactDeviceID);
    SPI_Write(0x00);
    SPI_Write(0x00);
    SPI_Write(0x00);
    Temp |= SPI_Read() << 8;
    Temp |= SPI_Read();
    R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_HIGH);
    xSemaphoreGive(g_spi_flash_mutex);
  }
  return Temp;
}

void SPI_Flash_Read(uint8_t *pBuffer, uint32_t ReadAddr, uint32_t size)
{
  if (xSemaphoreTake(g_spi_flash_mutex, portMAX_DELAY) == pdTRUE)
  {
    R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_LOW);
    SPI_Write(W25X_FastReadData);
    SPI_Write((uint8_t)((ReadAddr) >> 16));
    SPI_Write((uint8_t)((ReadAddr) >> 8));
    SPI_Write((uint8_t)ReadAddr);
    SPI_Write(0x00);

    for (uint32_t i = 0; i < size; i++)
    {
      pBuffer[i] = SPI_Read();
    }

    R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_HIGH);
    xSemaphoreGive(g_spi_flash_mutex);
  }
}

void SPI_Flash_Erase_Sector(uint32_t Dst_Addr)
{
  Dst_Addr *= 4096;
  if (xSemaphoreTake(g_spi_flash_mutex, portMAX_DELAY) == pdTRUE)
  {
    SPI_FLASH_Write_Enable();
    SPI_Flash_Wait_Busy();
    R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_LOW);
    SPI_Write(W25X_SectorErase);
    SPI_Write((uint8_t)((Dst_Addr) >> 16));
    SPI_Write((uint8_t)((Dst_Addr) >> 8));
    SPI_Write((uint8_t)Dst_Addr);
    R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_HIGH);
    SPI_Flash_Wait_Busy();
    xSemaphoreGive(g_spi_flash_mutex);
  }
}

void SPI_Flash_Write_Page(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t size)
{
  uint16_t i;

  SPI_FLASH_Write_Enable();
  R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_LOW);
  SPI_Write(W25X_PageProgram);
  SPI_Write((uint8_t)((WriteAddr) >> 16));
  SPI_Write((uint8_t)((WriteAddr) >> 8));
  SPI_Write((uint8_t)WriteAddr);

  for (i = 0; i < size; i++)
  {
    SPI_Write(pBuffer[i]);
  }

  R_IOPORT_PinWrite(&g_ioport_ctrl, CS_Pin, BSP_IO_LEVEL_HIGH);
  SPI_Flash_Wait_Busy();
}

void SPI_Flash_Write_NoCheck(uint8_t *pBuffer, uint32_t WriteAddr,
                             uint32_t size)
{
  if (xSemaphoreTake(g_spi_flash_mutex, portMAX_DELAY) == pdTRUE)
  {
    uint32_t pageremain;
    pageremain = 256 - WriteAddr % 256;
    if (size <= pageremain)
      pageremain = size;

    while (1)
    {
      SPI_Flash_Write_Page(pBuffer, WriteAddr, (uint16_t)pageremain);
      if (size == pageremain)
        break;
      else
      {
        pBuffer += pageremain;
        WriteAddr += pageremain;
        size -= pageremain;
        if (size > 256)
          pageremain = 256;
        else
          pageremain = size;
      }
    }
    xSemaphoreGive(g_spi_flash_mutex);
  }
}

#include "USB_Task.h"
#include "w25qxx.h"
#include <comman.h>
#include <dwin_lcd.h>
#include <rs485_two.h>
#include <stdio.h>
#include <string.h>

bool LED2_State;

/* Buffer for accumulating records before writing to USB */
static volatile uint8_t g_usb_control = false;

void usb_write_operation(void);

void free_rtos_fat_callback(rm_freertos_plus_fat_callback_args_t *p_args)
{
  if (p_args->event & RM_FREERTOS_PLUS_FAT_EVENT_MEDIA_INSERTED)
  {
    g_usb_event = 1;
  }
  else if (p_args->event & RM_FREERTOS_PLUS_FAT_EVENT_MEDIA_REMOVED)
  {
    g_usb_event = 10;
  }
}

void usb_write_operation(void)
{
  bool preDone;
  uint16_t frameNo;
  FF_Disk_t my_disk;
  FF_FILE *file_pointer = NULL;
  static char g_write_buffer[8192] __attribute__((aligned(32)));
  static int32_t buffer_index = 0;
  static char USB_CSV_FILENAME[128];
  static uint32_t i_eep, eep_add = 0, Total_Records = 0;

  RM_FREERTOS_PLUS_FAT_DiskInit(&g_rm_freertos_plus_fat0_ctrl,
                                &g_rm_freertos_plus_fat0_disk_cfg, &my_disk);
  FF_Mount(&my_disk, my_disk.xStatus.bPartitionNumber);
  FF_FS_Add("/", &my_disk);

  sprintf(USB_CSV_FILENAME, "%.6s_%02hu.csv", first.Device_ID, PF.FileNo);
  file_pointer = ff_fopen(USB_CSV_FILENAME, "w");

  /* Write Header padded to 512 bytes to align file offset for zero-copy DMA */
  char header[512];
  memset(header, ' ', sizeof(header));
  const char *header_text =
      "Sr No,DATE,TIME,LATITUDE,LONGITUDE,WIND SPEED,WIND "
      "DIRECTION,TEMPERATURE,HUMIDITY,PRESSURE,SOLAR RADIATION,RAINFALL,SIGNAL "
      "STRENGTH,BATTERY VOLT";
  memcpy(header, header_text, strlen(header_text));
  header[510] = '\r';
  header[511] = '\n';
  ff_fwrite(header, 1, 512, file_pointer);

  eep_add = 0;
  frameNo = 0;
  preDone = 0;
  buffer_index = 0;
  Total_Records = PF.Rd_Frame_idx;
  for (i_eep = 0; i_eep < Total_Records; i_eep++)
  {
    if (PF.FlashFull == 1)
    {
      if ((eep_add == (PF.flash_Add + DataFrameByte)) && (PF.Massege_No != 1))
      {
        if (PF.frame_idx != (4096 / DataFrameByte))
        {
          eep_add =
              (uint32_t)((LastSect * 4096) + (PF.frame_idx * DataFrameByte));
          preDone = 1;
        }
      }
    }

    Run_Send_t usb_send = {0};
    SPI_Flash_Read((uint8_t *)&usb_send, eep_add, sizeof(usb_send));

    int len = sprintf(
        &g_write_buffer[buffer_index],
        "%lu,%.2hu-%.2hu-%.2hu,%.2hu:%.2hu:%.2hu,%f,%f,%0.2f,%u,%0.1f,%0.1f,%0."
        "1f,%u,%0.1f,%hu,%0.1f\r\n",
        i_eep + 1, usb_send.date, usb_send.month, usb_send.year, usb_send.hour,
        usb_send.minute, usb_send.second, usb_send.latitude, usb_send.longitude,
        usb_send.Wind_Speed, usb_send.Wind_Dir, usb_send.Temperature,
        usb_send.Humidity, usb_send.Pressure, usb_send.SolarRadiation,
        (float)((float)usb_send.Total_Flow / 10.0f), usb_send.Signal_Strength,
        usb_send.Battery_Volt);
    buffer_index += len;

    /* Write in exact 4096-byte blocks to ensure multi-sector zero-copy DMA */
    if (buffer_index >= 4096)
    {
      ff_fwrite(g_write_buffer, 1, 4096, file_pointer);
      int32_t remainder = buffer_index - 4096;
      memmove(g_write_buffer, &g_write_buffer[4096], (size_t)remainder);
      buffer_index = remainder;
    }

    eep_add += DataFrameByte;
    frameNo++;
    if (frameNo >= (4096 / DataFrameByte))
    {
      frameNo = 0;
      if (PF.FlashFull == 1)
      {
        if (preDone)
        {
          preDone = 0;
          eep_add = (uint32_t)((PF.sector + 1) * 4096);
        }
      }
    }
  }

  if (buffer_index > 0)
  {
    ff_fwrite(g_write_buffer, 1, (uint32_t)buffer_index, file_pointer);
    buffer_index = 0;
  }
  ff_fclose(file_pointer);
  FF_FS_Remove("/");
  FF_Unmount(&my_disk);
  RM_FREERTOS_PLUS_FAT_DiskDeinit(&g_rm_freertos_plus_fat0_ctrl, &my_disk);
  PF.FileNo++;
  if (PF.FileNo > 99)
  {
    PF.FileNo = 1;
  }
}

void USB_Response_Write_To_Display(void)
{
  if (g_usb_event == 1)
  {
    g_usb_event = 2;
    LCD_ASCIIString_Write(" PENDRIVE DETECTED  ", 0x50AE, 20);
    LCD_Buzzer_Start(500);
  }
  else if (g_usb_event == 3)
  {
    g_usb_event = 4;
    LCD_Icon_Switch(0x7100, 0);
    LCD_ASCIIString_Write("TRANSFER SUCCESSFUL ", 0x50AE, 20);
    LCD_Buzzer_Start(1000);
  }
  else if (g_usb_event == 5)
  {
    LCD_Icon_Switch(0x7100, 0);
    LCD_ASCIIString_Write("PENDRIVE NOT DETECT ", 0x50AE, 20);
    g_usb_event = 0;
  }
  else if (g_usb_event == 10)
  {
    g_usb_event = 0;
    LCD.F_Data_Sharing = 0;
    LCD_ASCIIString_Write(" PENDRIVE REMOVED   ", 0x50AE, 20);
  }
}

/* USB_task entry function */
void USB_Task_entry(void *pvParameters)
{
  FSP_PARAMETER_NOT_USED(pvParameters);

  /* Open the FAT driver */
  R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, USB_VBUSEN, BSP_IO_LEVEL_HIGH);
  RM_FREERTOS_PLUS_FAT_Open(&g_rm_freertos_plus_fat0_ctrl,
                            &g_rm_freertos_plus_fat0_cfg);

  while (1)
  {
    if (LCD.F_Data_Sharing == 1)
    {
      if (g_usb_event == 2)
      {
        usb_write_operation();
        g_usb_event = 3;
      }
      else
      {
        g_usb_event = 5;
      }
      LCD.F_Data_Sharing = 0;
    }

    //--------------------------------------------------------------------
    R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, LED2, (bsp_io_level_t)LED2_State);
    LED2_State ^= 1U;
    vTaskDelay(1000);
  }
}

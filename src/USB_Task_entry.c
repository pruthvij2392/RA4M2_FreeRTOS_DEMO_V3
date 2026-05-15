#include "USB_Task.h"
#include "w25qxx.h"
#include <comman.h>
#include <rs485_two.h>
#include <stdio.h>
#include <string.h>

bool LED2_State;

/* Buffer for accumulating records before writing to USB */
static volatile bool g_media_inserted = false;
static volatile uint8_t g_usb_control = false;

#define USB_CSV_FILENAME "/freeRTOS_Datalogger_File.csv"      /* Output file on pendrive     */

void usb_write_operation(void);

void free_rtos_fat_callback(rm_freertos_plus_fat_callback_args_t *p_args) {
  if (p_args->event & RM_FREERTOS_PLUS_FAT_EVENT_MEDIA_INSERTED) {
    g_media_inserted = true;
  } else if (p_args->event & RM_FREERTOS_PLUS_FAT_EVENT_MEDIA_REMOVED) {
    g_media_inserted = false;
  }
}

void usb_write_operation(void)
{
   bool preDone;
   uint16_t frameNo;
   FF_Disk_t my_disk;
   FF_FILE *file_pointer = NULL;
   static char g_sub_buffer[256];
   static char g_write_buffer[4096];
   static uint32_t buffer_index = 0, Total_Records = 0;
   static uint32_t i_eep, eep_add = 0;

   RM_FREERTOS_PLUS_FAT_DiskInit(&g_rm_freertos_plus_fat0_ctrl,&g_rm_freertos_plus_fat0_disk_cfg, &my_disk);
   FF_Mount(&my_disk, my_disk.xStatus.bPartitionNumber);
   FF_FS_Add("/", &my_disk);
   file_pointer = ff_fopen(USB_CSV_FILENAME, "w");

   /* Write Header */
   const char *header =
       "DATE,TIME,LATITUDE,LONGITUDE,RAINFALL,SIGNAL STRENGTH,BATTERY VOLT\r";

   ff_fwrite(header, 1, (uint32_t)strlen(header), file_pointer);

   eep_add = 0;
   frameNo = 0;
   preDone = 0;
   buffer_index = 0;
   Total_Records = PF.Rd_Frame_idx;
   for (i_eep = 0; i_eep < 20000; i_eep++)
   {
       if (PF.FlashFull == 1) {
         if ((eep_add == (PF.flash_Add + DataFrameByte)) && (PF.Massege_No != 1)) {
           if (PF.frame_idx != (4096 / DataFrameByte)) {
             eep_add = (uint32_t)((LastSect * 4096) + (PF.frame_idx * DataFrameByte));
             preDone = 1;
           }
         }
       }

       SPI_Flash_Read((uint8_t *)&Send, eep_add, sizeof(Send));

       int len = sprintf(g_sub_buffer,
             "%.2hu-%.2hu-%.2hu,%.2hu:%.2hu:%.2hu,%f,%f,%0.1f,%hu,%0.1f\r",
             Send.date, Send.month, Send.year,
             Send.hour, Send.minute, Send.second,
             Send.latitude,
             Send.longitude,
             (float)(Send.Total_Flow / 10.0),
             Send.Signal_Strength,
             Send.Battery_Volt
             );

       if (buffer_index + (uint32_t)len >= 4096)
       {
           ff_fwrite(g_write_buffer, 1, buffer_index, file_pointer);
           buffer_index = 0;
       }
       memcpy(&g_write_buffer[buffer_index], g_sub_buffer, (size_t)len);
       buffer_index += (uint32_t)len;

       eep_add += DataFrameByte;
       frameNo++;
       if (frameNo >= (4096 / DataFrameByte)) {frameNo = 0;
         if (PF.FlashFull == 1) {
           if (preDone) {preDone = 0; eep_add = (uint32_t)((PF.sector + 1) * 4096);
           }
         }
       }
   }

   if (buffer_index > 0){
       ff_fwrite(g_write_buffer, 1, buffer_index, file_pointer);
       buffer_index = 0;
   }
   ff_fclose(file_pointer);
   FF_FS_Remove("/");
}

/* USB_task entry function */
void USB_Task_entry(void *pvParameters) {
  FSP_PARAMETER_NOT_USED(pvParameters);

  /* Open the FAT driver */
  RM_FREERTOS_PLUS_FAT_Open(&g_rm_freertos_plus_fat0_ctrl, &g_rm_freertos_plus_fat0_cfg);

  while (1) {
    if (g_media_inserted == true) {
      g_media_inserted = false;
      RS485_2_Uart_Transmit((uint8_t *)"USB DETECT\n");
      usb_write_operation();
      RS485_2_Uart_Transmit((uint8_t *)"USB DONE\n");
    }

    //--------------------------------------------------------------------
    R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, LED2, (bsp_io_level_t)LED2_State);
    LED2_State ^= 1U;
    vTaskDelay(1000);
  }
}

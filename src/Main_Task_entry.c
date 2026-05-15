#include <Main_Task.h>
#include <comman.h>
#include <ds3231.h>
#include <dwin_lcd.h>
#include <rs485_two.h>
#include <stdio.h>
#include <string.h>
#include <w25qxx.h>

bool LED1_State;
uint8_t rtc_timer = 0;

/* New Thread entry function */
/* pvParameters contains TaskHandle_t */
void Main_Task_entry(void *pvParameters) {
  FSP_PARAMETER_NOT_USED(pvParameters);

  /* TODO: add your own code here */
  RM_VEE_FLASH_OPEN(); vTaskDelay(100);
  Set_mem_Read(); vTaskDelay(100);
  PF_mem_Read(); vTaskDelay(100);

  R_LVD_Open(&g_lvd0_ctrl, &g_lvd0_cfg);

  g_data_mutex = xSemaphoreCreateMutex();
  ds3231_init();

  RS485_2_init();
  display_init();

  if (xSemaphoreTake(g_data_mutex, portMAX_DELAY) == pdTRUE) {
    Send.date = 9;
    Send.month = 5;
    Send.year = 26;
    Send.day = 6;
    Send.hour = 16;
    Send.minute = 23;
    Send.second = 10;
    xSemaphoreGive(g_data_mutex);
  }
  ds3231_set_time(&Send);

  while (1)
  {
      if(temp.g_sqw_flag)
      {
          temp.g_sqw_flag = 0;
          R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, LED1, (bsp_io_level_t)LED1_State);
          LED1_State ^= 1U;
      }

      Display_Read();

      if (++rtc_timer >= 10)
      {
          rtc_timer = 0;
          ds3231_get_time(&Run);
          Write_RTC_To_LCD(&Run);
      }

      //-------------------------------------
      vTaskDelay(10);
  }
}



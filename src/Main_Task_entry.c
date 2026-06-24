#include <Main_Task.h>
#include <analog.h>
#include <comman.h>
#include <ds3231.h>
#include <dwin_lcd.h>
#include <rs485_one.h>
#include <rs485_two.h>
#include <simcom_iot.h>
#include <stdio.h>
#include <string.h>
#include <w25qxx.h>

bool LED1_State;
static uint8_t Task_cycle_count = 0;

/* New Thread entry function */
/* pvParameters contains TaskHandle_t */
void Main_Task_entry(void *pvParameters)
{
  FSP_PARAMETER_NOT_USED(pvParameters);

  if (g_vee_flash_mutex == NULL)
  {
    g_vee_flash_mutex = xSemaphoreCreateMutex();
  }
  if (g_global_data_mutex == NULL)
  {
    g_global_data_mutex = xSemaphoreCreateMutex();
  }

  /* TODO: add your own code here */
  RM_VEE_FLASH_OPEN();
  vTaskDelay(100);
  Set_mem_Read();
  vTaskDelay(100);
  PF_mem_Read();
  vTaskDelay(100);

  temp.SendCnt = PF.Massege_No;
  sprintf(temp.Device_ID, "%.6s", first.Device_ID);

  R_LVD_Open(&g_lvd0_ctrl, &g_lvd0_cfg);
  R_ICU_ExternalIrqOpen(&g_external_irq1_ctrl, &g_external_irq1_cfg);
  R_ICU_ExternalIrqEnable(&g_external_irq1_ctrl);

  ADC_Init();
  ds3231_init();
  display_init();

  g_spi_flash_mutex = xSemaphoreCreateMutex();

  while (1)
  {
    Display_Read();
    if (++Task_cycle_count >= 10)
    {
      Task_cycle_count = 0;
      if (temp.F_Pulse == 1)
      {
        if (g_global_data_mutex != NULL)
        {
          xSemaphoreTake(g_global_data_mutex, portMAX_DELAY);
        }
        Run.Total_Flow = (uint32_t)(PF.in_count * ((uint32_t)first.mul_factor));
        temp.F_Pulse = 0;
        if (g_global_data_mutex != NULL)
        {
          xSemaphoreGive(g_global_data_mutex);
        }
      }
      USB_Response_Write_To_Display();
      Display_Write();
    }
    ADC_Read();
    //-------------------------------------
    R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, LED1, (bsp_io_level_t)LED1_State);
    LED1_State ^= 1U;
    vTaskDelay(10);
  }
}

//===========================================================================================================================

void g_external_irq0_Callback(external_irq_callback_args_t *p_args)
{
  if (p_args->channel == 0) // irq channel 0
  {
    if (temp.F_Pulse == 0)
    {
      ++PF.in_count;
      temp.Pulse_tm = 0;
      temp.F_Pulse = 1;
    }
  }
}

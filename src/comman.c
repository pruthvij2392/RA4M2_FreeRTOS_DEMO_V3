#include "comman.h"

tempery temp = {0};
memory first = {0};
power_fail PF = {0};
Run_Send_t Run = {0};
Run_Send_t Send = {0};
SemaphoreHandle_t g_spi_flash_mutex = NULL;
SemaphoreHandle_t g_vee_flash_mutex = NULL;
SemaphoreHandle_t g_global_data_mutex = NULL;
SemaphoreHandle_t g_i2c_sem = NULL;
SemaphoreHandle_t g_i2c_mutex = NULL;
SemaphoreHandle_t g_lcd_tx_sem = NULL;
SemaphoreHandle_t g_rs485_1_tx_sem = NULL;
SemaphoreHandle_t g_rs485_2_tx_sem = NULL;
SemaphoreHandle_t g_iot_tx_sem = NULL;

static volatile bool g_write_flag = false;
volatile uint8_t g_usb_event = 0;

void Device_Reset(void)
{
  if (g_global_data_mutex != NULL)
    xSemaphoreTake(g_global_data_mutex, portMAX_DELAY);
  PF.in_count = 0;
  Run.Total_Flow = 0;
  PF.Massege_No = 1;
  PF.flash_Add = 0;
  PF.frame_idx = 0;
  PF.sector = 0;
  PF.sector_addr = 0;
  PF.Rd_Frame_idx = 0;
  temp.SendCnt = 1;
  PF.FlashFull = 0;
  PF.FileNo = 1;
  if (g_global_data_mutex != NULL)
    xSemaphoreGive(g_global_data_mutex);
}
//===========================================================================================================
void RM_VEE_FLASH_OPEN()
{
  RM_VEE_FLASH_Open(&g_vee0_ctrl, &g_vee0_cfg);
  RM_VEE_FLASH_CallbackSet(&g_vee0_ctrl, vee_callback, NULL, NULL);
}
void RM_VEE_FLASH_CLOSE() { RM_VEE_FLASH_Close(&g_vee0_ctrl); }
void vee_callback(rm_vee_callback_args_t *p_args)
{
  if ((NULL != p_args) && (RM_VEE_STATE_READY == p_args->state))
  {
    g_write_flag = true;
  }
}

void Set_mem_Write(void)
{
  if (g_vee_flash_mutex != NULL)
    xSemaphoreTake(g_vee_flash_mutex, portMAX_DELAY);
  g_write_flag = false;
  RM_VEE_FLASH_RecordWrite(&g_vee0_ctrl, 0, (uint8_t *)&first, sizeof(first));
  int16_t timeout = 2000;
  while (true != g_write_flag && timeout > 0)
  {
    vTaskDelay(1);
    timeout--;
  }
  if (g_vee_flash_mutex != NULL)
    xSemaphoreGive(g_vee_flash_mutex);
}

void Set_mem_Read(void)
{
  uint8_t *p_data = NULL;
  uint32_t length = sizeof(first);

  fsp_err_t err = RM_VEE_FLASH_RecordPtrGet(&g_vee0_ctrl, 0, (uint8_t **)&p_data, &length);
  if (FSP_SUCCESS == err && p_data != NULL)
  {
    memcpy(&first, p_data, sizeof(first));
  }

  if (first.Verify1 != 1)
  {
    memset(&first, 0, sizeof(first));
    first.Verify1 = 1;
    first.Sample_Time = 10;
    first.mul_factor = 2;
    first.SIM_MODE = 1;
    first.MQTTPort = 1883;

    first.ADC0_Offset = 0;
    first.ADC0_Gain = 1.0f;
    first.ADC0_LowRange = 1100;
    first.ADC0_HighRange = 11500;
    first.ADC0_Zero = 81;
    first.ADC0_Span = 37183;

    first.ADC1_Offset = 0;
    first.ADC1_Gain = 1.0f;
    first.ADC1_LowRange = -2000;
    first.ADC1_HighRange = 20000;
    first.ADC1_Zero = 65;
    first.ADC1_Span = 40269;

    first.ADC2_Zero = 0;
    first.ADC2_Span = 16430;

    sprintf(first.Device_ID, "MDLAI1");
    sprintf(first.MQTTServer, "broker.emqx.io");
    sprintf(first.MQTTUsername, "mqtt_swasemi");
    sprintf(first.MQTTPassword, "mqtt@Swasemi@11cr");

    Set_mem_Write();
  }
}

void PF_mem_Read(void)
{
  uint8_t *p_data = NULL;
  uint32_t length = sizeof(PF);

  fsp_err_t err = RM_VEE_FLASH_RecordPtrGet(&g_vee0_ctrl, 1, (uint8_t **)&p_data, &length);
  if (FSP_SUCCESS == err && p_data != NULL)
  {
    memcpy(&PF, p_data, sizeof(PF));
  }

  if (PF.Verify2 != 1)
  {
    memset(&PF, 0, sizeof(PF));
    PF.Verify2 = 1;
    PF.in_count = 0;
    PF.sector_addr = 0;
    PF.Massege_No = 1;
    PF.flash_Add = 0;
    PF.frame_idx = 0;
    PF.Rd_Frame_idx = 0;
    PF.sector = 0;
    PF.FileNo = 1;
    PF.FlashFull = 0;

    g_write_flag = false;
    RM_VEE_FLASH_RecordWrite(&g_vee0_ctrl, 1, (uint8_t *)&PF, sizeof(PF));
    int16_t timeout = 2000;
    while (true != g_write_flag && timeout > 0)
    {
      vTaskDelay(1);
      timeout--;
    }
  }
}

void Lvd0_Callback(lvd_callback_args_t *p_args)
{
  if (LVD_CURRENT_STATE_BELOW_THRESHOLD == p_args->current_state)
  {
    RM_VEE_FLASH_RecordWrite(&g_vee0_ctrl, 1, (uint8_t *)&PF, sizeof(PF));
  }
}

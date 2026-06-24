#include <comman.h>
#include <ds3231.h>

static volatile bool g_i2c_event_flag = false;

void ds3231_write_registers(uint8_t reg_addr, uint8_t *p_data, uint8_t length);
void ds3231_read_registers(uint8_t reg_addr, uint8_t *p_data, uint8_t length);

void RTC_WrtFromStr(uint8_t *StrTime)
{
  Send.second = (uint8_t)(((StrTime[15] - '0') * 10) + (StrTime[16] - '0'));
  Send.minute = (uint8_t)(((StrTime[12] - '0') * 10) + (StrTime[13] - '0'));
  Send.hour = (uint8_t)(((StrTime[9] - '0') * 10) + (StrTime[10] - '0'));
  Send.date = (uint8_t)(((StrTime[6] - '0') * 10) + (StrTime[7] - '0'));
  Send.month = (uint8_t)(((StrTime[3] - '0') * 10) + (StrTime[4] - '0'));
  Send.year = (uint8_t)(((StrTime[0] - '0') * 10) + (StrTime[1] - '0'));
  ds3231_set_time(&Send);
}

void g_i2c_master0_Callback(i2c_master_callback_args_t *p_args)
{
  if (I2C_MASTER_EVENT_TX_COMPLETE == p_args->event ||
      I2C_MASTER_EVENT_RX_COMPLETE == p_args->event ||
      I2C_MASTER_EVENT_ABORTED == p_args->event)
  {
    g_i2c_event_flag = true;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(g_i2c_sem, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
  }
}

void sqw_irq_callback(external_irq_callback_args_t *p_args)
{
  if (p_args->channel == 4)
  {
    if (!temp.g_sqw_flag)
    {
      temp.g_sqw_flag = 1;
    }
  }
}

void ds3231_init(void)
{
  if (g_i2c_sem == NULL)
  {
    g_i2c_sem = xSemaphoreCreateBinary();
  }
  if (g_i2c_mutex == NULL)
  {
    g_i2c_mutex = xSemaphoreCreateMutex();
  }
  R_IIC_MASTER_Open(&g_i2c_master0_ctrl, &g_i2c_master0_cfg);
  R_ICU_ExternalIrqOpen(&g_external_irq0_ctrl, &g_external_irq0_cfg);
  R_ICU_ExternalIrqEnable(&g_external_irq0_ctrl);

  R_IIC_MASTER_SlaveAddressSet(&g_i2c_master0_ctrl, 0x68,
                               I2C_MASTER_ADDR_MODE_7BIT);
  uint8_t config_reg = 0x00;
  ds3231_write_registers(0x0E, &config_reg, 1);
  ds3231_write_registers(0x0F, &config_reg, 1);
}

static uint8_t dec_to_bcd(uint8_t val)
{
  return (uint8_t)((val / 10) << 4) + (val % 10);
}

static uint8_t bcd_to_dec(uint8_t val)
{
  return (uint8_t)((val >> 4) * 10) + (val & 0x0F);
}

void ds3231_write_registers(uint8_t reg_addr, uint8_t *p_data, uint8_t length)
{

  uint8_t write_buffer[8];

  write_buffer[0] = reg_addr;
  for (uint8_t i = 0; i < length; i++)
  {
    write_buffer[i + 1] = p_data[i];
  }

  g_i2c_event_flag = false;
  R_IIC_MASTER_Write(&g_i2c_master0_ctrl, write_buffer, length + 1, false);

  xSemaphoreTake(g_i2c_sem, pdMS_TO_TICKS(10));
}

void ds3231_read_registers(uint8_t reg_addr, uint8_t *p_data, uint8_t length)
{

  /* 1. Write the register address we want to read */
  g_i2c_event_flag = false;
  R_IIC_MASTER_Write(&g_i2c_master0_ctrl, &reg_addr, 1,
                     true); // True for restart condition

  xSemaphoreTake(g_i2c_sem, pdMS_TO_TICKS(10));

  /* 2. Read from the addressed register */
  g_i2c_event_flag = false;
  R_IIC_MASTER_Read(&g_i2c_master0_ctrl, p_data, length, false);

  xSemaphoreTake(g_i2c_sem, pdMS_TO_TICKS(10));
}

void ds3231_set_time(Run_Send_t *p_data)
{
  xSemaphoreTake(g_i2c_mutex, portMAX_DELAY);
  uint8_t buffer[7];
  buffer[0] = dec_to_bcd(p_data->second);
  buffer[1] = dec_to_bcd(p_data->minute);
  buffer[2] = dec_to_bcd(p_data->hour);
  buffer[3] = dec_to_bcd(p_data->day);
  buffer[4] = dec_to_bcd(p_data->date);
  buffer[5] = dec_to_bcd(p_data->month);
  buffer[6] = dec_to_bcd(p_data->year);

  ds3231_write_registers(0x00, buffer, 7);
  xSemaphoreGive(g_i2c_mutex);
}

void ds3231_get_time(Run_Send_t *p_data)
{
  xSemaphoreTake(g_i2c_mutex, portMAX_DELAY);
  uint8_t buffer[7];
  ds3231_read_registers(0x00, buffer, 7);

  p_data->second = bcd_to_dec(buffer[0] & 0x7F);
  p_data->minute = bcd_to_dec(buffer[1]);
  p_data->hour = bcd_to_dec(buffer[2] & 0x3F);
  p_data->day = bcd_to_dec(buffer[3]);
  p_data->date = bcd_to_dec(buffer[4]);
  p_data->month = bcd_to_dec(buffer[5] & 0x1F);
  p_data->year = bcd_to_dec(buffer[6]);
  xSemaphoreGive(g_i2c_mutex);
}

#include <comman.h>
#include <ds3231.h>
#include <dwin_lcd.h>
#include <rs485_two.h>
#include <simcom_iot.h>
#include <string.h>

static volatile bool g_rs485_2_tx_complete = true;
RS485_TWO_t PC = {0};

void RS485_TWO_RESPONSE_FUNC(char *SendResponse);

void RS485_TWO_RX_FUNC(void)
{
  if (strncmp((char *)PC.Rx_Buff, first.Device_ID, 6) == 0)
  {
    if (strncmp((char *)&PC.Rx_Buff[6], "/GET_READING", 12) == 0)
    {
      sprintf((char *)PC.Tx_Buff,
              "{\"Device_ID\":\"%.6s\","
              "\"config\":\"%hu\","
              "\"network\":\"%hu\","
              "\"date\":\"%hu/%hu/%hu\","
              "\"time\":\"%hu:%hu:%hu\","
              "\"latitude\":\"%f\","
              "\"longitude\":\"%f\","
              "\"wspeed\":\"%0.2f\","
              "\"wsdir\":\"%u\","
              "\"temperature\":\"%0.1f\","
              "\"humidity\":\"%0.1f\","
              "\"pressure\":\"%0.1f\","
              "\"solar_radiation\":\"%u\","
              "\"rain\":\"%0.1f\","
              "\"signal_strength\":\"%hu\","
              "\"voltage\":\"%0.1f\""
              "}",
              first.Device_ID, LCD.F_Config, GSM.NW_Status, Run.date, Run.month,
              Run.year, Run.hour, Run.minute, Run.second, Run.latitude,
              Run.longitude, Run.Wind_Speed, Run.Wind_Dir, Run.Temperature,
              Run.Humidity, Run.Pressure, Run.SolarRadiation,
              (float)((float)Run.Total_Flow / 10.0f), Run.Signal_Strength,
              Run.Battery_Volt);
      RS485_2_Uart_Transmit(PC.Tx_Buff);
    }
    else if (strncmp((char *)&PC.Rx_Buff[6], "/GET_CONFIG", 11) == 0)
    {
      sprintf((char *)PC.Tx_Buff,
              "{\"Device_ID\":\"%.6s\","
              "\"sim_mode\":\"%hu\","
              "\"sampling_time\":\"%u\","
              "\"broker_IP\":\"%s\","
              "\"broker_Port\":\"%u\","
              "\"broker_Username\":\"%s\","
              "\"broker_Pass\":\"%s\","
              "\"resolution\":\"%u\""
              "}",
              first.Device_ID, first.SIM_MODE, first.Sample_Time,
              first.MQTTServer, first.MQTTPort, first.MQTTUsername,
              first.MQTTPassword, first.mul_factor);
      RS485_2_Uart_Transmit(PC.Tx_Buff);
      LCD.F_Config = 0;
    }
    else if (strncmp((char *)&PC.Rx_Buff[6], "/DEVICE_RST", 11) == 0)
    {
      Device_Reset();
      RS485_TWO_RESPONSE_FUNC("SUCCESSFUL");
    }
    else if (strncmp((char *)&PC.Rx_Buff[6], "/SET_TIME", 9) == 0)
    {
      PC.Rx_Buff[33] = '\0';
      RTC_WrtFromStr(&PC.Rx_Buff[16]);
      RS485_TWO_RESPONSE_FUNC("SUCCESSFUL");
    }
    else if (strstr((char *)&PC.Rx_Buff[6], "/SET_CONFIG") != 0)
    {
      uint8_t status = ProcessSETDATAFrame(PC.Rx_Buff);
      if (status > 0)
      {
        RS485_TWO_RESPONSE_FUNC("ERROR");
      }
      else
      {
        Set_mem_Write();
        RS485_TWO_RESPONSE_FUNC("SUCCESSFUL");
      }
    }
  }
  memset(PC.Rx_Buff, 0, sizeof(PC.Rx_Buff));
}

void RS485_TWO_RESPONSE_FUNC(char *SendResponse)
{
  sprintf((char *)PC.Tx_Buff,
          "{\"Device_ID\":\"%.6s\","
          "\"Status\":\"%s\""
          "}",
          first.Device_ID, SendResponse);
  RS485_2_Uart_Transmit(PC.Tx_Buff);
}

//========================================================================================================================

void RS485_2_init(void)
{
  if (g_rs485_2_tx_sem == NULL)
  {
    g_rs485_2_tx_sem = xSemaphoreCreateBinary();
  }
  R_SCI_UART_Open(&RS485_2_SCI4_ctrl, &RS485_2_SCI4_cfg);
}

void RS485_2_SCI4_Callback(uart_callback_args_t *p_args)
{
  if (UART_EVENT_TX_COMPLETE == p_args->event)
  {
    g_rs485_2_tx_complete = true;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(g_rs485_2_tx_sem, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
  }
  else if (UART_EVENT_RX_CHAR == p_args->event)
  {
    PC.Rx_Buff[PC.Rd_Cnt++] = (uint8_t)(p_args->data);
    if (PC.Rd_Cnt >= 512)
    {
      PC.Rd_Cnt = 0;
    }
    if ((p_args->data) == '\n' || (p_args->data) == '}')
    {
      PC.Rd_Cnt = 0;
      if (!PC.F_Rx_Done)
      {
        PC.F_Rx_Done = 1;
      }
    }
  }
}

void RS485_2_Uart_Transmit(uint8_t *p_msg)
{
  if (!p_msg)
    return;
  uint32_t msg_len = (uint32_t)strlen((char *)p_msg);
  if (msg_len == 0)
    return;

  g_rs485_2_tx_complete = false;
  R_SCI_UART_Write(&RS485_2_SCI4_ctrl, p_msg, msg_len);
  xSemaphoreTake(g_rs485_2_tx_sem, pdMS_TO_TICKS(2000));
}

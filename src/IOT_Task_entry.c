#include <IOT_Task.h>
#include <comman.h>
#include <ds3231.h>
#include <rs485_one.h>
#include <rs485_two.h>
#include <simcom_iot.h>
#include <w25qxx.h>

static volatile bool LED3_State = false;
void One_Sec_Callback(void);

void IOT_Task_entry(void *pvParameters)
{
  FSP_PARAMETER_NOT_USED(pvParameters);
  IOT_Init();
  IOT_ON();
  RS485_1_init();
  RS485_2_init();
  Sens.Mode = 1;
  // RS485_2_Uart_Transmit((uint8_t *)"SWASEMI PVT.LTD | MDL_Version : 1.0.0 |
  // Date : 08/06/26\n");

  while (1)
  {
    if (temp.g_sqw_flag)
    {
      temp.g_sqw_flag = 0;
      One_Sec_Callback();
    }
    Modbus_Send();
    if (Sens.ReceiveDone)
    {
      Modbus_Data_Rx();
      Sens.ReceiveDone = 0;
    }
    if (PC.F_Rx_Done)
    {
      RS485_TWO_RX_FUNC();
      PC.F_Rx_Done = 0;
    }

    GSM_TO_MQTT_FUNC();
    MQTT_CMD_RECIEVED_FUN();
    ProcessGNRMCFrame();
    GPS_ON();
    //-----------------------------------------------------
    R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, LED3, (bsp_io_level_t)LED3_State);
    LED3_State ^= 1U;
    vTaskDelay(10);
  }
}

void One_Sec_Callback(void)
{
  ds3231_get_time(&Run);
  //----------------------------------------------
  ++GSM.Sample_TM_CNT;
  if (GSM.Sample_TM_CNT >= first.Sample_Time)
  {

    GSM.Sample_TM_CNT = 0;
    if (g_global_data_mutex != NULL)
    {
      xSemaphoreTake(g_global_data_mutex, portMAX_DELAY);
    }
    Send = Run;
    Run.Total_Flow = 0;
    FRAME_WRITE_TO_ExFLASH();
    if (g_global_data_mutex != NULL)
    {
      xSemaphoreGive(g_global_data_mutex);
    }
    GSM.F_Send_Sample = 1;
    temp.F_Power_On = 1;
  }

  if (GSM.MODE == 44)
  {
    if (GSM.M_SendConfig == 1 || GSM.M_SendConfig == 10)
    {
      if (GSM.M_SendConfig == 1)
      {
        GSM.M_SendConfig = 3;
      }
      else if (GSM.M_SendConfig == 10)
      {
        GSM.M_SendConfig = 12;
      }
      GSM.F_ResponseCheck = 0;
      GSM.MODE = 22;
    }
    else if (GSM.F_Server_Change == 2)
    { // Broker chnage request
      GSM.F_Server_Change = 3;
      GSM.MODE = 34;
    }
    else if (GSM.F_Client_Change == 1)
    { // Topic change request
      GSM.F_Client_Change = 2;
      sprintf(temp.Device_ID, "%.6s", first.Device_ID);
      GSM.MODE = 34;
    }
    else if (GSM.F_Send_Sample == 1)
    { // Send reading over cloud
      GSM.F_Send_Sample = 0;
      GSM.MODE = 22;
    }
    else
    { // wait to check signal strength
      GSM.MODE = 41;
    }
  }

  if (Sens.Mode == 2)
  {
    Sens.Mode = 3;
  }
  else if (Sens.Mode == 4)
  {
    Sens.Mode = 5;
  }
  else if (Sens.Mode == 6)
  {
    Sens.Mode = 7;
  }
  else if (Sens.Mode == 8)
  {
    if (Run.Total_Flow > 0)
      Sens.Mode = 9; // manual rainfall rst sens only
    else
      Sens.Mode = 1;
  }
  else if (Sens.Mode == 10)
  {
    Sens.Mode = 1;
  }
}

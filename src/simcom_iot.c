#include "FreeRTOS.h"
#include "bsp_api.h"
#include "hal_data.h"
#include "semphr.h"
#include "task.h"
#include <comman.h>
#include <ds3231.h>
#include <dwin_lcd.h>
#include <rs485_two.h>
#include <simcom_iot.h>
#include <w25qxx.h>

struct A7672S GSM = {0};
struct A7672S_GPS GPS = {0};
static volatile bool g_gsm_tx_complete = true;
static Run_Send_t iot_send = {0};
static bool LED3_State = false;

void IOT_Reset(void);
void IOT_UART_WRITE(uint8_t *gsm_msg);
void GSMResponse_Error_Handler(void);
void Wait_For_GSMResponse(void);
void GSMResponseCollect(char *CheckBuff, uint16_t CheckTm);
void IOT_NW_Check(void);
void READING_FRAME();
void CONFIG_FRAME();
void RESPONSE_FRAME();
void GPS_DATAConversion(char *GpsStr, uint8_t CalLen, uint8_t CalOpr);
void GPS_OFF(void);

void READING_FRAME()
{
  sprintf((char *)GSM.MQTTFrame,
          "{\"topic\":\"%.6s\","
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
          first.Device_ID, iot_send.date, iot_send.month, iot_send.year,
          iot_send.hour, iot_send.minute, iot_send.second, iot_send.latitude,
          iot_send.longitude, iot_send.Wind_Speed, iot_send.Wind_Dir,
          iot_send.Temperature, iot_send.Humidity, iot_send.Pressure,
          iot_send.SolarRadiation, (float)((float)iot_send.Total_Flow / 10.0f),
          iot_send.Signal_Strength, iot_send.Battery_Volt);
  GSM.MQTTFrameLen = (uint16_t)strlen((char *)GSM.MQTTFrame);
}

void CONFIG_FRAME()
{
  sprintf((char *)GSM.MQTTFrame,
          "{\"Device_ID\":\"%.6s\","
          "\"sim_mode\":\"%hu\","
          "\"sampling_time\":\"%u\","
          "\"broker_IP\":\"%s\","
          "\"broker_Port\":\"%u\","
          "\"broker_Username\":\"%s\","
          "\"broker_Pass\":\"%s\","
          "\"resolution\":\"%hu\""
          "}",
          first.Device_ID, first.SIM_MODE, first.Sample_Time, first.MQTTServer,
          first.MQTTPort, first.MQTTUsername, first.MQTTPassword,
          first.mul_factor);
  GSM.MQTTFrameLen = (uint16_t)strlen((char *)GSM.MQTTFrame);
}

void RESPONSE_FRAME()
{
  sprintf((char *)GSM.MQTTFrame,
          "{\"Device_ID\":\"%.6s\","
          "\"Status\":\"SUCCESSFUL\""
          "}",
          first.Device_ID);
  GSM.MQTTFrameLen = (uint16_t)strlen((char *)GSM.MQTTFrame);
}

uint8_t ProcessSETDATAFrame(uint8_t *SetBuff)
{
  char Hold_Buff[512];
  uint16_t msg_len = 0, Byte_Cnt = 0, Comma = 0;
  char *SetBuff_ptr = (char *)SetBuff;
  msg_len = ((uint16_t)(strlen(SetBuff_ptr)));

  for (uint16_t sd = 0; sd < msg_len; sd++)
  {
    Hold_Buff[Byte_Cnt] = (char)SetBuff[sd];
    Byte_Cnt++;
    if (SetBuff[sd] == ',')
    {
      Hold_Buff[Byte_Cnt - 1] = '\0';
      Comma++;

      switch (Comma)
      {
      case 2: // SIM MODE
        if (Hold_Buff[0] != '\0')
        {
          GPS_DATAConversion(Hold_Buff, (uint8_t)(Byte_Cnt - 1), 3);
        }
        // else{return 1;}
        break;

      case 3: // Sampling Time
        if (Hold_Buff[0] != '\0')
        {
          GPS_DATAConversion(Hold_Buff, (uint8_t)(Byte_Cnt - 1), 4);
          if (first.Sample_Time < 1)
          {
            first.Sample_Time = 1;
          }
          LCD_ValueWrite(0x5010, (float)first.Sample_Time, V_uint16_t);
          if (first.Sample_Time < 1)
          {
            return 2;
          }
        }
        else
        {
          return 2;
        }
        break;

      case 4: // NW Connect
        if (Hold_Buff[0] != '\0')
        {
          GPS_DATAConversion(Hold_Buff, (uint8_t)(Byte_Cnt - 1), 7);
        }
        break;

      case 5: // mqtt-IP
        if (Hold_Buff[0] != '\0')
        {
          if (GSM.M_BrokerChange == 1)
          {
            sprintf(first.MQTTServer, "%s", Hold_Buff);
            LCD_ASCIIString_Write(first.MQTTServer, 0x5030, 40);
          }
        }
        else
        {
          return 3;
        }
        break;

      case 6: // mqtt-PORT
        if (Hold_Buff[0] != '\0')
        {
          if (GSM.M_BrokerChange == 1)
          {
            GPS_DATAConversion(Hold_Buff, (uint8_t)(Byte_Cnt - 1), 5);
            LCD_ValueWrite(0x50AC, (float)first.MQTTPort, V_uint16_t);
          }
        }
        else
        {
          return 4;
        }
        break;

      case 7: // mqtt username
        if (Hold_Buff[0] != '\0')
        {
          if (GSM.M_BrokerChange == 1)
          {
            sprintf(first.MQTTUsername, "%s", Hold_Buff);
            LCD_ASCIIString_Write(first.MQTTUsername, 0x5059, 40);
          }
        }
        else
        {
          return 5;
        }
        break;

      case 8: // mqtt pass
        if (Hold_Buff[0] != '\0')
        {
          if (GSM.M_BrokerChange == 1)
          {
            sprintf(first.MQTTPassword, "%s", Hold_Buff);
            LCD_ASCIIString_Write(first.MQTTPassword, 0x5082, 40);
            GSM.F_Server_Change = 2;
            // LCD_Icon_Switch(0x7110, 1); // Server Connect icon Loading
            GSM.NW_Status = 2;
            GSM.M_BrokerChange = 0;
          }
        }
        else
        {
          return 6;
        }
        break;

      case 9: // Resolution
        if (Hold_Buff[0] != '\0')
        {
          GPS_DATAConversion(Hold_Buff, (uint8_t)(Byte_Cnt - 1), 6);
        }
        sd = msg_len;
        break;

      default:
        break;
      }
      Byte_Cnt = 0;
    }
  }

  return 0;
}

void GPS_DATAConversion(char *GpsStr, uint8_t CalLen, uint8_t CalOpr)
{
  uint8_t dot = CalLen; // default: no dot
  uint32_t pre = 0;     // digits before '.'
  uint32_t frac = 0;    // digits after '.'
  uint32_t dd = 0, mm = 0;
  uint32_t scale = 1; // 10^frac_len

  for (uint8_t i = 0; i < CalLen; i++)
  {
    char c = GpsStr[i];
    if (c == '.')
    {
      dot = i;
      break;
    }
    pre = pre * 10u + (uint32_t)(c - '0');
  }

  // fractional part (if any)
  if (dot < CalLen)
  {
    for (uint8_t i = (dot + 1); i < CalLen; i++)
    {
      char c = GpsStr[i];
      if (c < '0' || c > '9')
        break;
      frac = frac * 10u + (uint32_t)(c - '0');
      scale *= 10u;
    }
  }

  switch (CalOpr)
  {
  case 1: // Latitude
    dd = pre / 100;
    mm = pre % 100;
    Run.latitude = (float)((float)frac / (float)scale);
    Run.latitude += (float)mm;
    Run.latitude /= (float)60.0;
    Run.latitude += (float)dd;
    break;

  case 2: // Longitude
    dd = pre / 100;
    mm = pre % 100;
    Run.longitude = (float)((float)frac / (float)scale);
    Run.longitude += (float)mm;
    Run.longitude /= (float)60.0;
    Run.longitude += (float)dd;
    break;

  case 3:                        // SIM MODE
    if ((unsigned char)pre == 1) // Single SIM MODE
    {
      LCD_Icon_Switch(0x7304, 0x0001);
      first.SIM_MODE = 1;
    }
    else if ((unsigned char)pre == 2) // DUAL SIM MODE
    {
      LCD_Icon_Switch(0x7304, 0x0002);
      first.SIM_MODE = 2;
    }
    break;

  case 4: // Sampling Time
    first.Sample_Time = (uint16_t)pre;
    break;

  case 5: // Port
    if ((uint16_t)pre != first.MQTTPort)
    {
      first.MQTTPort = (uint16_t)pre;
    }
    break;

  case 6:                        // Resolution
    if ((unsigned char)pre == 1) // 0.1 mul factor
    {
      LCD_Icon_Switch(0x7300, 0x0001);
      first.mul_factor = 1;
    }
    else if ((unsigned char)pre == 2) // 0.2 mul factor
    {
      LCD_Icon_Switch(0x7300, 0x0002);
      first.mul_factor = 2;
    }
    else if ((unsigned char)pre == 5) // 0.5 mul factor
    {
      LCD_Icon_Switch(0x7300, 0x0003);
      first.mul_factor = 5;
    }
    break;

  case 7: // NW Connect
    GSM.M_BrokerChange = (unsigned char)pre;
    break;
  }
}

void GSM_TO_MQTT_FUNC(void)
{
  switch (GSM.MODE)
  {
  case 0: // NW Checking
    IOT_NW_Check();
    break;
  case 2: // ECCO OFF CMD
    IOT_UART_WRITE((uint8_t *)"ATE0\r\n");
    GSMResponseCollect("ATE0\r\r\nOK\r\n", 50);
    break;
  case 3:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      if (strncmp((char *)GSM.Rd_Buff, "\r\nOK\r\n", 6) == 0)
      {
        GSM.MODE = 4;
      }
      else
      {
        GSMResponse_Error_Handler();
      }
    }
    break;

  case 4: // SIM MODE CHECK CMD
    IOT_UART_WRITE((uint8_t *)"AT+SWITCHSIM?\r\n");
    GSMResponseCollect("\r\n+SWITCHSIM: 1\r\n\r\nOK\r\n", 50);
    break;
  case 5:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      if (strncmp((char *)GSM.Rd_Buff, "\r\n+SWITCHSIM: 0\r\n\r\nOK\r\n", 23) ==
          0)
      {
        GSM.SimNo = 0;
        if (GSM.SimSwitch)
        {
          if (first.SIM_MODE == 1)
          {
            GSM.MODE = 0;
          } // Single SIM MODE
          else
          {
            GSM.MODE = 71;
          } // Dual SIM MODE
        }
        else
        {
          GSM.MODE = 7;
        }
      }
      else
      {
        GSMResponse_Error_Handler();
      }
    }
    break;
  case 6:
    GSM.SimNo = 1;
    if (GSM.SimSwitch)
    {
      GSM.MODE = 71;
    }
    else
    {
      GSM.MODE = 7;
    }
    break;

  case 7: // DATE & TIME UPDATE CMD
    IOT_UART_WRITE((uint8_t *)"AT+CTZU=1\r\n");
    GSMResponseCollect("\r\nOK\r\n", 100);
    break;
  case 8:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 9;
    }
    break;

  case 9: // DATE & TIME GET CMD
    IOT_UART_WRITE((uint8_t *)"AT+CCLK?\r\n");
    GSMResponseCollect("\r\n+CCLK: ", 200);
    break;
  case 10:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 12;
    }
    break;
  case 11:
    GSM.Rd_Buff[27] = '\0';
    RTC_WrtFromStr(&GSM.Rd_Buff[10]);
    GSM.MODE = 12;
    break;

  case 12: // MQTT START CMD
    GSM.F_NW = 1;
    IOT_UART_WRITE((uint8_t *)"AT+CMQTTSTART\r\n");
    GSMResponseCollect("\r\nOK\r\n\r\n+CMQTTSTART: 0\r\n", 50);
    break;
  case 13:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSMResponse_Error_Handler();
    }
    break;

  case 14: // MQTT CLIENT CMD
    sprintf((char *)GSM.Wr_Buff, "AT+CMQTTACCQ=0,\"%.6s\",0\r\n",
            temp.Device_ID);
    IOT_UART_WRITE(GSM.Wr_Buff);
    GSMResponseCollect("\r\nOK\r\n", 50);
    break;
  case 15:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 38;
    } // If Error Then Go To MQTT Stop
    break;

  case 16: // MQTT CONNECT TO BROKER CMD
    GSM.NW_Status = 2;
    sprintf((char *)GSM.Wr_Buff,
            "AT+CMQTTCONNECT=0,\"tcp://%s:%u\",90,1,\"%s\",\"%s\"\r\n",
            first.MQTTServer, first.MQTTPort, first.MQTTUsername,
            first.MQTTPassword);
    IOT_UART_WRITE(GSM.Wr_Buff);
    GSMResponseCollect("\r\nOK\r\n\r\n+CMQTTCONNECT: 0,0\r\n", 9050);
    break;
  case 17:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 36;
    } // If Error Then Go To Client Release
    break;

  case 18: // MQTT SUBSCRIBE PYLOAD CMD
    GSM.NW_Status = 1;
    IOT_UART_WRITE((uint8_t *)"AT+CMQTTSUB=0,15,0\r\n");
    GSMResponseCollect("\r\n>", 50);
    break;
  case 19:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 34;
    } // If Error Then Go To MQTT Disconnect
    break;

  case 20: // MQTT TOPIC SUBSCRIBE CMD
    sprintf((char *)GSM.Wr_Buff, "/%.6s/Command", temp.Device_ID);
    IOT_UART_WRITE(GSM.Wr_Buff);
    GSMResponseCollect("\r\nOK\r\n\r\n+CMQTTSUB: 0,0\r\n", 100);
    break;
  case 21:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 34;
    } // If Error Then Go To MQTT Disconnect
    break;

  case 22: // SUBSCRIBE TOPIC PAYLOAD CMD
    if (GSM.F_Server_Change == 3)
    {
      GSM.F_Server_Change = 0;
      LCD_Icon_Switch(0x7110, 2);
      GSM.MODE = 44;
    }
    else if (GSM.F_Client_Change == 2)
    {
      GSM.F_Client_Change = 0;
      GSM.MODE = 44;
    }
    else
    {
      if (GSM.M_SendConfig == 3 || GSM.M_SendConfig == 12)
      {
        IOT_UART_WRITE((uint8_t *)"AT+CMQTTTOPIC=0,14\r\n");
      } // Config Topic Payload
      else
      {
        IOT_UART_WRITE((uint8_t *)"AT+CMQTTTOPIC=0,8\r\n");
      } // Reading Topic Payload
      GSMResponseCollect("\r\n>", 50);
    }
    break;
  case 23:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 34;
    } // If Error Then Go To MQTT Disconnect
    break;

  case 24: // SUBSCRIBE TOPIC NAME
    if (GSM.M_SendConfig == 3 || GSM.M_SendConfig == 12)
    {
      sprintf((char *)GSM.Wr_Buff, "/%.6s/Config", temp.Device_ID);
    } // Config Topic Name
    else
    {
      sprintf((char *)GSM.Wr_Buff, "/%.6s/", temp.Device_ID);
    } // Reading Topic Name
    IOT_UART_WRITE(GSM.Wr_Buff);
    GSMResponseCollect("\r\nOK\r\n", 50);
    break;
  case 25:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 34;
    } // If Error Then Go To MQTT Disconnect
    break;

  case 26: // DATA TRANSFER CMD TO MQTT
    if (GSM.M_SendConfig == 3)
    {
      CONFIG_FRAME();
    }
    else if (GSM.M_SendConfig == 12)
    {
      RESPONSE_FRAME();
    }
    else
    {
      if (temp.SendCnt < (PF.Massege_No - 1))
      {
        uint32_t HeadAdd = temp.SendCnt * DataFrameByte;
        SPI_Flash_Read((uint8_t *)&iot_send, HeadAdd, sizeof(iot_send));
      }
      else
      {
        iot_send = Send;
      }
      READING_FRAME();
    }

    sprintf((char *)GSM.Wr_Buff, "AT+CMQTTPAYLOAD=0,%d\r\n", GSM.MQTTFrameLen);
    IOT_UART_WRITE(GSM.Wr_Buff);
    GSMResponseCollect("\r\n>", 50);
    break;
  case 27:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 34;
    } // If Error Then Go To MQTT Disconnect
    break;
  //----------------------------------
  case 28:
    IOT_UART_WRITE(GSM.MQTTFrame);
    GSMResponseCollect("\r\nOK\r\n", 50);
    break;
  case 29:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 34;
    } // If Error Then Go To MQTT Disconnect
    break;
  //----------------------------------
  case 30: // MQTT FINAL PUBLISH DATA
    IOT_UART_WRITE((uint8_t *)"AT+CMQTTPUB=0,0,60\r\n");
    GSMResponseCollect("\r\nOK\r\n\r\n+CMQTTPUB: 0,0\r\n", 6050);
    break;
  case 31:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSM.MODE = 34;
    } // If Error Then Go To MQTT Disconnect
    break;
  case 32:
    if (GSM.M_SendConfig == 0)
    {
      if (temp.F_Power_On)
      {
        temp.SendCnt++;
      }
    }
    if (GSM.M_SendConfig == 3 || GSM.M_SendConfig == 12)
    {
      if (GSM.F_SendResponse)
      {
        GSM.F_SendResponse = 0;
        GSM.M_SendConfig = 10;
      }
      else
      {
        GSM.M_SendConfig = 0;
      }
    }
    if (temp.SendCnt < (PF.Massege_No - 1))
    {
      GSM.F_ResponseCheck = 0;
      GSM.SimSwitch = 0;
      if (GSM.M_SendConfig == 1)
      {
        GSM.M_SendConfig = 3;
      }
      else if (GSM.M_SendConfig == 10)
      {
        GSM.M_SendConfig = 12;
      }
      GSM.MODE = 22;
    }
    else
    {
      GSM.MODE = 41;
    } // Publish Completed
    break;

  // Disconnect from MQTT
  case 34:
    GSM.NW_Status = 0;
    IOT_UART_WRITE((uint8_t *)"AT+CMQTTDISC=0,60\r\n");
    GSMResponseCollect("\r\nOK\r\n\r\n+CMQTTDISC: 0,0\r\n", 6050);
    break;
  case 35:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSMResponse_Error_Handler();
    }
    break;
    //----------------------------------
  case 36:
    GSM.NW_Status = 0;
    IOT_UART_WRITE((uint8_t *)"AT+CMQTTREL=0\r\n");
    GSMResponseCollect("\r\nOK\r\n", 50);
    break;
  case 37:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSMResponse_Error_Handler();
    }
    break;
    //----------------------------------
  case 38:
    GSM.NW_Status = 0;
    IOT_UART_WRITE((uint8_t *)"AT+CMQTTSTOP\r\n");
    GSMResponseCollect("\r\nOK\r\n\r\n+CMQTTSTOP: 0\r\n", 50);
    break;
  case 39:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      GSMResponse_Error_Handler();
    }
    break;
  case 40:
    ++GSM.Time_count;
    if (GSM.Time_count >= 150)
    {
      GSM.Time_count = 0;
      if (GSM.SimSwitch)
      {
        GSM.MODE = 71;
      }
      else
      {
        GSM.MODE = 12;
      }
    }
    break;

  case 41:
    IOT_UART_WRITE((uint8_t *)"AT+CSQ\r\n");
    GSMResponseCollect("\r\n+CSQ: ", 50);
    break;
  case 42:
    Wait_For_GSMResponse();
    if (GSM.F_ResponseCheck == 3)
    {
      Run.Signal_Strength = 0;
      GSM.MODE = 43;
    }
    break;
  case 43:
    if (GSM.F_ResponseCheck == 2) // Response OK
    {
      if (GSM.Rd_Buff[9] == ',')
      {
        GSM.Signal_Val = (uint8_t)(GSM.Rd_Buff[8] - '0');
      }
      else
      {
        GSM.Signal_Val =
            (uint8_t)(((GSM.Rd_Buff[8] - '0') * 10) + (GSM.Rd_Buff[9] - '0'));
      }
      if (GSM.Signal_Val <= 10 || GSM.Signal_Val == 99)
      {
        if (first.SIM_MODE == 2)
        {
          GSM.SimSwitch = 1;
          GSM.MODE = 71;
        }
        if (GSM.Signal_Val == 99)
        {
          GSM.Signal_Val = 0;
        }
      }
      Run.Signal_Strength = (uint8_t)((GSM.Signal_Val * 100) / 31);
    }
    if (!GSM.SimSwitch)
    {
      GSM.MODE = 44;
    }
    break;

  case 71: // SIM SWITCH CMD
    if (GSM.SimNo)
    {
      IOT_UART_WRITE((uint8_t *)"AT+SWITCHSIM=0\r\n");
      GSM.SimNo = 0;
    }
    else
    {
      IOT_UART_WRITE((uint8_t *)"AT+SWITCHSIM=1\r\n");
      GSM.SimNo = 1;
    }
    GSM.SimSwitch = 0;
    GSM.F_NW = 0;
    GSM.f_pb = 1;
    GSM.MODE = 0;
    break;

  default:
    break;
  }
}

void GSMResponse_Error_Handler(void)
{
  GSM.Error_cnt++;
  if (GSM.Error_cnt >= 2)
  {
    IOT_Reset();
  }
  else
  {
    GSM.MODE--;
  }
}

void Wait_For_GSMResponse(void)
{
  if (strncmp((char *)GSM.Rd_Buff, (char *)GSM.RdCheckBuff,
              (unsigned int)GSM.RdCheckLen) == 0)
  {
    GSM.Time_count = 0;
    GSM.F_ResponseCheck = 2;
    GSM.MODE++;
  }

  ++GSM.Time_count;
  if (GSM.Time_count >= GSM.ResponseCheckTM)
  {
    GSM.Time_count = 0;
    GSM.F_ResponseCheck = 3;
  }
}

void GSMResponseCollect(char *CheckBuff, uint16_t CheckTm)
{
  GSM.ResponseCheckTM = CheckTm;
  GSM.RdCheckLen = (uint16_t)sprintf((char *)GSM.RdCheckBuff, "%s", CheckBuff);
  GSM.Time_count = 0;
  GSM.F_ResponseCheck = 1;
}

void IOT_NW_Check(void)
{
  if (GSM.f_cgev && GSM.f_pb)
  {
    GSM.f_cgev = GSM.f_pb = 0;
    GSM.Time_count = 0;
    GSM.SimSwitch = 0;
    GSM.MODE = 2;
  }
  else
  {
    ++GSM.Time_count;
    if (GSM.Time_count >= 12000)
    {
      GSM.Time_count = 0;
      GSM.SimSwitch = 1;
      GSM.MODE = 2;
    }
  }
}

void GSM_Callback_SCI0(uart_callback_args_t *p_args)
{
  if (UART_EVENT_TX_COMPLETE == p_args->event)
  {
    g_gsm_tx_complete = true;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(g_iot_tx_sem, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
  }
  else if (UART_EVENT_RX_CHAR == p_args->event)
  {
    GSM.Rd_Buff[GSM.Rd_Cnt++] = (unsigned char)p_args->data;
    GSM.Rd_Buff2[GSM.Rd_Cnt2++] = (unsigned char)p_args->data;
    if (GSM.Rd_Cnt >= 512)
    {
      GSM.Rd_Cnt = 0;
    }
    if (GSM.Rd_Cnt2 >= 512)
    {
      GSM.Rd_Cnt2 = 0;
    }

    if ((p_args->data) == '$')
    {
      GSM.Rd_Cnt2 = 0;
      GSM.F_NewFrame = 1;
    }

    if (((p_args->data) == ',') && (GSM.F_NewFrame))
    {
      uint8_t startChar = GSM.Rd_Buff2[0];

      if (startChar == 'S')
      {
        if (strncmp((char *)GSM.Rd_Buff2, "SETCONFIG", 9) == 0)
        {
          GSM.Identifier = 1;
        }
        else if (strncmp((char *)GSM.Rd_Buff2, "SETTIME", 7) == 0)
        {
          GSM.Identifier = 2;
        }
      }
      else if (startChar == 'D')
      {
        if (strncmp((char *)GSM.Rd_Buff2, "DLRST", 5) == 0)
        {
          GSM.Identifier = 3;
        }
      }
      else if (startChar == 'G')
      {
        if (strncmp((char *)GSM.Rd_Buff2, "GETCONFIG", 9) == 0)
        {
          GSM.Identifier = 0;
          if (GSM.M_SendConfig == 0)
          {
            GSM.M_SendConfig = 1;
          }
        }
      }
      else
      {
        GSM.Identifier = 0;
      }
      GSM.F_NewFrame = 0;
    }

    if (((p_args->data) == '\n') &&
        (GSM.Identifier == 1 || GSM.Identifier == 2))
    {
      GSM.Rd_Buff2[GSM.Rd_Cnt2] = '\0';
      memcpy(GSM.CMD_Buff, GSM.Rd_Buff2, GSM.Rd_Cnt2 + 1);

      if (GSM.M_CMDFrmCheck == 0)
      {
        if (GSM.Identifier == 1)
        {
          GSM.M_CMDFrmCheck = 1;
        }
        else if (GSM.Identifier == 2)
        {
          GSM.M_CMDFrmCheck = 2;
        }
      }
      GSM.Identifier = 0;
    }

    if (GSM.MODE == 0)
    {
      if ((p_args->data) == '\n')
      {
        if (GSM.Rd_Buff[0] == '+' || GSM.Rd_Buff[0] == 'P')
        {
          if (strncmp((char *)GSM.Rd_Buff, "+CGEV: EPS PDN ACT 1", 20) == 0)
          {
            GSM.f_cgev = 1;
          }
          else if (strncmp((char *)GSM.Rd_Buff, "PB DONE", 7) == 0)
          {
            GSM.f_pb = 1;
          }
        }
        GSM.Rd_Cnt = 0;
      }
    }
  }
}

void g_uart9_gps_callback(uart_callback_args_t *p_args)
{
  if (UART_EVENT_RX_CHAR == p_args->event)
  {
    GPS.Rx_buff[GPS.Rx_len++] = (unsigned char)p_args->data;
    if (GPS.Rx_len >= 100)
    {
      GPS.Rx_len = 0;
    }
    if ((p_args->data) == '$')
    {
      GPS.Rx_len = 0;
      GPS.F_NewFrame = 1;
    }

    if ((((p_args->data) == ',') && (GPS.F_NewFrame)))
    {
      if (strncmp((char *)GPS.Rx_buff, "GNRMC", 5) == 0)
      {
        GPS.Identifier = 1;
      }
      else
      {
        GPS.Identifier = 0;
      }
      GPS.F_NewFrame = 0;
    }

    if (((p_args->data) == '\n') && (GPS.Identifier == 1))
    {
      if (GPS.F_GNRMCFrmCheck == 0 && GPS.Identifier == 1)
      {
        GPS.Rx_buff[GPS.Rx_len] = '\0';
        GPS.GNRMC_len = (uint16_t)sprintf((char *)GPS.GNRMC_Buff, "%s",
                                          (char *)GPS.Rx_buff);
        GPS.RMCByte_Cnt = 0;
        GPS.RMCComma = 1;
        GPS.F_GNRMCFrmCheck = 1;
      }
      GPS.Identifier = 0;
    }
    R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, LED3, (bsp_io_level_t)LED3_State);
    LED3_State ^= 1U;
  }
}

void ProcessGNRMCFrame()
{
  if (GPS.F_GNRMCFrmCheck == 1)
  {
    GPS.RMCByte_Cnt = 0;
    for (uint8_t rmc = 6; rmc < GPS.GNRMC_len; rmc++)
    {
      if (GPS.RMCComma >= 7)
      {
        break;
      }
      GPS.RMCHold_Buff[GPS.RMCByte_Cnt] = (char)GPS.GNRMC_Buff[rmc];
      GPS.RMCByte_Cnt++;
      if (GPS.GNRMC_Buff[rmc] == ',')
      {
        GPS.RMCHold_Buff[GPS.RMCByte_Cnt - 1] = '\0';
        GPS.RMCComma++;
        switch (GPS.RMCComma)
        {
        case 4:
          if (GPS.RMCHold_Buff[0] != '\0')
          {
            GPS_DATAConversion(GPS.RMCHold_Buff, (uint8_t)(GPS.RMCByte_Cnt - 1),
                               1);
          }
          else
          {
            Run.latitude = 0.0f;
          }
          break;

        case 5:
          Run.NSIndi = GPS.RMCHold_Buff[0];
          if (Run.NSIndi == 'S')
          {
            Run.latitude *= -1.0f;
          }
          break;

        case 6:
          if (GPS.RMCHold_Buff[0] != '\0')
          {
            GPS_DATAConversion(GPS.RMCHold_Buff, (uint8_t)(GPS.RMCByte_Cnt - 1),
                               2);
          }
          else
          {
            Run.longitude = 0.0f;
          }
          break;

        case 7:
          Run.EWIndi = GPS.RMCHold_Buff[0];
          if (Run.EWIndi == 'W')
          {
            Run.longitude *= -1.0f;
          }
          break;

        default:
          break;
        }
        GPS.RMCByte_Cnt = 0;
      }
    }
    GPS.F_GNRMCFrmCheck = 0;
  }
}

void MQTT_CMD_RECIEVED_FUN(void)
{
  uint8_t status = 0;

  if (GSM.M_CMDFrmCheck == 1)
  {
    status = ProcessSETDATAFrame(GSM.CMD_Buff);
    if (status > 0)
    {
    }
    else
    {
      Set_mem_Write();
      if (GSM.M_SendConfig == 0)
      {
        GSM.M_SendConfig = 1;
      }
    }
    GSM.M_CMDFrmCheck = 0;
  }
  else if (GSM.M_CMDFrmCheck == 2)
  {
    RTC_WrtFromStr(&GSM.CMD_Buff[8]);
    GSM.M_CMDFrmCheck = 0;
    if (GSM.M_SendConfig == 0)
    {
      GSM.M_SendConfig = 10;
    }
    else if (GSM.M_SendConfig > 0 && GSM.M_SendConfig < 4)
    {
      GSM.F_SendResponse = 1;
    }
  }
  if (GSM.Identifier == 3)
  {
    GSM.Identifier = 0;
    Device_Reset();
    if (GSM.M_SendConfig == 0)
    {
      GSM.M_SendConfig = 10;
    }
    else if (GSM.M_SendConfig > 0 && GSM.M_SendConfig < 4)
    {
      GSM.F_SendResponse = 1;
    }
  }
}

void IOT_Init(void)
{
  if (g_iot_tx_sem == NULL)
  {
    g_iot_tx_sem = xSemaphoreCreateBinary();
  }
  R_SCI_UART_Open(&g_uart0_iot_ctrl, &g_uart0_iot_cfg);
}

void IOT_ON(void)
{
  R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, IOT_RST, BSP_IO_LEVEL_LOW);
  R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, GPS_PWR, BSP_IO_LEVEL_HIGH); // GPS_PWR_OFF
  R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, GSM_PWR, BSP_IO_LEVEL_HIGH);
  vTaskDelay(50);
  R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, GSM_PWR, BSP_IO_LEVEL_LOW);
  GSM.GPS_PWR_ON = 1;
}

void IOT_Reset(void)
{
  GPS_OFF();
  R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, IOT_RST, BSP_IO_LEVEL_HIGH);
  vTaskDelay(2000);
  R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, IOT_RST, BSP_IO_LEVEL_LOW);
  GSM.F_NW = 0;
  GSM.Rd_Cnt = 0;
  GSM.MODE = 0;
  GSM.Time_count = 0;
  GSM.Error_cnt = 0;
  GSM.F_Error = 0;
}

void GPS_ON(void)
{
  if (GSM.GPS_PWR_ON == 1)
  {
    ++GSM.gsm_pwr_cnt;
    if (GSM.gsm_pwr_cnt >= 1000)
    {
      GSM.gsm_pwr_cnt = 0;
      R_SCI_UART_Open(&g_uart9_gps_ctrl, &g_uart9_gps_cfg);
      R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, GPS_PWR,
                        BSP_IO_LEVEL_LOW); // GPS_PWR_ON
      GSM.GPS_PWR_ON = 0;
    }
  }
}

void GPS_OFF(void)
{
  GSM.GPS_PWR_ON = 0;
  R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, GPS_PWR,
                    BSP_IO_LEVEL_HIGH); // GPS_PWR_OFF
  R_SCI_UART_Close(&g_uart9_gps_ctrl);
}

void IOT_UART_WRITE(uint8_t *gsm_msg)
{
  uint32_t gsm_msg_len = 0;
  if (!gsm_msg)
    return;
  char *gsm_ptr = (char *)gsm_msg;
  gsm_msg_len = ((uint32_t)(strlen(gsm_ptr)));
  if (gsm_msg_len == 0)
    return;
  memset(GSM.Rd_Buff, 0, sizeof(GSM.Rd_Buff));
  GSM.Rd_Cnt = 0;

  g_gsm_tx_complete = false;
  R_SCI_UART_Write(&g_uart0_iot_ctrl, gsm_msg, gsm_msg_len);
  xSemaphoreTake(g_iot_tx_sem, pdMS_TO_TICKS(2000));
  GSM.MODE++;
}

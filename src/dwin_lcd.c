#include "dwin_lcd.h"
#include <ds3231.h>
#include <simcom_iot.h>
#include <stdio.h>
#include <string.h>

struct DWINLCD LCD = {0};
static Run_Send_t LCD_RTC_Time;
static volatile bool g_lcd_tx_complete = true;

void LCD_ASCIIString_Read(uint8_t BRead, char *AsciStringRead);
void LCD_Page_Switch(uint8_t Page_No);
void display_uart_write(uint8_t *distr, uint16_t dislen);
void display_Callback(uart_callback_args_t *p_args);
void Write_RTC_To_LCD(Run_Send_t *p_data);

void Display_Write()
{
  if (LCD.F_TxStart)
  {
    LCD_ValueWrite(0x5500, Run.Wind_Speed, V_float);
    LCD_ValueWrite(0x5504, (float)Run.Wind_Dir, V_uint16_t);
    LCD_ValueWrite(0x5508, Run.Temperature, V_float);
    LCD_ValueWrite(0x550C, Run.Humidity, V_float);
    LCD_ValueWrite(0x5510, Run.Pressure, V_float);
    LCD_ValueWrite(0x5514, Run.SolarRadiation, V_uint16_t);
    LCD_ValueWrite(0x5518, (float)((float)Run.Total_Flow / 10.0f), V_float);

    //---------------ADC COUNT VALUE--------------------------------
    if (temp.f_cal == 1)
    {
      LCD_ValueWrite(0x5700, (float)temp.ADC2_Count, V_uint16_t);
    }

    //---------------write NW Connection----------------------------
    LCD_ValueWrite(0x7000, (float)GSM.F_NW, V_uint8_t);

    if (GSM.NW_Status == 0)
    {
      LCD_Icon_Switch(0x7001, 0);
    }
    else if (GSM.NW_Status == 1)
    {
      LCD_Icon_Switch(0x7001, 1);
    }
    else if (GSM.NW_Status == 2)
    {
      if (!LCD.f_mqtt_nw)
      {
        LCD.f_mqtt_nw = 1;
        LCD_Icon_Switch(0x7001, 2);
      }
      else
      {
        LCD.f_mqtt_nw = 0;
        LCD_Icon_Switch(0x7001, 3);
      }
    }
    //---------------Battery Volt Dislpay---------------------------
    if (temp.Volt_Percentage <= 25)
    {
      LCD_ValueWrite(0x7500, 0, V_uint8_t);
    }
    else if (temp.Volt_Percentage <= 50)
    {
      LCD_ValueWrite(0x7500, 1, V_uint8_t);
    }
    else if (temp.Volt_Percentage <= 75)
    {
      LCD_ValueWrite(0x7500, 2, V_uint8_t);
    }
    else
    {
      LCD_ValueWrite(0x7500, 3, V_uint8_t);
    }
    //---------------RTC VALUE--------------------------------------
    Write_RTC_To_LCD(&Run);
  }
}

void Display_Read()
{
  uint16_t lcd_VarAdd = 0;
  uint16_t rd_val = 0;
  if (LCD.Rd_Len > 0 && LCD.Rd_Cnt >= LCD.Rd_Len)
  {
    lcd_VarAdd = ((uint16_t)LCD.Rd_Buff[4] << 8) | ((uint16_t)LCD.Rd_Buff[5]);
    switch (lcd_VarAdd)
    {
    case 0x5000:
      LCD.Password =
          ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      if (LCD.Password == 1234)
      {
        LCD_Page_Switch(2);
        LCD.F_TxStart = true;
      }
      break;
    case 0x5020: // Device ID Receive
      if (LCD.Rd_Buff[13] == 0xff && GSM.F_Client_Change == 0)
      {
        memset(first.Device_ID, 0, sizeof(first.Device_ID));
        LCD_ASCIIString_Read(6, first.Device_ID);
        Set_mem_Write();
        GSM.F_Client_Change = 1;
      }
      else
      {
        LCD_ASCIIString_Write("------", 0x5020, 6);
      }
      break;

    case 0x5100: // Setting Password
      rd_val = ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      switch (rd_val)
      {
      case 1111:
        LCD_Page_Switch(12);
        break;   // Setting MENU Page
      case 2222: // Device ID Page
        LCD_Page_Switch(5);
        LCD_ASCIIString_Write(first.Device_ID, 0x5020, 6);
        break;
      case 321: // ADC CAL Page
        LCD_Page_Switch(13);
        LCD_Icon_Switch(0x7400, 0);
        temp.f_cal = 1;
        break;
      case 3333: // IP-Address Page
        LCD_Page_Switch(14);
        LCD_ASCIIString_Write(first.MQTTServer, 0x5030, 40);
        LCD_ASCIIString_Write(first.MQTTUsername, 0x5059, 40);
        LCD_ASCIIString_Write("**********", 0x5082, 40);
        LCD_ValueWrite(0x50AC, (float)first.MQTTPort, V_uint16_t);
        LCD_Icon_Switch(0x7110, (GSM.NW_Status == 2) ? 1 : 0);
        break;
      case 5555: // Simcard MODE
        LCD_Page_Switch(17);
        LCD_Icon_Switch(0x7304, (first.SIM_MODE == 1) ? 1 : 2);
        break;
      }
      break;

    case 0x2000: // Menu change Receive
      LCD.Menu_Selec = LCD.Rd_Buff[8];
      switch (LCD.Menu_Selec)
      {
      case 1: // Resolution Page
        if (first.mul_factor == 1)
          LCD_Icon_Switch(0x7300, 0x0001);
        else if (first.mul_factor == 2)
          LCD_Icon_Switch(0x7300, 0x0002);
        else if (first.mul_factor == 5)
          LCD_Icon_Switch(0x7300, 0x0003);
        break;
      case 2: // Sampling_Time_Page
        LCD_ValueWrite(0x5010, (float)first.Sample_Time, V_uint16_t);
        break;
      case 4: // Device_Reset_Page
        LCD_Icon_Switch(0x7200, 0x0000);
        break;
      case 5: // Data_Sharing_Page
        LCD_Icon_Switch(0x7100, 0x0000);
        if (g_usb_event == 0)
          LCD_ASCIIString_Write("                    ", 0x50AE, 20);
        break;
      }
      break;

    case 0x6100: // Resolution Receive
      rd_val = ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      if (first.mul_factor != rd_val)
      {
        if (rd_val == 1)
        {
          LCD_Icon_Switch(0x7300, 0x0001);
          first.mul_factor = 1;
        }
        else if (rd_val == 2)
        {
          LCD_Icon_Switch(0x7300, 0x0002);
          first.mul_factor = 2;
        }
        else if (rd_val == 3)
        {
          LCD_Icon_Switch(0x7300, 0x0003);
          first.mul_factor = 5;
        }
        Set_mem_Write();
        LCD.F_Config = 1;
        if (GSM.M_SendConfig == 0)
        {
          GSM.M_SendConfig = 1;
        }
      }
      break;

    case 0x5010: // Sampling Time Receive
      rd_val = ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      if (first.Sample_Time != rd_val)
      {
        first.Sample_Time = rd_val;
        if (first.Sample_Time < 1)
        {
          first.Sample_Time = 1;
          LCD_ValueWrite(0x5010, (float)first.Sample_Time, V_uint16_t);
        }
        Set_mem_Write();
        LCD.F_Config = 1;
        if (GSM.M_SendConfig == 0)
        {
          GSM.M_SendConfig = 1;
        }
      }
      break;

    case 0x6000: // Device RST Receive
      rd_val = ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      if (rd_val == 0x0004)
      {
        Device_Reset();
        LCD_Icon_Switch(0x7200, 0x0001);
      }
      break;

    case 0x6400: // Data Sharing Receive
      rd_val = ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      if (rd_val == 0x0005 && LCD.F_Data_Sharing == 0)
      {
        LCD_Icon_Switch(0x7100, 1);
        LCD_ASCIIString_Write("                    ", 0x50AE, 20);
        LCD.F_Data_Sharing = 1;
      }
      break;

    // RTC Section
    case 0x1000:
      LCD_RTC_Time.date = LCD.Rd_Buff[8];
      break;
    case 0x1100:
      LCD_RTC_Time.month = LCD.Rd_Buff[8];
      break;
    case 0x1200:
      LCD_RTC_Time.year = LCD.Rd_Buff[8];
      break;
    case 0x1300:
      LCD_RTC_Time.day = LCD.Rd_Buff[8];
      break;
    case 0x1400:
      LCD_RTC_Time.hour = LCD.Rd_Buff[8];
      break;
    case 0x1500:
      LCD_RTC_Time.minute = LCD.Rd_Buff[8];
      break;
    case 0x1600:
      LCD_RTC_Time.second = LCD.Rd_Buff[8];
      break;

    case 0x1700: // D&T Set Receive
      rd_val = ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      if (rd_val == 0x0006)
      {
        ds3231_set_time(&LCD_RTC_Time);
      }
      break;

    case 0x1800: // ADC CAL Set Receive
      if (LCD.Rd_Buff[8] == 1)
      {
        first.ADC2_Span = temp.ADC2_Count;
        LCD_Icon_Switch(0x7400, 1);
        Set_mem_Write();
      }
      break;

    case 0x1900: // ADC CAL back
      // if (LCD.Rd_Buff[8] == 1) { temp.f_cal = 0; }
      break;

    case 0x5030: // MQTTs Broker Receive
      memset(first.MQTTServer, 0, sizeof(first.MQTTServer));
      LCD_ASCIIString_Read(40, first.MQTTServer);
      Set_mem_Write();
      GSM.F_Server_Change = 1;
      break;

    case 0x5059: // MQTTs Username Receive
      memset(first.MQTTUsername, 0, sizeof(first.MQTTUsername));
      LCD_ASCIIString_Read(40, first.MQTTUsername);
      Set_mem_Write();
      GSM.F_Server_Change = 1;
      break;

    case 0x5082: // MQTTs Password Receive
      memset(first.MQTTPassword, 0, sizeof(first.MQTTPassword));
      LCD_ASCIIString_Read(40, first.MQTTPassword);
      Set_mem_Write();
      GSM.F_Server_Change = 1;
      break;

    case 0x50AC: // MQTTs Port Receive
      first.MQTTPort =
          ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      Set_mem_Write();
      GSM.F_Server_Change = 1;
      break;

    case 0x7510: // Server Change Receive
      if (LCD.Rd_Buff[8] == 1 && GSM.F_Server_Change == 1)
      {
        GSM.F_Server_Change = 2;
        GSM.NW_Status = 2;
        LCD.F_Config = 1;
        if (GSM.M_SendConfig == 0)
        {
          GSM.M_SendConfig = 1;
        }
        LCD_Icon_Switch(0x7110, 1);
      }
      break;

    case 0x1930: // SIMCARD MODE
      if (LCD.Rd_Buff[8] == 1)
      {
        LCD_Icon_Switch(0x7304, 0x0001);
        first.SIM_MODE = 1;
      }
      else if (LCD.Rd_Buff[8] == 2)
      {
        LCD_Icon_Switch(0x7304, 0x0002);
        first.SIM_MODE = 2;
      }
      Set_mem_Write();
      LCD.F_Config = 1;
      if (GSM.M_SendConfig == 0)
      {
        GSM.M_SendConfig = 1;
      }
      break;
    }
    LCD.Rd_Cnt = 0;
    LCD.Rd_Len = 0;
    memset(LCD.Rd_Buff, 0, sizeof(LCD.Rd_Buff));
  }
}

void display_init()
{
  if (g_lcd_tx_sem == NULL)
  {
    g_lcd_tx_sem = xSemaphoreCreateBinary();
  }
  memset(&LCD, 0, sizeof(LCD));
  R_SCI_UART_Open(&display_SCI2_ctrl, &display_SCI2_cfg);
}

void display_Callback(uart_callback_args_t *p_args)
{
  if (UART_EVENT_TX_COMPLETE == p_args->event)
  {
    g_lcd_tx_complete = true;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(g_lcd_tx_sem, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
  }
  else if (UART_EVENT_RX_CHAR == p_args->event)
  {
    uint8_t byte = (uint8_t)p_args->data;
    LCD.Rd_Buff[LCD.Rd_Cnt] = byte;

    if (LCD.Rd_Cnt == 0 && byte != 0x5A)
      return;
    if (LCD.Rd_Cnt == 1 && byte != 0xA5)
    {
      LCD.Rd_Cnt = 0;
      return;
    }

    LCD.Rd_Cnt++;
    if (LCD.Rd_Cnt == 3)
    {
      LCD.Rd_Len = (uint8_t)(byte + 3);
    }

    if (LCD.Rd_Cnt >= 64)
      LCD.Rd_Cnt = 0;
  }
}

void LCD_ValueWrite(uint16_t ValAdd, float WrValue, Var var_type)
{
  LCD.Wr_Buff[0] = 0x5A;
  LCD.Wr_Buff[1] = 0xA5;
  LCD.Wr_Buff[3] = 0x82;
  LCD.Wr_Buff[4] = (uint8_t)(ValAdd >> 8);
  LCD.Wr_Buff[5] = (uint8_t)ValAdd;

  if (var_type == V_uint32_t || var_type == V_int32_t || var_type == V_float)
  {
    LCD.Wr_Buff[2] = 0x07;
    uint32_t u32;
    if (var_type == V_float)
    {
      union
      {
        float f;
        uint32_t u;
      } conv;
      conv.f = WrValue;
      u32 = conv.u;
    }
    else
    {
      u32 = (uint32_t)WrValue;
    }
    LCD.Wr_Buff[6] = (uint8_t)(u32 >> 24);
    LCD.Wr_Buff[7] = (uint8_t)(u32 >> 16);
    LCD.Wr_Buff[8] = (uint8_t)(u32 >> 8);
    LCD.Wr_Buff[9] = (uint8_t)u32;
    display_uart_write(LCD.Wr_Buff, 10);
  }
  else
  {
    LCD.Wr_Buff[2] = 0x05;
    uint16_t u16 = (uint16_t)WrValue;
    LCD.Wr_Buff[6] = (uint8_t)(u16 >> 8);
    LCD.Wr_Buff[7] = (uint8_t)u16;
    display_uart_write(LCD.Wr_Buff, 8);
  }
}

void LCD_ASCIIString_Write(char *AsciString, uint16_t StringAdd,
                           uint8_t TextLen)
{

  LCD.Wr_Buff[0] = 0x5A;
  LCD.Wr_Buff[1] = 0xA5;
  LCD.Wr_Buff[2] = (uint8_t)(TextLen + 3);
  LCD.Wr_Buff[3] = 0x82;
  LCD.Wr_Buff[4] = (uint8_t)(StringAdd >> 8);
  LCD.Wr_Buff[5] = (uint8_t)StringAdd;
  uint8_t i = 0;
  while (AsciString[i] != '\0' && i < TextLen)
  {
    LCD.Wr_Buff[6 + i] = (uint8_t)AsciString[i];
    i++;
  }
  while (i < TextLen)
  {
    LCD.Wr_Buff[6 + i] = 0x20;
    i++;
  }
  display_uart_write(LCD.Wr_Buff, (uint16_t)(TextLen + 6));
}

void LCD_ASCIIString_Read(uint8_t BRead, char *AsciStringRead)
{
  uint8_t i;
  for (i = 0; i < BRead; i++)
  {
    uint8_t data = LCD.Rd_Buff[i + 7];
    if (data == 0xFF || data == 0x00)
      break;
    AsciStringRead[i] = (char)data;
  }
  AsciStringRead[i] = '\0';
}

void LCD_Page_Switch(uint8_t Page_No)
{
  LCD.Wr_Buff[0] = 0x5A;
  LCD.Wr_Buff[1] = 0xA5;
  LCD.Wr_Buff[2] = 0x07;
  LCD.Wr_Buff[3] = 0x82;
  LCD.Wr_Buff[4] = 0x00;
  LCD.Wr_Buff[5] = 0x84;
  LCD.Wr_Buff[6] = 0x5A;
  LCD.Wr_Buff[7] = 0x01;
  LCD.Wr_Buff[8] = 0x00;
  LCD.Wr_Buff[9] = Page_No;
  display_uart_write(LCD.Wr_Buff, 10);
}

void LCD_Icon_Switch(uint16_t Icon_Add, uint16_t Icon_Val)
{
  LCD.Wr_Buff[0] = 0x5A;
  LCD.Wr_Buff[1] = 0xA5;
  LCD.Wr_Buff[2] = 0x05;
  LCD.Wr_Buff[3] = 0x82;
  LCD.Wr_Buff[4] = (uint8_t)(Icon_Add >> 8);
  LCD.Wr_Buff[5] = (uint8_t)Icon_Add;
  LCD.Wr_Buff[6] = (uint8_t)(Icon_Val >> 8);
  LCD.Wr_Buff[7] = (uint8_t)Icon_Val;
  display_uart_write(LCD.Wr_Buff, 8);
}

void Write_RTC_To_LCD(Run_Send_t *p_data)
{
  LCD.Wr_Buff[0] = 0x5A;
  LCD.Wr_Buff[1] = 0xA5;
  LCD.Wr_Buff[2] = 0x0B;
  LCD.Wr_Buff[3] = 0x82;
  LCD.Wr_Buff[4] = 0x00;
  LCD.Wr_Buff[5] = 0x10;
  LCD.Wr_Buff[6] = p_data->year;
  LCD.Wr_Buff[7] = p_data->month;
  LCD.Wr_Buff[8] = p_data->date;
  LCD.Wr_Buff[9] = p_data->day;
  LCD.Wr_Buff[10] = p_data->hour;
  LCD.Wr_Buff[11] = p_data->minute;
  LCD.Wr_Buff[12] = p_data->second;
  LCD.Wr_Buff[13] = 0x00;
  display_uart_write(LCD.Wr_Buff, 14);
}

void LCD_Buzzer_Start(uint16_t BuzzOnTm)
{
  BuzzOnTm = BuzzOnTm / 8; // if on time is 500ms, then send 500ms/8ms.
  LCD.Wr_Buff[0] = 0x5A;
  LCD.Wr_Buff[1] = 0xA5;
  LCD.Wr_Buff[2] = 0x05;
  LCD.Wr_Buff[3] = 0x82;
  LCD.Wr_Buff[4] = 0x00;
  LCD.Wr_Buff[5] = 0xA0;
  LCD.Wr_Buff[6] = (uint8_t)((BuzzOnTm >> 8) & 0xff);
  LCD.Wr_Buff[7] = (uint8_t)(BuzzOnTm & 0xff);
  display_uart_write(LCD.Wr_Buff, 8);
}

void display_uart_write(uint8_t *distr, uint16_t dislen)
{
  g_lcd_tx_complete = false;
  R_SCI_UART_Write(&display_SCI2_ctrl, distr, dislen);
  xSemaphoreTake(g_lcd_tx_sem, pdMS_TO_TICKS(2000));
}

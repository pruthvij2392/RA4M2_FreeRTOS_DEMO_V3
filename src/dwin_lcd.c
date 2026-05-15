#include "dwin_lcd.h"
#include <ds3231.h>
#include <stdio.h>
#include <string.h>


struct DWINLCD LCD = {0};
static volatile bool g_lcd_tx_complete = true;

void Display_Read() {
  uint16_t lcd_VarAdd = 0;
  if (LCD.Rd_Len > 0 && LCD.Rd_Cnt >= LCD.Rd_Len) {
    lcd_VarAdd = ((uint16_t)LCD.Rd_Buff[4] << 8) | ((uint16_t)LCD.Rd_Buff[5]);
    switch (lcd_VarAdd) {
    case 0x5000:
      LCD.Password =
          ((uint16_t)LCD.Rd_Buff[7] << 8) | ((uint16_t)LCD.Rd_Buff[8]);
      if (LCD.Password == 1234) {
        LCD_Page_Switch(2);
      }
      break;
    }
    LCD.Rd_Cnt = 0;
    LCD.Rd_Len = 0;
    memset(LCD.Rd_Buff, 0, sizeof(LCD.Rd_Buff));
  }
}

void display_init() {
  memset(&LCD, 0, sizeof(LCD));
  R_SCI_UART_Open(&display_SCI2_ctrl, &display_SCI2_cfg);
}

void display_Callback(uart_callback_args_t *p_args) {
  if (UART_EVENT_RX_CHAR == p_args->event) {
    uint8_t byte = (uint8_t)p_args->data;
    LCD.Rd_Buff[LCD.Rd_Cnt] = byte;

    if (LCD.Rd_Cnt == 0 && byte != 0x5A)
      return;
    if (LCD.Rd_Cnt == 1 && byte != 0xA5) {
      LCD.Rd_Cnt = 0;
      return;
    }

    LCD.Rd_Cnt++;
    if (LCD.Rd_Cnt == 3) {
      LCD.Rd_Len = (uint8_t)(byte + 3);
    }

    if (LCD.Rd_Cnt >= 64)
      LCD.Rd_Cnt = 0;
  } else if (UART_EVENT_TX_COMPLETE == p_args->event) {
    g_lcd_tx_complete = true;
  }
}

void LCD_ValueWrite(uint16_t ValAdd, float WrValue, Var var_type) {
  LCD.Wr_Buff[0] = 0x5A;
  LCD.Wr_Buff[1] = 0xA5;
  LCD.Wr_Buff[3] = 0x82;
  LCD.Wr_Buff[4] = (uint8_t)(ValAdd >> 8);
  LCD.Wr_Buff[5] = (uint8_t)ValAdd;

  if (var_type == V_uint32_t || var_type == V_int32_t || var_type == V_float) {
    LCD.Wr_Buff[2] = 0x07;
    uint32_t u32;
    if (var_type == V_float) {
      union {
        float f;
        uint32_t u;
      } conv;
      conv.f = WrValue;
      u32 = conv.u;
    } else {
      u32 = (uint32_t)WrValue;
    }
    LCD.Wr_Buff[6] = (uint8_t)(u32 >> 24);
    LCD.Wr_Buff[7] = (uint8_t)(u32 >> 16);
    LCD.Wr_Buff[8] = (uint8_t)(u32 >> 8);
    LCD.Wr_Buff[9] = (uint8_t)u32;
    display_uart_write(LCD.Wr_Buff, 10);
  } else {
    LCD.Wr_Buff[2] = 0x05;
    uint16_t u16 = (uint16_t)WrValue;
    LCD.Wr_Buff[6] = (uint8_t)(u16 >> 8);
    LCD.Wr_Buff[7] = (uint8_t)u16;
    display_uart_write(LCD.Wr_Buff, 8);
  }
}

void LCD_ASCIIString_Write(char *AsciString, uint16_t StringAdd,
                           uint8_t TextLen) {
  if (TextLen > 57)
    TextLen = 57;
  LCD.Wr_Buff[0] = 0x5A;
  LCD.Wr_Buff[1] = 0xA5;
  LCD.Wr_Buff[2] = (uint8_t)(TextLen + 3);
  LCD.Wr_Buff[3] = 0x82;
  LCD.Wr_Buff[4] = (uint8_t)(StringAdd >> 8);
  LCD.Wr_Buff[5] = (uint8_t)StringAdd;
  uint8_t i = 0;
  while (AsciString[i] != '\0' && i < TextLen) {
    LCD.Wr_Buff[6 + i] = (uint8_t)AsciString[i];
    i++;
  }
  while (i < TextLen) {
    LCD.Wr_Buff[6 + i] = 0x20;
    i++;
  }
  display_uart_write(LCD.Wr_Buff, (uint16_t)(TextLen + 6));
}

void LCD_ASCIIString_Read(uint8_t BRead, char *AsciStringRead) {
  uint8_t i;
  for (i = 0; i < BRead; i++) {
    uint8_t data = LCD.Rd_Buff[i + 7];
    if (data == 0xFF || data == 0x00)
      break;
    AsciStringRead[i] = (char)data;
  }
  AsciStringRead[i] = '\0';
}

void LCD_Page_Switch(uint8_t Page_No) {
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

void LCD_Icon_Switch(uint16_t Icon_Add, uint16_t Icon_Val) {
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

void Write_RTC_To_LCD(Run_Send_t *p_data) {
  if (xSemaphoreTake(g_data_mutex, portMAX_DELAY) == pdTRUE) {
    LCD.Wr_Buff[0]  = 0x5A;
    LCD.Wr_Buff[1]  = 0xA5;
    LCD.Wr_Buff[2]  = 0x0B;
    LCD.Wr_Buff[3]  = 0x82;
    LCD.Wr_Buff[4]  = 0x00;
    LCD.Wr_Buff[5]  = 0x10;
    LCD.Wr_Buff[6]  = p_data->year;
    LCD.Wr_Buff[7]  = p_data->month;
    LCD.Wr_Buff[8]  = p_data->date;
    LCD.Wr_Buff[9]  = p_data->day;
    LCD.Wr_Buff[10] = p_data->hour;
    LCD.Wr_Buff[11] = p_data->minute;
    LCD.Wr_Buff[12] = p_data->second;
    LCD.Wr_Buff[13] = 0x00;
    xSemaphoreGive(g_data_mutex);
  }
  display_uart_write(LCD.Wr_Buff, 14);
}

void display_uart_write(uint8_t *distr, uint16_t dislen){
    int timeout = 1500;
    g_lcd_tx_complete = false;
    R_SCI_UART_Write(&display_SCI2_ctrl, distr, dislen);
    while (g_lcd_tx_complete == false && timeout > 0){
        vTaskDelay(1);
        timeout--;
    }
}

#include "FreeRTOS.h"
#include "bsp_api.h"
#include "hal_data.h"
#include "semphr.h"
#include "task.h"
#include <comman.h>
#include <ds3231.h>
#include <stdbool.h>
#include <stdint.h>

#ifndef DWIN_LCD_H_
#define DWIN_LCD_H_

extern struct DWINLCD
{
  int Wr_Len;
  uint16_t Password, Time_count;
  uint8_t Wr_Buff[64], F_Wr_Value, Rd_Buff[64], Rd_Cnt, Rd_Len;
  uint8_t Resolution, F_Data_Sharing, Menu_Selec;
  bool F_Config;
  bool f_mqtt_nw;
  bool F_TxStart;

} LCD;

void Display_Write();
void Display_Read();
void display_init();
void LCD_Icon_Switch(uint16_t Icon_Add, uint16_t Icon_Val);
void LCD_Buzzer_Start(uint16_t BuzzOnTm);
void LCD_ASCIIString_Write(char *AsciString, uint16_t StringAdd,
                           uint8_t TextLen);
void LCD_ValueWrite(uint16_t ValAdd, float WrValue, Var var_type);

#endif /* DWIN_LCD_H_ */

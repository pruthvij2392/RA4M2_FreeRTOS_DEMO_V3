#include <stdbool.h>
#include <stdint.h>
#include <comman.h>
#include <ds3231.h>
#include "bsp_api.h"
#include "hal_data.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#ifndef DWIN_LCD_H_
#define DWIN_LCD_H_

extern struct DWINLCD
{
    uint8_t Wr_Buff[64],F_Wr_Value,Rd_Buff[64],Rd_Cnt,Rd_Len;
    uint8_t Resolution,F_Data_Sharing,Menu_Selec;
    uint16_t Password,Time_count;
    int Wr_Len;

}LCD;

void Display_Read();
void display_init();
void LCD_ValueWrite(uint16_t ValAdd, float WrValue, Var var_type);
void LCD_ASCIIString_Write(char *AsciString, uint16_t StringAdd, uint8_t TextLen);
void LCD_ASCIIString_Read(uint8_t BRead, char *AsciStringRead);
void LCD_Page_Switch(uint8_t Page_No);
void LCD_Icon_Switch(uint16_t Icon_Add, uint16_t Icon_Val);
void display_uart_write(uint8_t *distr, uint16_t dislen);
void Write_RTC_To_LCD(Run_Send_t *p_data);
void display_Callback(uart_callback_args_t *p_args);

#endif /* DWIN_LCD_H_ */

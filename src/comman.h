/*
 * comman.h — Shared definitions for RA4M2 FreeRTOS Demo
 *
 * IMPORTANT: Include guard MUST come first, before any #includes,
 * otherwise the includes execute on every translation unit inclusion.
 */
#ifndef COMMAN_H_
#define COMMAN_H_

#include "FreeRTOS.h"
#include "bsp_api.h"
#include "hal_data.h"
#include "semphr.h"
#include "task.h"
#include <stdbool.h>
#include <stdint.h>

extern TaskHandle_t Main_Task;
extern TaskHandle_t IOT_Task;
extern TaskHandle_t USB_Task;

extern volatile uint8_t g_usb_event;

typedef enum
{
  V_uint8_t,
  V_int8_t,
  V_uint16_t,
  V_int16_t,
  V_uint32_t,
  V_int32_t,
  V_float
} Var;

typedef struct
{
  float BV_VAL;
  uint32_t SendCnt;
  int32_t ADC0_Value, ADC1_Value, AD_Cal0, AD_Cal1, AD_Cal2;
  int32_t ADC_Raw0, ADC_Raw1, ADC_Raw2, AD_AVG0, AD_AVG1, AD_AVG2;
  uint16_t g_sqw_flag;
  uint16_t Pulse_tm;
  uint16_t g_adc_raw_data[3], ADC_NO, ADC0_Count, ADC1_Count, ADC2_Count;
  uint8_t f_cal;
  uint8_t iAvg, jVal;
  int8_t Volt_Percentage;
  char Device_ID[7];
  bool F_Power_On;
  bool F_Pulse;

} tempery;

typedef struct
{
  float ADC0_Gain, ADC1_Gain;
  int32_t ADC0_LowRange, ADC0_HighRange, ADC1_LowRange, ADC1_HighRange;
  int32_t ADC0_Offset, ADC1_Offset;
  uint16_t Sample_Time;
  uint16_t ADC0_Zero, ADC0_Span, ADC1_Zero, ADC1_Span, ADC2_Zero, ADC2_Span;
  uint16_t MQTTPort;
  uint8_t Verify1;
  uint8_t SIM_MODE;
  uint8_t mul_factor;
  char Device_ID[7];
  char MQTTServer[41];
  char MQTTUsername[41];
  char MQTTPassword[41];

} memory;

typedef struct
{
  uint32_t in_count;
  uint32_t sector_addr;
  uint32_t flash_Add;
  uint32_t Rd_Frame_idx;
  uint32_t Massege_No;
  uint16_t frame_idx;
  uint16_t sector;
  uint8_t Verify2;
  uint8_t FlashFull;
  uint8_t FileNo;
} power_fail;

typedef struct
{
  float latitude;          // 4byte
  float longitude;         // 4b
  float Battery_Volt;      // 4b
  float Pressure;          // 4b
  float Humidity;          // 4b
  float Temperature;       // 4b
  float Wind_Speed;        // 4b
  uint32_t Total_Flow;     // 4b
  uint16_t Wind_Dir;       // 2b
  uint16_t SolarRadiation; // 2b
  uint8_t day;             // 1b
  uint8_t date;            // 1b
  uint8_t month;           // 1b
  uint8_t year;            // 1b
  uint8_t hour;            // 1b
  uint8_t minute;          // 1b
  uint8_t second;          // 1b
  uint8_t Signal_Strength; // 1b
  char NSIndi;             // 1b
  char EWIndi;             // 1b
} Run_Send_t;
// total bytes are : 46 so DataFrameByte is 64

extern tempery temp;
extern memory first;
extern power_fail PF;
extern Run_Send_t Run, Send;
extern SemaphoreHandle_t g_spi_flash_mutex;
extern SemaphoreHandle_t g_vee_flash_mutex;
extern SemaphoreHandle_t g_global_data_mutex;
extern SemaphoreHandle_t g_i2c_sem;
extern SemaphoreHandle_t g_i2c_mutex;
extern SemaphoreHandle_t g_lcd_tx_sem;
extern SemaphoreHandle_t g_rs485_1_tx_sem;
extern SemaphoreHandle_t g_rs485_2_tx_sem;
extern SemaphoreHandle_t g_iot_tx_sem;

void Device_Reset(void);
void Set_mem_Read(void);
void Set_mem_Write(void);
void PF_mem_Read(void);
void RM_VEE_FLASH_OPEN();
void RM_VEE_FLASH_CLOSE();
void USB_Response_Write_To_Display(void);

#endif /* COMMAN_H_ */

/*
 * comman.h — Shared definitions for RA4M2 FreeRTOS Demo
 *
 * IMPORTANT: Include guard MUST come first, before any #includes,
 * otherwise the includes execute on every translation unit inclusion.
 */
#ifndef COMMAN_H_
#define COMMAN_H_

#include <stdbool.h>
#include <stdint.h>
#include "bsp_api.h"
#include "hal_data.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

extern TaskHandle_t Main_Task;
extern TaskHandle_t IOT_Task;
extern TaskHandle_t USB_Task;

typedef enum
{
    V_uint8_t,
    V_int8_t,
    V_uint16_t,
    V_int16_t,
    V_uint32_t,
    V_int32_t,
    V_float
}Var;

typedef struct
{
    uint16_t g_sqw_flag;
}tempery;

typedef struct
{
   uint16_t Sample_Time;
   uint16_t zero;
   uint16_t span;
   uint16_t MQTTPort;
   uint8_t Verify1;
   uint8_t SIM_MODE;
   uint8_t mul_factor;
   char Device_ID[17];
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

typedef struct __attribute__((packed))
{
    float latitude;
    float longitude;
    float Battery_Volt;
    uint32_t Flow_Rate;
    uint32_t Total_Flow;
    uint8_t day;
    uint8_t date;
    uint8_t month;
    uint8_t year;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t Signal_Strength;
    char NSIndi;
    char EWIndi;
} Run_Send_t;

extern tempery temp;
extern memory first;
extern power_fail PF;
extern Run_Send_t Run, Send;
extern SemaphoreHandle_t g_data_mutex;

void Set_mem_Read(void);
void Set_mem_Write(void);
void PF_mem_Read(void);
void RM_VEE_FLASH_OPEN();
void RM_VEE_FLASH_CLOSE();

#endif /* COMMAN_H_ */

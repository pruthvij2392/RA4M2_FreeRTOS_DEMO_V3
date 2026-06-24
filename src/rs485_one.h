#include "FreeRTOS.h"
#include "bsp_api.h"
#include "hal_data.h"
#include "semphr.h"
#include "task.h"
#include <comman.h>
#include <ds3231.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#ifndef RS485_ONE_H_
#define RS485_ONE_H_

typedef struct
{
  uint16_t Rd_Cnt;
  uint16_t Time_Count;
  uint8_t Rd_Buff[70];
  uint8_t Tx_Buff[9];
  uint8_t Err_cnt[4];
  uint8_t Mode;
  bool ReceiveDone;
  bool Ask_For_Rain;

} RS485_ONE_t;
extern RS485_ONE_t Sens;

void Modbus_Send(void);
void Modbus_Data_Rx(void);
void RS485_1_init();
void RS485_1_Uart_Transmit(uint8_t *send_str, uint32_t send_len);

#endif /* RS485_ONE_H_ */

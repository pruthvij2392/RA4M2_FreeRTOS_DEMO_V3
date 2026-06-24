#include "FreeRTOS.h"
#include "bsp_api.h"
#include "hal_data.h"
#include "semphr.h"
#include "task.h"
#include <comman.h>
#include <ds3231.h>
#include <stdbool.h>
#include <stdint.h>

#ifndef RS485_TWO_H_
#define RS485_TWO_H_

typedef struct
{
  int Wr_Len;
  uint16_t Rd_Cnt;
  uint8_t Rx_Buff[512];
  uint8_t Tx_Buff[1024];
  bool F_Rx_Done;

} RS485_TWO_t;

extern RS485_TWO_t PC;

void RS485_TWO_RX_FUNC(void);
void RS485_2_init();
void RS485_2_Uart_Transmit(uint8_t *p_msg);

#endif /* RS485_TWO_H_ */

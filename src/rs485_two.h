#include <stdbool.h>
#include <stdint.h>
#include <comman.h>
#include <ds3231.h>
#include "bsp_api.h"
#include "hal_data.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#ifndef RS485_TWO_H_
#define RS485_TWO_H_

void RS485_2_init();
void RS485_2_Uart_Transmit(uint8_t *p_msg);

#endif /* RS485_TWO_H_ */

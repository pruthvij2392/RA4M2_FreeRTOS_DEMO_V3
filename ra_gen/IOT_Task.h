/* generated thread header file - do not edit */
#ifndef IOT_TASK_H_
#define IOT_TASK_H_
#include "bsp_api.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "hal_data.h"
#ifdef __cplusplus
                extern "C" void IOT_Task_entry(void * pvParameters);
                #else
extern void IOT_Task_entry(void *pvParameters);
#endif
FSP_HEADER
FSP_FOOTER
#endif /* IOT_TASK_H_ */

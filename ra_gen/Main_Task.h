/* generated thread header file - do not edit */
#ifndef MAIN_TASK_H_
#define MAIN_TASK_H_
#include "bsp_api.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "hal_data.h"
#ifdef __cplusplus
                extern "C" void Main_Task_entry(void * pvParameters);
                #else
extern void Main_Task_entry(void *pvParameters);
#endif
FSP_HEADER
FSP_FOOTER
#endif /* MAIN_TASK_H_ */

#include "IOT_Task.h"
#include "comman.h"

static bool LED3_State = false;

void IOT_Task_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    while (1)
    {



        //-----------------------------------------------------
        R_IOPORT_PinWrite(&IOPORT_CFG_CTRL, LED3, (bsp_io_level_t)LED3_State);
        LED3_State ^= 1U;
        vTaskDelay(100);
    }
}

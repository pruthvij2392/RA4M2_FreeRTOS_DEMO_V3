/* generated configuration header file - do not edit */
#ifndef BSP_PIN_CFG_H_
#define BSP_PIN_CFG_H_
#include "r_ioport.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

#define GPS_PWR (BSP_IO_PORT_00_PIN_13)
#define IOT_RST (BSP_IO_PORT_00_PIN_14)
#define GSM_PWR (BSP_IO_PORT_00_PIN_15)
#define LED2 (BSP_IO_PORT_01_PIN_02)
#define LED3 (BSP_IO_PORT_01_PIN_03)
#define LED1 (BSP_IO_PORT_01_PIN_09)
#define USB_OVRCUR (BSP_IO_PORT_02_PIN_05)
#define DEN1 (BSP_IO_PORT_02_PIN_08)
#define CS_Pin (BSP_IO_PORT_03_PIN_01)
#define MISO_Pin (BSP_IO_PORT_03_PIN_02)
#define MOSI_Pin (BSP_IO_PORT_03_PIN_03)
#define CLK_Pin (BSP_IO_PORT_03_PIN_04)
#define DEN2 (BSP_IO_PORT_04_PIN_02)
#define USB_VBUSEN (BSP_IO_PORT_05_PIN_00)

extern const ioport_cfg_t g_bsp_pin_cfg; /* R7FA4M2AC3CFM.pincfg */

void BSP_PinConfigSecurityInit();

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER
#endif /* BSP_PIN_CFG_H_ */

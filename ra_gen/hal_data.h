/* generated HAL header file - do not edit */
#ifndef HAL_DATA_H_
#define HAL_DATA_H_
#include <stdint.h>
#include "bsp_api.h"
#include "common_data.h"
#include "r_sci_uart.h"
#include "r_uart_api.h"
#include "r_adc.h"
#include "r_adc_api.h"
#include "r_lvd.h"
#include "r_lvd_api.h"
#include "r_flash_hp.h"
#include "r_flash_api.h"
#include "rm_vee_flash.h"
#include "r_iic_master.h"
#include "r_i2c_master_api.h"
FSP_HEADER
/** UART on SCI Instance. */
extern const uart_instance_t RS485_1_SCI3;

/** Access the UART instance using these structures when calling API functions directly (::p_api is not used). */
extern sci_uart_instance_ctrl_t RS485_1_SCI3_ctrl;
extern const uart_cfg_t RS485_1_SCI3_cfg;
extern const sci_uart_extended_cfg_t RS485_1_SCI3_cfg_extend;

#ifndef RS485_1_SCI4_Callback
void RS485_1_SCI4_Callback(uart_callback_args_t *p_args);
#endif
/** ADC on ADC Instance. */
extern const adc_instance_t g_adc0;

/** Access the ADC instance using these structures when calling API functions directly (::p_api is not used). */
extern adc_instance_ctrl_t g_adc0_ctrl;
extern const adc_cfg_t g_adc0_cfg;
extern const adc_channel_cfg_t g_adc0_channel_cfg;

#ifndef NULL
void NULL(adc_callback_args_t *p_args);
#endif

#ifndef NULL
#define ADC_DMAC_CHANNELS_PER_BLOCK_NULL  3
#endif
/** UART on SCI Instance. */
extern const uart_instance_t g_uart9_gps;

/** Access the UART instance using these structures when calling API functions directly (::p_api is not used). */
extern sci_uart_instance_ctrl_t g_uart9_gps_ctrl;
extern const uart_cfg_t g_uart9_gps_cfg;
extern const sci_uart_extended_cfg_t g_uart9_gps_cfg_extend;

#ifndef g_uart9_gps_callback
void g_uart9_gps_callback(uart_callback_args_t *p_args);
#endif
/** UART on SCI Instance. */
extern const uart_instance_t g_uart0_iot;

/** Access the UART instance using these structures when calling API functions directly (::p_api is not used). */
extern sci_uart_instance_ctrl_t g_uart0_iot_ctrl;
extern const uart_cfg_t g_uart0_iot_cfg;
extern const sci_uart_extended_cfg_t g_uart0_iot_cfg_extend;

#ifndef GSM_Callback_SCI0
void GSM_Callback_SCI0(uart_callback_args_t *p_args);
#endif
/** LVD Instance */
extern const lvd_instance_t g_lvd0;

/** Access the LVD instance using these structures when calling API functions directly (::p_api is not used). */
extern lvd_instance_ctrl_t g_lvd0_ctrl;
extern const lvd_cfg_t g_lvd0_cfg;

#ifndef Lvd0_Callback
void Lvd0_Callback(lvd_callback_args_t *p_args);
#endif
/* Flash on Flash HP Instance */
extern const flash_instance_t g_flash0;

/** Access the Flash HP instance using these structures when calling API functions directly (::p_api is not used). */
extern flash_hp_instance_ctrl_t g_flash0_ctrl;
extern const flash_cfg_t g_flash0_cfg;

#ifndef rm_vee_flash_callback
void rm_vee_flash_callback(flash_callback_args_t *p_args);
#endif
extern const rm_vee_instance_t g_vee0;
extern rm_vee_flash_instance_ctrl_t g_vee0_ctrl;
extern const rm_vee_cfg_t g_vee0_cfg;

/** Callback used by VEE Instance. */
#ifndef vee_callback
void vee_callback(rm_vee_callback_args_t *p_args);
#endif
/** UART on SCI Instance. */
extern const uart_instance_t display_SCI2;

/** Access the UART instance using these structures when calling API functions directly (::p_api is not used). */
extern sci_uart_instance_ctrl_t display_SCI2_ctrl;
extern const uart_cfg_t display_SCI2_cfg;
extern const sci_uart_extended_cfg_t display_SCI2_cfg_extend;

#ifndef display_Callback
void display_Callback(uart_callback_args_t *p_args);
#endif
/** UART on SCI Instance. */
extern const uart_instance_t RS485_2_SCI4;

/** Access the UART instance using these structures when calling API functions directly (::p_api is not used). */
extern sci_uart_instance_ctrl_t RS485_2_SCI4_ctrl;
extern const uart_cfg_t RS485_2_SCI4_cfg;
extern const sci_uart_extended_cfg_t RS485_2_SCI4_cfg_extend;

#ifndef RS485_2_SCI4_Callback
void RS485_2_SCI4_Callback(uart_callback_args_t *p_args);
#endif
/* I2C Master on IIC Instance. */
extern const i2c_master_instance_t g_i2c_master0;

/** Access the I2C Master instance using these structures when calling API functions directly (::p_api is not used). */
extern iic_master_instance_ctrl_t g_i2c_master0_ctrl;
extern const i2c_master_cfg_t g_i2c_master0_cfg;

#ifndef g_i2c_master0_Callback
void g_i2c_master0_Callback(i2c_master_callback_args_t *p_args);
#endif
void hal_entry(void);
void g_hal_init(void);
FSP_FOOTER
#endif /* HAL_DATA_H_ */

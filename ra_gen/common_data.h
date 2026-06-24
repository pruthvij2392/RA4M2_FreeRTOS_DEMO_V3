/* generated common header file - do not edit */
#ifndef COMMON_DATA_H_
#define COMMON_DATA_H_
#include <stdint.h>
#include "bsp_api.h"
#include "r_icu.h"
#include "r_external_irq_api.h"
#include "r_dmac.h"
#include "r_transfer_api.h"
#include "r_usb_basic.h"
#include "r_usb_basic_api.h"
#include "r_usb_hmsc_api.h"
#include "r_usb_hmsc.h"
#include "rm_block_media_usb.h"
#include "rm_block_media_api.h"
#include "ff_headers.h"
#include "rm_freertos_plus_fat_api.h"
#include "rm_freertos_plus_fat.h"
#include "ff_headers.h"
#include "r_ioport.h"
#include "bsp_pin_cfg.h"
FSP_HEADER
/** External IRQ on ICU Instance. */
extern const external_irq_instance_t g_external_irq1;

/** Access the ICU instance using these structures when calling API functions directly (::p_api is not used). */
extern icu_instance_ctrl_t g_external_irq1_ctrl;
extern const external_irq_cfg_t g_external_irq1_cfg;

#ifndef g_external_irq0_Callback
void g_external_irq0_Callback(external_irq_callback_args_t *p_args);
#endif
/** External IRQ on ICU Instance. */
extern const external_irq_instance_t g_external_irq0;

/** Access the ICU instance using these structures when calling API functions directly (::p_api is not used). */
extern icu_instance_ctrl_t g_external_irq0_ctrl;
extern const external_irq_cfg_t g_external_irq0_cfg;

#ifndef sqw_irq_callback
void sqw_irq_callback(external_irq_callback_args_t *p_args);
#endif
/* Transfer on DMAC Instance. */
extern const transfer_instance_t g_transfer1;

/** Access the DMAC instance using these structures when calling API functions directly (::p_api is not used). */
extern dmac_instance_ctrl_t g_transfer1_ctrl;
extern const transfer_cfg_t g_transfer1_cfg;

#ifndef NULL
void NULL(transfer_callback_args_t *p_args);
#endif
/* Transfer on DMAC Instance. */
extern const transfer_instance_t g_transfer0;

/** Access the DMAC instance using these structures when calling API functions directly (::p_api is not used). */
extern dmac_instance_ctrl_t g_transfer0_ctrl;
extern const transfer_cfg_t g_transfer0_cfg;

#ifndef usb_ip0_d1fifo_callback
void usb_ip0_d1fifo_callback(transfer_callback_args_t *p_args);
#endif
/* Basic on USB Instance. */
extern const usb_instance_t g_basic0;

/** Access the USB instance using these structures when calling API functions directly (::p_api is not used). */
extern usb_instance_ctrl_t g_basic0_ctrl;
extern const usb_cfg_t g_basic0_cfg;

#ifndef NULL
void NULL(void*);
#endif

#if 0 == BSP_CFG_RTOS
#ifndef rm_block_media_usb_callback
void rm_block_media_usb_callback(usb_callback_args_t*);
#endif
#endif

#if 2 == BSP_CFG_RTOS
#ifndef rm_block_media_usb_callback
void rm_block_media_usb_callback(usb_event_info_t *, usb_hdl_t, usb_onoff_t);
#endif
#endif
/** MSC Driver on USB Instance. */
#define usb_hmsc_instance_g_hmsc0   g_basic0
#define usb_hmsc_api_trans_g_hmsc0   g_basic0_api_trans

#if 2 == BSP_CFG_RTOS
#if !defined(rm_block_media_usb_callback)
extern void rm_block_media_usb_callback(usb_event_info_t *, usb_hdl_t, usb_onoff_t);
#endif
#endif
extern const rm_block_media_instance_t g_rm_block_media0;

/** Access the block media instance using these structures when calling API functions directly. */
extern rm_block_media_usb_instance_ctrl_t g_rm_block_media0_ctrl;
extern const rm_block_media_cfg_t g_rm_block_media0_cfg;

#ifndef rm_freertos_plus_fat_memory_callback
void rm_freertos_plus_fat_memory_callback(rm_block_media_callback_args_t *p_args);
#endif
/** fat on freertos Instance. */
extern const rm_freertos_plus_fat_instance_t g_rm_freertos_plus_fat0;
extern rm_freertos_plus_fat_instance_ctrl_t g_rm_freertos_plus_fat0_ctrl;
extern const rm_freertos_plus_fat_cfg_t g_rm_freertos_plus_fat0_cfg;
extern rm_freertos_plus_fat_disk_cfg_t g_rm_freertos_plus_fat0_disk_cfg;

#ifndef free_rtos_fat_callback
void free_rtos_fat_callback(rm_freertos_plus_fat_callback_args_t *p_args);
#endif

#define IOPORT_CFG_NAME g_bsp_pin_cfg
#define IOPORT_CFG_OPEN R_IOPORT_Open
#define IOPORT_CFG_CTRL g_ioport_ctrl

/* IOPORT Instance */
extern const ioport_instance_t g_ioport;

/* IOPORT control structure. */
extern ioport_instance_ctrl_t g_ioport_ctrl;
void g_common_init(void);
FSP_FOOTER
#endif /* COMMON_DATA_H_ */

/* generated vector source file - do not edit */
#include "bsp_api.h"
/* Do not build these data structures if no interrupts are currently allocated because IAR will have build errors. */
#if VECTOR_DATA_IRQ_COUNT > 0
        BSP_DONT_REMOVE const fsp_vector_t g_vector_table[BSP_ICU_VECTOR_NUM_ENTRIES] BSP_PLACE_IN_SECTION(BSP_SECTION_APPLICATION_VECTORS) =
        {
                        [0] = usbfs_interrupt_handler, /* USBFS INT (USBFS interrupt) */
            [1] = usbfs_resume_handler, /* USBFS RESUME (USBFS resume interrupt) */
            [2] = usbfs_d0fifo_handler, /* USBFS FIFO 0 (DMA/DTC transfer request 0) */
            [3] = usbfs_d1fifo_handler, /* USBFS FIFO 1 (DMA/DTC transfer request 1) */
            [4] = dmac_int_isr, /* DMAC0 INT (DMAC0 transfer end) */
            [5] = dmac_int_isr, /* DMAC1 INT (DMAC1 transfer end) */
            [6] = iic_master_rxi_isr, /* IIC0 RXI (Receive data full) */
            [7] = iic_master_txi_isr, /* IIC0 TXI (Transmit data empty) */
            [8] = iic_master_tei_isr, /* IIC0 TEI (Transmit end) */
            [9] = iic_master_eri_isr, /* IIC0 ERI (Transfer error) */
            [10] = sci_uart_rxi_isr, /* SCI4 RXI (Receive data full) */
            [11] = sci_uart_txi_isr, /* SCI4 TXI (Transmit data empty) */
            [12] = sci_uart_tei_isr, /* SCI4 TEI (Transmit end) */
            [13] = sci_uart_eri_isr, /* SCI4 ERI (Receive error) */
            [14] = r_icu_isr, /* ICU IRQ4 (External pin interrupt 4) */
            [15] = sci_uart_rxi_isr, /* SCI2 RXI (Receive data full) */
            [16] = sci_uart_txi_isr, /* SCI2 TXI (Transmit data empty) */
            [17] = sci_uart_tei_isr, /* SCI2 TEI (Transmit end) */
            [18] = sci_uart_eri_isr, /* SCI2 ERI (Receive error) */
            [19] = fcu_frdyi_isr, /* FCU FRDYI (Flash ready interrupt) */
            [20] = fcu_fiferr_isr, /* FCU FIFERR (Flash access error interrupt) */
            [21] = lvd_lvd_isr, /* LVD LVD1 (Voltage monitor 1 interrupt) */
        };
        #if BSP_FEATURE_ICU_HAS_IELSR
        const bsp_interrupt_event_t g_interrupt_event_link_select[BSP_ICU_VECTOR_NUM_ENTRIES] =
        {
            [0] = BSP_PRV_VECT_ENUM(EVENT_USBFS_INT,GROUP0), /* USBFS INT (USBFS interrupt) */
            [1] = BSP_PRV_VECT_ENUM(EVENT_USBFS_RESUME,GROUP1), /* USBFS RESUME (USBFS resume interrupt) */
            [2] = BSP_PRV_VECT_ENUM(EVENT_USBFS_FIFO_0,GROUP2), /* USBFS FIFO 0 (DMA/DTC transfer request 0) */
            [3] = BSP_PRV_VECT_ENUM(EVENT_USBFS_FIFO_1,GROUP3), /* USBFS FIFO 1 (DMA/DTC transfer request 1) */
            [4] = BSP_PRV_VECT_ENUM(EVENT_DMAC0_INT,GROUP4), /* DMAC0 INT (DMAC0 transfer end) */
            [5] = BSP_PRV_VECT_ENUM(EVENT_DMAC1_INT,GROUP5), /* DMAC1 INT (DMAC1 transfer end) */
            [6] = BSP_PRV_VECT_ENUM(EVENT_IIC0_RXI,GROUP6), /* IIC0 RXI (Receive data full) */
            [7] = BSP_PRV_VECT_ENUM(EVENT_IIC0_TXI,GROUP7), /* IIC0 TXI (Transmit data empty) */
            [8] = BSP_PRV_VECT_ENUM(EVENT_IIC0_TEI,GROUP0), /* IIC0 TEI (Transmit end) */
            [9] = BSP_PRV_VECT_ENUM(EVENT_IIC0_ERI,GROUP1), /* IIC0 ERI (Transfer error) */
            [10] = BSP_PRV_VECT_ENUM(EVENT_SCI4_RXI,GROUP2), /* SCI4 RXI (Receive data full) */
            [11] = BSP_PRV_VECT_ENUM(EVENT_SCI4_TXI,GROUP3), /* SCI4 TXI (Transmit data empty) */
            [12] = BSP_PRV_VECT_ENUM(EVENT_SCI4_TEI,GROUP4), /* SCI4 TEI (Transmit end) */
            [13] = BSP_PRV_VECT_ENUM(EVENT_SCI4_ERI,GROUP5), /* SCI4 ERI (Receive error) */
            [14] = BSP_PRV_VECT_ENUM(EVENT_ICU_IRQ4,GROUP6), /* ICU IRQ4 (External pin interrupt 4) */
            [15] = BSP_PRV_VECT_ENUM(EVENT_SCI2_RXI,GROUP7), /* SCI2 RXI (Receive data full) */
            [16] = BSP_PRV_VECT_ENUM(EVENT_SCI2_TXI,GROUP0), /* SCI2 TXI (Transmit data empty) */
            [17] = BSP_PRV_VECT_ENUM(EVENT_SCI2_TEI,GROUP1), /* SCI2 TEI (Transmit end) */
            [18] = BSP_PRV_VECT_ENUM(EVENT_SCI2_ERI,GROUP2), /* SCI2 ERI (Receive error) */
            [19] = BSP_PRV_VECT_ENUM(EVENT_FCU_FRDYI,GROUP3), /* FCU FRDYI (Flash ready interrupt) */
            [20] = BSP_PRV_VECT_ENUM(EVENT_FCU_FIFERR,GROUP4), /* FCU FIFERR (Flash access error interrupt) */
            [21] = BSP_PRV_VECT_ENUM(EVENT_LVD_LVD1,GROUP5), /* LVD LVD1 (Voltage monitor 1 interrupt) */
        };
        #endif
        #endif

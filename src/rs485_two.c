#include <rs485_two.h>
#include <string.h>

static char g_rx_buffer[64];
static uint32_t g_rx_index = 0;
static volatile bool g_rs485_2_tx_complete = true;

void RS485_2_init()
{
    R_SCI_UART_Open(&RS485_2_SCI4_ctrl, &RS485_2_SCI4_cfg);
}

void RS485_2_SCI4_Callback(uart_callback_args_t *p_args)
{
    if (UART_EVENT_TX_COMPLETE == p_args->event)
    {
        g_rs485_2_tx_complete = true;
    }
    else if (UART_EVENT_RX_CHAR == p_args->event)
    {
        uint8_t data = (uint8_t)p_args->data;
        if (data == '\r' || data == '\n')
        {
            g_rx_buffer[g_rx_index] = '\0';
            if (g_rx_index > 0)
            {
                if (strcmp(g_rx_buffer, "USB_START") == 0)
                {
                }
                else if (strcmp(g_rx_buffer, "USB_STOP") == 0)
                {
                }
            }
            g_rx_index = 0;
        }
        else if (g_rx_index < sizeof(g_rx_buffer) - 1)
        {
            g_rx_buffer[g_rx_index++] = (char)data;
        }
    }
}

void RS485_2_Uart_Transmit(uint8_t *p_msg)
{
    if (!p_msg) return;
    uint32_t msg_len = (uint32_t)strlen((char *)p_msg);
    if (msg_len == 0) return;

    uint32_t timeout = 1000000;
    while (!g_rs485_2_tx_complete && --timeout);

    g_rs485_2_tx_complete = false;
    if (R_SCI_UART_Write(&RS485_2_SCI4_ctrl, p_msg, msg_len) != FSP_SUCCESS)
    {
        g_rs485_2_tx_complete = true;
    }
}

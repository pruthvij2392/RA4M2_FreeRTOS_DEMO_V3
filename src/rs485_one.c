#include <rs485_one.h>

#define CRC_CHECK 1
#define CRC_GET 0
static volatile bool g_rs485_1_tx_complete = true;
RS485_ONE_t Sens = {0};

void Modbus_Data_Tx(uint8_t slave, uint8_t FC, uint16_t Add, uint16_t BtR);
uint16_t ModbusCRC16(uint8_t *Buffer, uint16_t Length, uint8_t Crc_Check);

void Modbus_Send(void)
{
  if (Sens.Mode == 1)
  {
    if ((Sens.Err_cnt[0]++) >= 2)
    {
      Sens.Err_cnt[0] = 0;
      Run.Wind_Speed = 0.0f;
      Run.Wind_Dir = 0.0f;
    }
    Modbus_Data_Tx(0x01, 0x03, 0x0000, 0x0012); // Wind speed & direction sens
    Sens.Mode = 2;
  }
//  else if (Sens.Mode == 3)
//  {
//    if ((Sens.Err_cnt[1]++) >= 2)
//    {
//      Sens.Err_cnt[1] = 0;
//      Run.Temperature = 0.0f;
//      Run.Humidity = 0.0f;
//      Run.Pressure = 0.0f;
//    }
//    Modbus_Data_Tx(0x02, 0x03, 0x0000, 0x0003); // Temp,RH & Pressure sens
//    Sens.Mode = 4;
//  }
//  else if (Sens.Mode == 5)
//  {
//    if ((Sens.Err_cnt[2]++) >= 2)
//    {
//      Sens.Err_cnt[2] = 0;
//      Run.SolarRadiation = 0;
//    }
//    Modbus_Data_Tx(0x03, 0x03, 0x0000, 0x0001); // Solar radiation sens
//    Sens.Mode = 6;
//  }
//  else if (Sens.Mode == 7)
//  {
//    if ((Sens.Err_cnt[3]++) >= 2)
//    {
//      Sens.Err_cnt[3] = 0;
//      Run.Total_Flow = 0;
//    }
//    Modbus_Data_Tx(0x04, 0x03, 0x0000, 0x0001); // Rainfall sens
//    Sens.Mode = 8;
//  }
//  else if (Sens.Mode == 9)
//  {
//    Modbus_Data_Tx(0x04, 0x06, 0x0000,
//                   0x005A); // Clear Rainfall Manual sens only
//    Sens.Mode = 10;
//  }
}

void Modbus_Data_Rx(void)
{
  int16_t Rx_Var = 0;
  if (Sens.Mode == 2) // Wind speed & direction sens
  {
    if (ModbusCRC16(Sens.Rd_Buff, (Sens.Rd_Buff[2] + 3), CRC_CHECK) == 1)
    {
      Sens.Err_cnt[0] = 0;
      Rx_Var = (int16_t)((int16_t)(Sens.Rd_Buff[3] << 8) |
                         (int16_t)(Sens.Rd_Buff[4]));
      Run.Wind_Speed = (float)((float)Rx_Var / 100.0f);
      Run.Wind_Dir = (int16_t)((int16_t)(Sens.Rd_Buff[5] << 8) |
                               (int16_t)(Sens.Rd_Buff[6]));
    }
  }
  else if (Sens.Mode == 4) // Temp,RH & Pressure sens
  {
    if (ModbusCRC16(Sens.Rd_Buff, (Sens.Rd_Buff[2] + 3), CRC_CHECK) == 1)
    {
      Sens.Err_cnt[1] = 0;
      Rx_Var = (int16_t)((int16_t)(Sens.Rd_Buff[3] << 8) |
                         (int16_t)(Sens.Rd_Buff[4]));
      Run.Temperature = (float)((float)Rx_Var / 10.0f);
      Rx_Var = (int16_t)((int16_t)(Sens.Rd_Buff[5] << 8) |
                         (int16_t)(Sens.Rd_Buff[6]));
      Run.Humidity = (float)((float)Rx_Var / 10.0f);
      Rx_Var = (int16_t)((int16_t)(Sens.Rd_Buff[7] << 8) |
                         (int16_t)(Sens.Rd_Buff[8]));
      Run.Pressure = (float)((float)Rx_Var / 10.0f);
    }
  }
  else if (Sens.Mode == 6) // Solar radiation sens
  {
    if (ModbusCRC16(Sens.Rd_Buff, (Sens.Rd_Buff[2] + 3), CRC_CHECK) == 1)
    {
      Sens.Err_cnt[2] = 0;
      Rx_Var = (int16_t)((int16_t)(Sens.Rd_Buff[3] << 8) |
                         (int16_t)(Sens.Rd_Buff[4]));
      Run.SolarRadiation = (uint16_t)Rx_Var;
    }
  }
  else if (Sens.Mode == 8) // Rainfall sens
  {
    if (ModbusCRC16(Sens.Rd_Buff, (Sens.Rd_Buff[2] + 3), CRC_CHECK) == 1)
    {
      Sens.Err_cnt[3] = 0;
      Rx_Var = (int16_t)((int16_t)(Sens.Rd_Buff[3] << 8) |
                         (int16_t)(Sens.Rd_Buff[4]));
      Run.Total_Flow += (uint32_t)Rx_Var;
    }
  }
}

void Modbus_Data_Tx(uint8_t slave, uint8_t FC, uint16_t Add, uint16_t BtR)
{
  Sens.Tx_Buff[0] = slave;
  Sens.Tx_Buff[1] = FC;
  Sens.Tx_Buff[2] = (uint8_t)((Add >> 8) & 0xff);
  Sens.Tx_Buff[3] = (uint8_t)(Add & 0xff);
  Sens.Tx_Buff[4] = (uint8_t)((BtR >> 8) & 0xff);
  Sens.Tx_Buff[5] = (uint8_t)(BtR & 0xff);
  ModbusCRC16(Sens.Tx_Buff, 6, CRC_GET);
  RS485_1_Uart_Transmit(Sens.Tx_Buff, 8);
}

uint16_t ModbusCRC16(uint8_t *Buffer, uint16_t Length, uint8_t Crc_Check)
{
  uint16_t CheckSum, j, i;
  uint8_t CRC_High, CRC_Low;
  CheckSum = 0xFFFF;
  for (j = 0; j < Length; j++)
  {
    CheckSum = CheckSum ^ (unsigned int)Buffer[j];
    for (i = 8; i > 0; i--)
      if ((CheckSum) & 0x0001)
        CheckSum = (CheckSum >> 1) ^ 0xa001;
      else
        CheckSum >>= 1;
  }
  CRC_High = (uint8_t)(CheckSum >> 8);
  CheckSum <<= 8;
  CRC_Low = (uint8_t)(CheckSum >> 8);
  if (Crc_Check == 1)
  {
    if ((Buffer[Length + 1] == CRC_High) && (Buffer[Length] == CRC_Low))
      return 1;
    else
      return 0;
  }
  else
  {
    Buffer[Length] = CRC_Low;
    Buffer[Length + 1] = CRC_High;
    return 1;
  }
}
//===========================================================================================================================
void RS485_1_init(void)
{
  if (g_rs485_1_tx_sem == NULL)
  {
    g_rs485_1_tx_sem = xSemaphoreCreateBinary();
  }
  R_SCI_UART_Open(&RS485_1_SCI3_ctrl, &RS485_1_SCI3_cfg);
}

void RS485_1_SCI4_Callback(uart_callback_args_t *p_args)
{
  if (UART_EVENT_TX_COMPLETE == p_args->event)
  {
    g_rs485_1_tx_complete = true;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(g_rs485_1_tx_sem, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
  }
  else if (UART_EVENT_RX_CHAR == p_args->event)
  {
    Sens.Rd_Buff[Sens.Rd_Cnt++] = (uint8_t)(p_args->data);
    if (Sens.Rd_Cnt >= 70)
    {
      Sens.Rd_Cnt = 0;
    }
    if (Sens.Rd_Cnt >= Sens.Rd_Buff[2] + 5)
    {
      if (!Sens.ReceiveDone)
      {
        Sens.ReceiveDone = 1;
      }
    }
  }
}

void RS485_1_Uart_Transmit(uint8_t *send_str, uint32_t send_len)
{
  Sens.Rd_Cnt = 0;
  g_rs485_1_tx_complete = false;
  R_SCI_UART_Write(&RS485_1_SCI3_ctrl, send_str, send_len);
  xSemaphoreTake(g_rs485_1_tx_sem, pdMS_TO_TICKS(2000));
}

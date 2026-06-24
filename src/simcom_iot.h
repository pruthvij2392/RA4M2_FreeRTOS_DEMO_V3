#include <stdbool.h>
#include <stdint.h>

#ifndef SIMCOM_IOT_H_
#define SIMCOM_IOT_H_

extern struct A7672S
{
  uint16_t Time_count;
  uint16_t Sample_TM_CNT;
  uint16_t ResponseCheckTM;
  uint16_t Wr_Len;
  uint16_t MQTTFrameLen;
  uint16_t RdCheckLen;
  uint16_t Rd_Cnt, Rd_Cnt2;
  uint16_t gsm_pwr_cnt;
  uint8_t Wr_Buff[250];
  uint8_t MQTTFrame[512];
  uint8_t Rd_Buff[512];
  uint8_t RdCheckBuff[250];
  uint8_t NW_Status;
  uint8_t M_SendConfig;
  uint8_t Identifier;
  uint8_t M_BrokerChange;
  uint8_t F_Client_Change;
  uint8_t F_Server_Change, F_Error, Signal_Val, GPS_PWR_ON;
  uint8_t MODE, F_Nw_Check, Error_cnt, F_NW, F_Send_Sample, F_ResponseCheck;
  uint8_t Rd_Buff2[512], CMD_Buff[512], M_CMDFrmCheck;
  bool SimNo, SimSwitch, F_SendResponse, F_NewFrame, f_cgev, f_pb;

} GSM;

extern struct A7672S_GPS
{
  uint16_t GNRMC_len;
  uint16_t Rx_len;
  uint8_t Rx_buff[100], Identifier;
  uint8_t GNRMC_Buff[100], RMCByte_Cnt, RMCComma;
  char RMCHold_Buff[15];
  bool F_NewFrame, F_GNRMCFrmCheck, F_Negative;

} GPS;

void IOT_Init(void);
void IOT_ON(void);
void GSM_TO_MQTT_FUNC(void);
void MQTT_CMD_RECIEVED_FUN(void);
void GPS_ON(void);
void ProcessGNRMCFrame();
uint8_t ProcessSETDATAFrame(uint8_t *SetBuff);

#endif /* SIMCOM_IOT_H_ */

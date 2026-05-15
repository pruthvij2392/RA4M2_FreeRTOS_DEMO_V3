#include "comman.h"

tempery temp = {0};
memory first = {0};
power_fail PF = {0};
Run_Send_t Run = {0};
Run_Send_t Send = {0};
SemaphoreHandle_t g_data_mutex = NULL;

static volatile bool g_write_flag = false;

//===========================================================================================================
void RM_VEE_FLASH_OPEN()
{
    RM_VEE_FLASH_Open(&g_vee0_ctrl, &g_vee0_cfg);
    RM_VEE_FLASH_CallbackSet(&g_vee0_ctrl, vee_callback, NULL, NULL);
}
void RM_VEE_FLASH_CLOSE(){RM_VEE_FLASH_Close(&g_vee0_ctrl);}
void vee_callback (rm_vee_callback_args_t * p_args)
{if((NULL != p_args) && (RM_VEE_STATE_READY == p_args->state)){g_write_flag = true;}}

void Set_mem_Write(void)
{
    g_write_flag = false;
    RM_VEE_FLASH_RecordWrite(&g_vee0_ctrl, 0, (uint8_t *)&first, sizeof(first));
    while (true != g_write_flag);
}

void Set_mem_Read(void)
{
    uint8_t *p_data = NULL;
    uint32_t length = sizeof(first);

    fsp_err_t err = RM_VEE_FLASH_RecordPtrGet(&g_vee0_ctrl, 0, (uint8_t**)&p_data, &length);
    if (FSP_SUCCESS == err && p_data != NULL)
    {
        memcpy(&first, p_data, sizeof(first));
    }

    if(first.Verify1 != 1)
    {
        memset(&first, 0, sizeof(first));
        first.Verify1       = 1;
        first.Sample_Time   = 10;
        first.mul_factor    = 2;
        first.SIM_MODE      = 1;
        first.MQTTPort      = 1883;
        first.zero          = 0;
        first.span          = 1570;

        sprintf(first.Device_ID, "MDLWTR");
        sprintf(first.MQTTServer, "mqtt.swasemi.in");
        sprintf(first.MQTTUsername, "mqtt_swasemi");
        sprintf(first.MQTTPassword, "mqtt@Swasemi@11cr");

        Set_mem_Write();
    }
}

void PF_mem_Read(void)
{
    uint8_t *p_data = NULL;
    uint32_t length = sizeof(PF);

    fsp_err_t err = RM_VEE_FLASH_RecordPtrGet(&g_vee0_ctrl, 1, (uint8_t**)&p_data, &length);
    if (FSP_SUCCESS == err && p_data != NULL)
    {
        memcpy(&PF, p_data, sizeof(PF));
    }

    if(PF.Verify2 != 1)
    {
        memset(&PF, 0, sizeof(PF));
        PF.Verify2          = 1;
        PF.in_count         = 0;
        PF.sector_addr      = 0;
        PF.Massege_No       = 1;
        PF.flash_Add        = 0;
        PF.frame_idx        = 0;
        PF.Rd_Frame_idx     = 0;
        PF.sector           = 0;
        PF.FileNo           = 1;
        PF.FlashFull        = 0;

        RM_VEE_FLASH_RecordWrite(&g_vee0_ctrl, 1, (uint8_t *)&PF, sizeof(PF));
    }
}

void Lvd0_Callback(lvd_callback_args_t *p_args)
{
    if(LVD_CURRENT_STATE_BELOW_THRESHOLD == p_args->current_state)
    {
        RM_VEE_FLASH_RecordWrite(&g_vee0_ctrl, 1, (uint8_t *)&PF, sizeof(PF));
    }
}

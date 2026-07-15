/**
 ******************************************************************************
 * @file    bsp_tracking.c
 * @brief   八路循迹模块 - GPIO 直接读取
 * @note    高电平 = 检测到线
 *          MSPM0 循迹引脚不连续, 需逐引脚读取
 ******************************************************************************
 */
#include "bsp_tracking.h"

/* 循迹引脚列表 */
typedef struct {
    GPIO_Regs* port;
    uint32_t   pin;
} TrackPin;

static const TrackPin g_track_pins[8] = {
    { TRACK_D1_PORT, TRACK_D1_PIN },  /* D1 = PB24 */
    { TRACK_D2_PORT, TRACK_D2_PIN },  /* D2 = PB25 */
    { TRACK_D3_PORT, TRACK_D3_PIN },  /* D3 = PA15 */
    { TRACK_D4_PORT, TRACK_D4_PIN },  /* D4 = PA14 (中间左) */
    { TRACK_D5_PORT, TRACK_D5_PIN },  /* D5 = PA17 (中间右) */
    { TRACK_D6_PORT, TRACK_D6_PIN },  /* D6 = PA16 */
    { TRACK_D7_PORT, TRACK_D7_PIN },  /* D7 = PB18 */
    { TRACK_D8_PORT, TRACK_D8_PIN },  /* D8 = PB17 */
};

void Tracking_Init(void)
{
    /* GPIO 输入模式已在 SysConfig 配置 (上拉输入) */
}

void Tracking_Read(Tracking_Data *data)
{
    if (data == NULL) return;

    uint8_t vals[8];
    uint8_t i;
    for (i = 0; i < 8; i++) {
        vals[i] = BSP_GPIO_Read(g_track_pins[i].port, g_track_pins[i].pin);
    }

    data->d1 = vals[0]; data->d2 = vals[1];
    data->d3 = vals[2]; data->d4 = vals[3];
    data->d5 = vals[4]; data->d6 = vals[5];
    data->d7 = vals[6]; data->d8 = vals[7];

    data->is_center = (data->d4 && data->d5) ? 1 : 0;
    data->line_lost = (!vals[0] && !vals[1] && !vals[2] && !vals[3]
                    && !vals[4] && !vals[5] && !vals[6] && !vals[7]) ? 1 : 0;
}

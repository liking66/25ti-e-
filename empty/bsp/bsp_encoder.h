/**
 ******************************************************************************
 * @file    bsp_encoder.h
 * @brief   编码器测速模块 (MSPM0G3507)
 * @note    电机A: TIMG8 QEI 硬件编码器 (PA28=C0, PA29=C1)
 *          电机B: GPIO 双边沿中断 软件正交解码 (PB4, PB5)
 *          PPR=11线, 四倍频
 ******************************************************************************
 */
#ifndef __BSP_ENCODER_H__
#define __BSP_ENCODER_H__

#include "bsp_config.h"

#define ENCODER_PPR             11U
#define ENCODER_MULTIPLY        4U
#define ENCODER_SAMPLE_FREQ_HZ  100U
#define ENCODER_SAMPLE_PERIOD_MS (1000U / ENCODER_SAMPLE_FREQ_HZ)

typedef struct {
    int32_t pulse_count;
    int32_t last_count;
    int32_t delta;
    float   speed_rpm;
    int32_t total_pulse;
    uint8_t direction;       /* 0=正转, 1=反转 */
} Encoder_Data;

void Encoder_Init(void);
void Encoder_Update(Encoder_Data *enc1, Encoder_Data *enc2);
int32_t Encoder_GetCountA(void);
int32_t Encoder_GetCountB(void);
void Encoder_ResetCountA(void);
void Encoder_ResetCountB(void);

#endif

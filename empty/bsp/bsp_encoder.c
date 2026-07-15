/**
 ******************************************************************************
 * @file    bsp_encoder.c
 * @brief   编码器测速模块实现
 * @note    电机A: TIMG8 硬件 QEI 四倍频 (PA28=C0, PA29=C1)
 *          电机B: PB4/PB5 GPIO 中断软件正交解码
 ******************************************************************************
 */
#include "bsp_encoder.h"

/* 电机B 软件编码器状态 */
static volatile int32_t g_encB_count = 0;
static volatile uint8_t g_encB_last = 0;

/* ========== 电机A: TIMG8 硬件 QEI ========== */

void Encoder_Init(void)
{
    /*
     * TIMG8 QEI 由 SysConfig 配置。
     * 手动补充: 启动编码器计数模式。
     *
     * DL_TimerG_initQEI(TIMG8_INST, ...);
     * DL_TimerG_startCounter(TIMG8_INST);
     */

    /* 电机B GPIO 中断使能 (PB4, PB5 双边沿)
     * NVIC_EnableIRQ(GPIOB_INT_IRQn);
     * 或通过 SysConfig 配置 GPIO 中断
     */

    g_encB_count = 0;
    g_encB_last = 0;
}

int32_t Encoder_GetCountA(void)
{
    /* 读取 TIMG8 计数器值 (16位)
     * return (int32_t)(int16_t)DL_TimerG_getCount(TIMG8_INST);
     */
    return 0; /* TODO: 替换为实际读取 */
}

void Encoder_ResetCountA(void)
{
    /* DL_TimerG_setCount(TIMG8_INST, 0); */
}

int32_t Encoder_GetCountB(void)
{
    return g_encB_count;
}

void Encoder_ResetCountB(void)
{
    g_encB_count = 0;
}

void Encoder_Update(Encoder_Data *enc1, Encoder_Data *enc2)
{
    float dt = ENCODER_SAMPLE_PERIOD_MS / 1000.0f;

    if (enc1 != NULL) {
        enc1->pulse_count = Encoder_GetCountA();
        enc1->delta = enc1->pulse_count - enc1->last_count;
        enc1->last_count = enc1->pulse_count;
        enc1->direction = (enc1->delta >= 0) ? 0 : 1;
        enc1->speed_rpm = (float)enc1->delta
                        / (float)(ENCODER_PPR * ENCODER_MULTIPLY)
                        / dt * 60.0f;
        enc1->total_pulse += enc1->delta;
    }

    if (enc2 != NULL) {
        enc2->pulse_count = Encoder_GetCountB();
        enc2->delta = enc2->pulse_count - enc2->last_count;
        enc2->last_count = enc2->pulse_count;
        enc2->direction = (enc2->delta >= 0) ? 0 : 1;
        enc2->speed_rpm = (float)enc2->delta
                        / (float)(ENCODER_PPR * ENCODER_MULTIPLY)
                        / dt * 60.0f;
        enc2->total_pulse += enc2->delta;
    }
}

/* ========== 电机B GPIO 中断处理 (软件正交解码) ========== */

/*
 * 在 GPIOB 中断向量中调用此函数:
 *
 * void GROUP1_IRQHandler(void) {
 *     // 读取 PB4, PB5 状态
 *     uint8_t a = BSP_GPIO_Read(ENC2_A_PORT, ENC2_A_PIN);
 *     uint8_t b = BSP_GPIO_Read(ENC2_B_PORT, ENC2_B_PIN);
 *     uint8_t state = (a ? 2 : 0) | (b ? 1 : 0);
 *     // 正交状态机
 *     static const int8_t enc_table[4][4] = {
 *         { 0, -1, 1,  0},
 *         { 1,  0, 0, -1},
 *         {-1,  0, 0,  1},
 *         { 0,  1, -1, 0}
 *     };
 *     g_encB_count += enc_table[g_encB_last][state];
 *     g_encB_last = state;
 * }
 */

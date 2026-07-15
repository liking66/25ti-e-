/**
 ******************************************************************************
 * @file    bsp_stepper.c
 * @brief   PD42S 步进电机串行速度模式 (USART2: PA10=RX, PA11=TX)
 * @note    协议: C5 ADDR FCT DATA... CK 5C (CK=累加和)
 *          从 STM32 版本移植, UART 发送层已替换
 ******************************************************************************
 */
#include "bsp_stepper.h"
#include "bsp_uart.h"

#define SMD_HEAD    0xC5
#define SMD_TAIL    0x5C
#define SMD_ADDR    1
#define FCT_SPEED   0xF1
#define FCT_ENABLE  0xFA
#define FCT_CLEAR   0xFB

static uint8_t ready;

static union { float f; uint8_t b[4]; } fb;

static uint8_t ck(const uint8_t *d, uint8_t n)
{
    uint8_t s = 0;
    while (n--) s += *d++;
    return s;
}

static void cmd_clear(void)
{
    uint8_t c[5] = {SMD_HEAD, SMD_ADDR, FCT_CLEAR, 0, SMD_TAIL};
    c[3] = ck(c, 3);
    Stepper_UART_SendBytes(c, 5);
}

static void cmd_enable(uint8_t en)
{
    uint8_t c[6] = {SMD_HEAD, SMD_ADDR, FCT_ENABLE, en ? 1 : 0, 0, SMD_TAIL};
    c[4] = ck(c, 4);
    Stepper_UART_SendBytes(c, 6);
}

static void cmd_speed(uint8_t dir, uint8_t acc, float rpm)
{
    uint8_t c[11];
    c[0] = SMD_HEAD;
    c[1] = SMD_ADDR;
    c[2] = FCT_SPEED;
    c[3] = dir;
    c[4] = acc;
    fb.f = rpm;
    c[5] = fb.b[3];
    c[6] = fb.b[2];
    c[7] = fb.b[1];
    c[8] = fb.b[0];
    c[9] = ck(c, 9);
    c[10] = SMD_TAIL;
    Stepper_UART_SendBytes(c, 11);
}

void Stepper_Init(void)
{
    Stepper_UART_Init();
    BSP_DelayMs(500);

    STEPPER_EN_DISABLE();
    BSP_DelayMs(10);

    cmd_clear();
    BSP_DelayMs(50);
    cmd_speed(0, 0, 0.0f);
    BSP_DelayMs(50);
    cmd_enable(1);
    BSP_DelayMs(50);

    STEPPER_EN_ENABLE();
    ready = 1;
}

void Stepper_SetSpeed(uint8_t dir, float rpm)
{
    if (!ready) return;
    if (rpm < 0.0f) rpm = 0.0f;
    if (rpm > 50.0f) rpm = 50.0f;
    cmd_speed(dir, 10, rpm);
}

void Stepper_Stop(void)
{
    if (!ready) return;
    cmd_speed(0, 0, 0.0f);
    BSP_DelayMs(10);
    cmd_clear();
    BSP_DelayMs(5);
    cmd_enable(0);
}

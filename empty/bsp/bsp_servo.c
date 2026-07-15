/**
 ******************************************************************************
 * @file    bsp_servo.c
 * @brief   舵机控制 - PA22 用 TIMG6_CCP0, 50Hz PWM
 ******************************************************************************
 */
#include "bsp_servo.h"

#define SERVO_PWM        TIMG6
#define SERVO_IOMUX      (IOMUX_PINCM23)
#define SERVO_PF         IOMUX_PINCM23_PF_TIMG6_CCP0

void Servo_Init(void)
{
    /* 复位并上电 TIMG6 (参照 SysConfig 生成的外设初始化顺序) */
    DL_TimerG_reset(SERVO_PWM);
    DL_TimerG_enablePower(SERVO_PWM);
    delay_cycles(16);  /* POWER_STARTUP_DELAY */

    /* PA22 引脚功能: TIMG6_CCP0 */
    DL_GPIO_initPeripheralOutputFunction(SERVO_IOMUX, SERVO_PF);

    /* 时钟: BUSCLK=32MHz, prescale=15 → 2MHz timer clock */
    DL_Timer_ClockConfig clkCfg = {
        .divideRatio = DL_TIMER_CLOCK_DIVIDE_1,
        .prescale    = 15
    };
    DL_Timer_setClockConfig(SERVO_PWM, &clkCfg);

    /* PWM: 2MHz / (39999+1) = 50Hz, 边沿对齐 */
    DL_Timer_PWMConfig pwmCfg = {
        .period     = 39999,
        .pwmMode    = DL_TIMER_PWM_MODE_EDGE_ALIGN,
        .isTimerWithFourCC = false,
        .startTimer = DL_TIMER_START
    };
    DL_Timer_initPWMMode(SERVO_PWM, &pwmCfg);

    /* 初始 90°: 1.5ms/20ms → 3000/40000 @ 2MHz */
    DL_Timer_setCaptureCompareValue(SERVO_PWM, 3000, DL_TIMER_CC_0_INDEX);
}

void Servo_SetAngle(float angle_deg)
{
    if (angle_deg < 0.0f)  angle_deg = 0.0f;
    if (angle_deg > 180.0f) angle_deg = 180.0f;
    uint32_t pulse = 1000 + (uint32_t)(4000.0f * angle_deg / 180.0f);
    DL_Timer_setCaptureCompareValue(SERVO_PWM, pulse, DL_TIMER_CC_0_INDEX);
}

void Servo_SetPulse(uint16_t pulse_us)
{
    uint32_t t = (uint32_t)pulse_us * 2;
    if (t < 1000) t = 1000;
    if (t > 5000) t = 5000;
    DL_Timer_setCaptureCompareValue(SERVO_PWM, t, DL_TIMER_CC_0_INDEX);
}

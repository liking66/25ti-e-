/**
 ******************************************************************************
 * @file    bsp_motor.c
 * @brief   双闭环直流电机驱动实现 (MSPM0G3507)
 ******************************************************************************
 */
#include "bsp_motor.h"
#include <string.h>
#include <math.h>

Motor_Control g_motorA;
Motor_Control g_motorB;

/* ========== 内部函数: 设置 TIMA0 PWM 占空比 ========== */
static void Motor_PWM_WriteCh(uint8_t ch, uint32_t duty)
{
    /* 在 SysConfig 中, TIMA0 的 C1=PA24(电机A), C2=PA25(电机B)
     * 使用 DriverLib API 设置比较值:
     * DL_TimerG_setCaptureCompareValue(TIMA0_INST, duty, ch);
     * 
     * 实际调用依赖 SysConfig 生成的外设句柄名称。
     * 占位实现:
     */
    (void)ch;
    (void)duty;
    /* TODO: 替换为实际 TIMA0 PWM 设置代码
     * DL_TimerG_setCaptureCompareValue(CONFIG_TIMA0_INST, duty, ch);
     */
}

/* ========== 公共函数 ========== */

void Motor_Init(void)
{
    /* TIMA0 PWM 由 SysConfig 初始化, 此处补充软件配置 */

    MOTOR_STBY_ENABLE();

    /* 电机A PID */
    g_motorA.id = MOTOR_A;
    PID_Init(&g_motorA.speed_pid, PID_INCREMENTAL,
             6.0f, 0.3f, 1.5f, 4000.0f, MOTOR_PWM_MAX, 0.0f);
    g_motorA.target_speed = 0.0f;
    g_motorA.pwm_duty = 0;
    g_motorA.enabled = 1;
    memset(&g_motorA.encoder, 0, sizeof(Encoder_Data));

    /* 电机B PID */
    g_motorB.id = MOTOR_B;
    PID_Init(&g_motorB.speed_pid, PID_INCREMENTAL,
             6.0f, 0.3f, 1.5f, 4000.0f, MOTOR_PWM_MAX, 0.0f);
    g_motorB.target_speed = 0.0f;
    g_motorB.pwm_duty = 0;
    g_motorB.enabled = 1;
    memset(&g_motorB.encoder, 0, sizeof(Encoder_Data));
}

void Motor_SetPWM(Motor_ID id, int32_t duty)
{
    if (duty > (int32_t)MOTOR_PWM_MAX) duty = MOTOR_PWM_MAX;
    if (duty < 0) duty = 0;

    if (id == MOTOR_A) {
        Motor_PWM_WriteCh(1, (uint32_t)duty);
        g_motorA.pwm_duty = duty;
    } else {
        Motor_PWM_WriteCh(2, (uint32_t)duty);
        g_motorB.pwm_duty = duty;
    }
}

void Motor_SetSpeed(Motor_ID id, float speed_rpm)
{
    Motor_Control *motor = (id == MOTOR_A) ? &g_motorA : &g_motorB;
    motor->target_speed = speed_rpm;
    PID_SetTarget(&motor->speed_pid, speed_rpm);

    if (speed_rpm > 0) {
        if (id == MOTOR_A) MOTOR_A_FORWARD(); else MOTOR_B_FORWARD();
    } else if (speed_rpm < 0) {
        if (id == MOTOR_A) MOTOR_A_REVERSE(); else MOTOR_B_REVERSE();
    } else {
        if (id == MOTOR_A) MOTOR_A_BRAKE(); else MOTOR_B_BRAKE();
    }
}

void Motor_Stop(Motor_ID id)
{
    if (id == MOTOR_A) { MOTOR_A_STOP(); Motor_PWM_WriteCh(1, 0); }
    else               { MOTOR_B_STOP(); Motor_PWM_WriteCh(2, 0); }
}

void Motor_Brake(Motor_ID id)
{
    if (id == MOTOR_A) { MOTOR_A_BRAKE(); Motor_PWM_WriteCh(1, MOTOR_PWM_MAX); }
    else               { MOTOR_B_BRAKE(); Motor_PWM_WriteCh(2, MOTOR_PWM_MAX); }
}

void Motor_SpeedLoop(Motor_Control *motor)
{
    if (motor == NULL || !motor->enabled) return;

    motor->current_speed = fabsf(motor->encoder.speed_rpm);
    if (motor->target_speed == 0.0f && motor->current_speed < 1.0f) {
        motor->pwm_duty = 0;
        return;
    }
    float pid_out = PID_Calculate(&motor->speed_pid, motor->current_speed);
    int32_t duty = (int32_t)pid_out;
    if (duty < 0) duty = 0;
    if (duty > (int32_t)MOTOR_PWM_MAX) duty = MOTOR_PWM_MAX;
    motor->pwm_duty = duty;

    if (motor->id == MOTOR_A) Motor_PWM_WriteCh(1, (uint32_t)duty);
    else                      Motor_PWM_WriteCh(2, (uint32_t)duty);
}

void Motor_UpdateAll(void)
{
    Motor_SpeedLoop(&g_motorA);
    Motor_SpeedLoop(&g_motorB);
}

void Motor_EmergencyStop(void)
{
    MOTOR_A_STOP(); MOTOR_B_STOP();
    Motor_PWM_WriteCh(1, 0);
    Motor_PWM_WriteCh(2, 0);
    MOTOR_STBY_DISABLE();
}

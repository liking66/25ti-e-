/**
 ******************************************************************************
 * @file    bsp_servo.h
 * @brief   舵机控制 (MSPM0G3507)
 * @note    TIMA0_C0 = PA23, 50Hz PWM, 0.5~2.5ms 脉宽
 ******************************************************************************
 */
#ifndef __BSP_SERVO_H__
#define __BSP_SERVO_H__

#include "bsp_config.h"

#define SERVO_PWM_FREQ_HZ   50U
#define SERVO_PULSE_MIN     500U    /* 0° → 0.5ms */
#define SERVO_PULSE_MAX     2500U   /* 180° → 2.5ms */
#define SERVO_PULSE_MID     1500U   /* 90° → 1.5ms */

void Servo_Init(void);
void Servo_SetAngle(float angle_deg);
void Servo_SetPulse(uint16_t pulse_us);

#endif

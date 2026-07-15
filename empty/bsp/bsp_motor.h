/**
 ******************************************************************************
 * @file    bsp_motor.h
 * @brief   双闭环直流电机驱动 (MSPM0G3507)
 * @note    电机A: AIN1=PB1, AIN2=PB0, PWMA=TIMA0_C1(PA24)
 *          电机B: BIN1=PB2, BIN2=PB3, PWMB=TIMA0_C2(PA25)
 *          STBY=PB22
 *          PWM频率: 20kHz, 占空比 0~MOTOR_PWM_MAX
 ******************************************************************************
 */
#ifndef __BSP_MOTOR_H__
#define __BSP_MOTOR_H__

#include "bsp_config.h"
#include "bsp_pid.h"
#include "bsp_encoder.h"

/* ==================== PWM 参数 ==================== */
#define MOTOR_PWM_FREQ_HZ       20000U
#define MOTOR_PWM_TIM_CLK       80000000U   /* 80MHz */
#define MOTOR_PWM_ARR           3999U       /* 80M/20k - 1 */
#define MOTOR_PWM_MAX           3999U

/* ==================== 电机方向宏 ==================== */
#define MOTOR_A_FORWARD()   do { BSP_GPIO_Set(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN);   \
                                 BSP_GPIO_Clear(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN); } while(0)
#define MOTOR_A_REVERSE()   do { BSP_GPIO_Clear(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN); \
                                 BSP_GPIO_Set(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN);   } while(0)
#define MOTOR_A_BRAKE()     do { BSP_GPIO_Set(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN);   \
                                 BSP_GPIO_Set(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN);   } while(0)
#define MOTOR_A_STOP()      do { BSP_GPIO_Clear(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN); \
                                 BSP_GPIO_Clear(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN); } while(0)

#define MOTOR_B_FORWARD()   do { BSP_GPIO_Set(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN);   \
                                 BSP_GPIO_Clear(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN); } while(0)
#define MOTOR_B_REVERSE()   do { BSP_GPIO_Clear(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN); \
                                 BSP_GPIO_Set(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN);   } while(0)
#define MOTOR_B_BRAKE()     do { BSP_GPIO_Set(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN);   \
                                 BSP_GPIO_Set(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN);   } while(0)
#define MOTOR_B_STOP()      do { BSP_GPIO_Clear(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN); \
                                 BSP_GPIO_Clear(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN); } while(0)

#define MOTOR_STBY_ENABLE()  BSP_GPIO_Set(MOTOR_STBY_PORT, MOTOR_STBY_PIN)
#define MOTOR_STBY_DISABLE() BSP_GPIO_Clear(MOTOR_STBY_PORT, MOTOR_STBY_PIN)

/* ==================== 类型 ==================== */
typedef enum { MOTOR_A = 0, MOTOR_B = 1 } Motor_ID;

typedef struct {
    Motor_ID        id;
    PID_Controller  speed_pid;
    Encoder_Data    encoder;
    float           target_speed;
    float           current_speed;
    int32_t         pwm_duty;
    uint8_t         enabled;
} Motor_Control;

/* ==================== 函数声明 ==================== */
void Motor_Init(void);
void Motor_SetPWM(Motor_ID id, int32_t duty);
void Motor_SetSpeed(Motor_ID id, float speed_rpm);
void Motor_Stop(Motor_ID id);
void Motor_Brake(Motor_ID id);
void Motor_SpeedLoop(Motor_Control *motor);
void Motor_UpdateAll(void);
void Motor_EmergencyStop(void);

extern Motor_Control g_motorA;
extern Motor_Control g_motorB;

#endif

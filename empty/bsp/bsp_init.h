/**
 ******************************************************************************
 * @file    bsp_init.h
 * @brief   MSPM0G3507 所有外设手动初始化
 * @note    在 SYSCFG_DL_init() 后调用，完成所有外设配置
 ******************************************************************************
 */
#ifndef __BSP_INIT_H__
#define __BSP_INIT_H__

#include "ti_msp_dl_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ==================== 毫秒延时 ==================== */
void BSP_DelayMs(uint32_t ms);
uint32_t BSP_GetTick(void);

/* ==================== 外设初始化 ==================== */
void BSP_GPIO_Init(void);       /* 所有 GPIO 引脚配置 */
void BSP_I2C_FixClock(void);    /* 修正 I2C 频率 (SysConfig 默认 2MHz→400kHz) */
void BSP_UART_Debug_Init(void); /* USART0 调试串口 */
void BSP_UART_Camera_Init(void);/* USART3 摄像头串口 */
void BSP_UART_Stepper_Init(void);/* USART2 步进电机串口 */
void BSP_PWM_Servo_Init(void);  /* TIMA0_C0 舵机 50Hz */
void BSP_PWM_Motor_Init(void);  /* TIMA0_C1/C2 电机 20kHz */
void BSP_Timer_Stepper_Init(void);/* TIMG2 步进脉冲 */
void BSP_Encoder_Init(void);    /* TIMG8 QEI + GPIO中断编码器 */
void BSP_ADC_Init(void);        /* ADC0 电流采集 */
void BSP_SysTick_Init(void);    /* SysTick 1ms */

/* ==================== 一次性全部初始化 ==================== */
void BSP_All_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_INIT_H__ */

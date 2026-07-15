/**
 ******************************************************************************
 * @file    bsp_stepper.h
 * @brief   步进电机 PD42S 串行速度控制 (USART2)
 ******************************************************************************
 */
#ifndef __BSP_STEPPER_H__
#define __BSP_STEPPER_H__

#include "bsp_config.h"

#define STEPPER_DIR_CW     0
#define STEPPER_DIR_CCW    1

#define STEPPER_EN_ENABLE()   BSP_GPIO_Clear(STEP_EN_PORT, STEP_EN_PIN)
#define STEPPER_EN_DISABLE()  BSP_GPIO_Set(STEP_EN_PORT, STEP_EN_PIN)
#define STEPPER_DIR_SET(d)    BSP_GPIO_Write(STEP_DIR_PORT, STEP_DIR_PIN, (d))

void Stepper_Init(void);
void Stepper_SetSpeed(uint8_t dir, float rpm);
void Stepper_Stop(void);

#endif

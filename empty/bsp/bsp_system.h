/**
 ******************************************************************************
 * @file    bsp_system.h
 * @brief   MSPM0G3507 智能小车系统总控
 ******************************************************************************
 */
#ifndef __BSP_SYSTEM_H__
#define __BSP_SYSTEM_H__

#include "bsp_config.h"
#include "bsp_pid.h"
#include "bsp_encoder.h"
#include "bsp_motor.h"
#include "bsp_tracking.h"
#include "bsp_servo.h"
#include "bsp_oled.h"
#include "bsp_adc.h"
#include "bsp_uart.h"
#include "bsp_i2c.h"
#include "bsp_mpu6050.h"
#include "bsp_camera.h"
#include "bsp_stepper.h"
#include "bsp_keypad.h"
#include "bsp_params.h"

void BSP_SystemInit(void);
void BSP_ControlLoop(void);

#endif

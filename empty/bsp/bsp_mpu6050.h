/**
 ******************************************************************************
 * @file    bsp_mpu6050.h
 * @brief   MPU6050 六轴传感器 (I2C0 共用总线, 地址 0x68)
 ******************************************************************************
 */
#ifndef __BSP_MPU6050_H__
#define __BSP_MPU6050_H__

#include "bsp_config.h"

#define MPU6050_I2C_ADDR    0x68

typedef struct {
    float gx, gy, gz;
    float ax, ay, az;
    float yaw;
    float yaw_target;
    float temperature;
    uint32_t last_update;
} MPU6050_Data;

void MPU6050_Init(void);
void MPU6050_Read(MPU6050_Data *data);
void MPU6050_SetYawTarget(MPU6050_Data *data);
float MPU6050_GetYaw(void);
void MPU6050_PrintToUART(MPU6050_Data *data);

extern MPU6050_Data g_mpu;

#endif

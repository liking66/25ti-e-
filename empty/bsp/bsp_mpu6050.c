/**
 ******************************************************************************
 * @file    bsp_mpu6050.c
 * @brief   MPU6050 驱动实现 (I2C0 共用)
 * @note    与 OLED 共用 I2C0 总线, 地址不同 (MPU6050=0x68, OLED=0x3C)
 ******************************************************************************
 */
#include "bsp_mpu6050.h"
#include "bsp_i2c.h"
#include <string.h>
#include <math.h>
#include <stdio.h>

MPU6050_Data g_mpu;

#define REG_WHO_AM_I        0x75
#define REG_PWR_MGMT_1      0x6B
#define REG_SMPLRT_DIV      0x19
#define REG_CONFIG          0x1A
#define REG_GYRO_CONFIG     0x1B
#define REG_ACCEL_CONFIG    0x1C
#define REG_ACCEL_XOUT_H    0x3B
#define REG_TEMP_OUT_H      0x41
#define REG_GYRO_XOUT_H     0x43

#define GYRO_SCALE  16.4f    /* ±2000°/s */
#define ACCEL_SCALE 16384.0f /* ±2g */

void MPU6050_Init(void)
{
    uint8_t whoami;

    /* 唤醒 */
    BSP_I2C_WriteByte(MPU6050_I2C_ADDR, REG_PWR_MGMT_1, 0x00);
    BSP_DelayMs(100);

    whoami = BSP_I2C_ReadByte(MPU6050_I2C_ADDR, REG_WHO_AM_I);
    if (whoami != 0x68) {
        memset(&g_mpu, 0, sizeof(g_mpu));
        return;
    }

    /* 采样率: 200Hz */
    BSP_I2C_WriteByte(MPU6050_I2C_ADDR, REG_SMPLRT_DIV, 4);
    /* 低通滤波 DLPF=3 */
    BSP_I2C_WriteByte(MPU6050_I2C_ADDR, REG_CONFIG, 0x03);
    /* 陀螺仪 ±2000°/s */
    BSP_I2C_WriteByte(MPU6050_I2C_ADDR, REG_GYRO_CONFIG, 3 << 3);
    /* 加速度 ±2g */
    BSP_I2C_WriteByte(MPU6050_I2C_ADDR, REG_ACCEL_CONFIG, 0 << 3);

    memset(&g_mpu, 0, sizeof(g_mpu));
    g_mpu.last_update = BSP_GetTick();
}

void MPU6050_Read(MPU6050_Data *data)
{
    uint8_t buf[14];
    int16_t raw_ax, raw_ay, raw_az, raw_temp, raw_gx, raw_gy, raw_gz;
    float dt;
    uint32_t now;

    if (data == NULL) return;

    BSP_I2C_ReadMulti(MPU6050_I2C_ADDR, REG_ACCEL_XOUT_H, buf, 14);

    raw_ax   = (int16_t)((buf[0] << 8) | buf[1]);
    raw_ay   = (int16_t)((buf[2] << 8) | buf[3]);
    raw_az   = (int16_t)((buf[4] << 8) | buf[5]);
    raw_temp = (int16_t)((buf[6] << 8) | buf[7]);
    raw_gx   = (int16_t)((buf[8] << 8) | buf[9]);
    raw_gy   = (int16_t)((buf[10] << 8) | buf[11]);
    raw_gz   = (int16_t)((buf[12] << 8) | buf[13]);

    data->ax = (float)raw_ax / ACCEL_SCALE;
    data->ay = (float)raw_ay / ACCEL_SCALE;
    data->az = (float)raw_az / ACCEL_SCALE;
    data->gx = (float)raw_gx / GYRO_SCALE;
    data->gy = (float)raw_gy / GYRO_SCALE;
    data->gz = (float)raw_gz / GYRO_SCALE;
    data->temperature = (float)raw_temp / 340.0f + 36.53f;

    now = BSP_GetTick();
    dt  = (float)(now - data->last_update) / 1000.0f;
    data->last_update = now;

    if (dt > 0.0f && dt < 0.1f) {
        data->yaw += data->gz * dt;
    }

    while (data->yaw >= 360.0f)  data->yaw -= 360.0f;
    while (data->yaw < 0.0f)     data->yaw += 360.0f;
}

void MPU6050_SetYawTarget(MPU6050_Data *data)
{
    if (data != NULL) data->yaw_target = data->yaw;
}

float MPU6050_GetYaw(void)
{
    return g_mpu.yaw;
}

void MPU6050_PrintToUART(MPU6050_Data *data)
{
    if (data == NULL) return;
    char buf[80];
    snprintf(buf, sizeof(buf),
        "Yaw=%.1f Gz=%.2f Ax=%.2f Ay=%.2f\r\n",
        (double)data->yaw, (double)data->gz,
        (double)data->ax, (double)data->ay);
    extern void Camera_UART_SendBytes(const uint8_t *d, uint16_t len);
    Camera_UART_SendBytes((const uint8_t *)buf, (uint16_t)strlen(buf));
}

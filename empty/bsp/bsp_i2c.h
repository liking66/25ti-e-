/**
 ******************************************************************************
 * @file    bsp_i2c.h
 * @brief   I2C 总线操作 (SysConfig: I2C0, PA0=SDA, PA1=SCL)
 ******************************************************************************
 */
#ifndef __BSP_I2C_H__
#define __BSP_I2C_H__

#include "bsp_config.h"

/* I2C 初始化 (SysConfig 自动完成) */
static inline void BSP_I2C_Init(void) { }

uint8_t BSP_I2C_WriteByte(uint8_t devAddr, uint8_t regAddr, uint8_t data);
uint8_t BSP_I2C_ReadByte(uint8_t devAddr, uint8_t regAddr);
uint8_t BSP_I2C_ReadMulti(uint8_t devAddr, uint8_t regAddr, uint8_t *buf, uint8_t len);
void BSP_I2C_MasterTransmit(uint8_t devAddr, const uint8_t *data, uint16_t len);

#endif

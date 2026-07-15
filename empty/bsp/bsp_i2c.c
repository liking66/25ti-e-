/**
 ******************************************************************************
 * @file    bsp_i2c.c
 * @brief   I2C0 操作 (32MHz, 400kHz, OLED 优化)
 ******************************************************************************
 */
#include "bsp_i2c.h"

/* 传输后延时: OLED 命令间至少需要 ~150us */
#define POST_DELAY  5000

void BSP_I2C_MasterTransmit(uint8_t devAddr, const uint8_t *data, uint16_t len)
{
    if (len > 8) len = 8;
    DL_I2C_fillControllerTXFIFO(CONFIG_I2C0_INST, data, len);
    DL_I2C_startControllerTransfer(CONFIG_I2C0_INST, devAddr,
                                    DL_I2C_CONTROLLER_DIRECTION_TX, len);
    delay_cycles(300);
    while (DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_BUSY);
    while (!(DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_IDLE));
    delay_cycles(POST_DELAY);
}

uint8_t BSP_I2C_WriteByte(uint8_t devAddr, uint8_t regAddr, uint8_t data)
{
    uint8_t buf[2] = { regAddr, data };
    DL_I2C_fillControllerTXFIFO(CONFIG_I2C0_INST, buf, 2);
    DL_I2C_startControllerTransfer(CONFIG_I2C0_INST, devAddr,
                                    DL_I2C_CONTROLLER_DIRECTION_TX, 2);
    delay_cycles(300);
    while (DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_BUSY);
    while (!(DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_IDLE));
    delay_cycles(POST_DELAY);
    return 0;
}

uint8_t BSP_I2C_ReadByte(uint8_t devAddr, uint8_t regAddr)
{
    uint8_t val = 0;
    DL_I2C_fillControllerTXFIFO(CONFIG_I2C0_INST, &regAddr, 1);
    DL_I2C_startControllerTransfer(CONFIG_I2C0_INST, devAddr,
                                    DL_I2C_CONTROLLER_DIRECTION_TX, 1);
    delay_cycles(300);
    while (DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_BUSY);
    while (!(DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_IDLE));
    delay_cycles(POST_DELAY);

    DL_I2C_startControllerTransfer(CONFIG_I2C0_INST, devAddr,
                                    DL_I2C_CONTROLLER_DIRECTION_RX, 1);
    while (DL_I2C_isControllerRXFIFOEmpty(CONFIG_I2C0_INST));
    val = DL_I2C_receiveControllerData(CONFIG_I2C0_INST);
    while (!(DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_IDLE));
    return val;
}

uint8_t BSP_I2C_ReadMulti(uint8_t devAddr, uint8_t regAddr, uint8_t *buf, uint8_t len)
{
    DL_I2C_fillControllerTXFIFO(CONFIG_I2C0_INST, &regAddr, 1);
    DL_I2C_startControllerTransfer(CONFIG_I2C0_INST, devAddr,
                                    DL_I2C_CONTROLLER_DIRECTION_TX, 1);
    delay_cycles(300);
    while (DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_BUSY);
    while (!(DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_IDLE));
    delay_cycles(POST_DELAY);

    DL_I2C_startControllerTransfer(CONFIG_I2C0_INST, devAddr,
                                    DL_I2C_CONTROLLER_DIRECTION_RX, len);
    for (uint8_t i = 0; i < len; i++) {
        while (DL_I2C_isControllerRXFIFOEmpty(CONFIG_I2C0_INST));
        buf[i] = DL_I2C_receiveControllerData(CONFIG_I2C0_INST);
    }
    while (!(DL_I2C_getControllerStatus(CONFIG_I2C0_INST) & DL_I2C_CONTROLLER_STATUS_IDLE));
    return 0;
}

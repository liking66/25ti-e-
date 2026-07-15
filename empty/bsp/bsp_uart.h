/**
 ******************************************************************************
 * @file    bsp_uart.h
 * @brief   UART 模块 (摄像头+步进电机+调试)
 * @note    USART0: PA12=RX, PA13=TX (调试)
 *          USART2: PA10=RX, PA11=TX (步进电机)
 *          USART3: PA26=TX, PA27=RX (摄像头)
 ******************************************************************************
 */
#ifndef __BSP_UART_H__
#define __BSP_UART_H__

#include "bsp_config.h"

/* 摄像头串口 (USART3) */
#define CAMERA_UART_BAUD    115200U
#define CAMERA_RX_BUF_SIZE  256U

void Camera_UART_Init(void);
void Camera_UART_SendByte(uint8_t data);
void Camera_UART_SendBytes(const uint8_t *data, uint16_t len);
uint8_t Camera_UART_ReadByte(void);
uint16_t Camera_UART_Available(void);
void Camera_UART_Flush(void);

/* 步进电机串口 (USART2) */
void Stepper_UART_Init(void);
void Stepper_UART_SendBytes(const uint8_t *data, uint16_t len);

/* 调试串口 (USART0) */
void Debug_UART_Init(void);
void Debug_UART_SendString(const char *str);
void Debug_UART_Printf(const char *fmt, ...);

#endif

/**
 ******************************************************************************
 * @file    bsp_uart.c
 * @brief   UART 模块 - 摄像头 USART3 中断接收
 ******************************************************************************
 */
#include "bsp_uart.h"
#include <string.h>

/* ========== 摄像头 USART3 环形缓冲区 ========== */
static uint8_t  cam_rx_buf[CAMERA_RX_BUF_SIZE];
static volatile uint16_t cam_rx_head = 0;
static volatile uint16_t cam_rx_tail = 0;

void Camera_UART_Init(void)
{
    /* USART3 由 SysConfig 初始化, 此处启用中断接收 */
    cam_rx_head = 0;
    cam_rx_tail = 0;
    NVIC_EnableIRQ(CONFIG_UART3_CAMERA_INST_INT_IRQN);
}

void Camera_UART_SendByte(uint8_t data)
{
    DL_UART_Main_transmitDataBlocking(CONFIG_UART3_CAMERA_INST, data);
}

void Camera_UART_SendBytes(const uint8_t *data, uint16_t len)
{
    for (uint16_t i = 0; i < len; i++) {
        DL_UART_Main_transmitDataBlocking(CONFIG_UART3_CAMERA_INST, data[i]);
    }
}

uint8_t Camera_UART_ReadByte(void)
{
    if (cam_rx_head == cam_rx_tail) return 0;
    uint8_t data = cam_rx_buf[cam_rx_tail];
    cam_rx_tail = (cam_rx_tail + 1) % CAMERA_RX_BUF_SIZE;
    return data;
}

uint16_t Camera_UART_Available(void)
{
    return (cam_rx_head - cam_rx_tail + CAMERA_RX_BUF_SIZE) % CAMERA_RX_BUF_SIZE;
}

void Camera_UART_Flush(void)
{
    cam_rx_head = 0;
    cam_rx_tail = 0;
}

/* ========== USART3 中断处理 ========== */
void CONFIG_UART3_CAMERA_INST_IRQHandler(void)
{
    uint8_t data = DL_UART_Main_receiveDataBlocking(CONFIG_UART3_CAMERA_INST);
    uint16_t next = (cam_rx_head + 1) % CAMERA_RX_BUF_SIZE;
    if (next != cam_rx_tail) {
        cam_rx_buf[cam_rx_head] = data;
        cam_rx_head = next;
    }
}

/* ========== 步进电机 USART2 (PA10/PA11, 暂用手动配置) ========== */
void Stepper_UART_Init(void)
{
    /* TODO: 手动配置 PA10=TX, PA11=RX 为 USART2,
     * 或添加到 SysConfig 中。
     * 当前步进电机通信暂不可用。 */
}

void Stepper_UART_SendBytes(const uint8_t *data, uint16_t len)
{
    (void)data; (void)len;
    /* TODO: 替换为实际 UART2 发送 */
}

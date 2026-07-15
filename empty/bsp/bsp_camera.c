/**
 ******************************************************************************
 * @file    bsp_camera.c
 * @brief   摄像头数据解析 - 从 USART3 接收行解析
 ******************************************************************************
 */
#include "bsp_camera.h"
#include "bsp_uart.h"
#include <stdio.h>
#include <string.h>

Camera_Data g_camera = {0};

void Camera_Init(void)
{
    memset(&g_camera, 0, sizeof(g_camera));
    Camera_UART_Init();
}

void Camera_ParseLine(const char *line)
{
    uint16_t x, y;
    if (line == NULL) return;
    if (sscanf(line, "RECT:%hu:%hu", &x, &y) == 2) {
        g_camera.x = x;
        g_camera.y = y;
        g_camera.updated = 1;
        g_camera.last_tick = BSP_GetTick();
    }
}

uint8_t Camera_DataReady(void)
{
    if (g_camera.updated) { g_camera.updated = 0; return 1; }
    return 0;
}

/*
 * 摄像头串口数据接收处理 (在控制循环中周期性调用):
 *
 * void Camera_ProcessRX(void) {
 *     static char line[64];
 *     static uint8_t idx = 0;
 *     while (Camera_UART_Available()) {
 *         uint8_t ch = Camera_UART_ReadByte();
 *         if (ch == '\n' || ch == '\r') {
 *             if (idx > 0) { line[idx] = '\0'; Camera_ParseLine(line); idx = 0; }
 *         } else if (idx < sizeof(line) - 1) {
 *             line[idx++] = ch;
 *         }
 *     }
 * }
 */

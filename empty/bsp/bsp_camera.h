/**
 ******************************************************************************
 * @file    bsp_camera.h
 * @brief   串口摄像头数据解析 (USART3)
 * @note    数据格式: RECT:X:Y\r\n
 ******************************************************************************
 */
#ifndef __BSP_CAMERA_H__
#define __BSP_CAMERA_H__

#include "bsp_config.h"

typedef struct {
    uint16_t x;
    uint16_t y;
    uint8_t  updated;
    uint32_t last_tick;
} Camera_Data;

extern Camera_Data g_camera;

void Camera_Init(void);
void Camera_ParseLine(const char *line);
uint8_t Camera_DataReady(void);

#endif

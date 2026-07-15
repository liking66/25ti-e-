/**
 ******************************************************************************
 * @file    bsp_tracking.h
 * @brief   八路循迹模块 (GPIO 输入读取)
 * @note    引脚: 见 bsp_config.h
 *          D1=OUT1(PB24) ... D8=OUT8(PB17), D4/D5=中间
 ******************************************************************************
 */
#ifndef __BSP_TRACKING_H__
#define __BSP_TRACKING_H__

#include "bsp_config.h"

typedef struct {
    uint8_t d1, d2, d3, d4, d5, d6, d7, d8;
    uint8_t is_center;
    uint8_t line_lost;
} Tracking_Data;

void Tracking_Init(void);
void Tracking_Read(Tracking_Data *data);

#endif

/**
 ******************************************************************************
 * @file    bsp_pid.h
 * @brief   PID 控制器头文件 (平台无关)
 ******************************************************************************
 */
#ifndef __BSP_PID_H__
#define __BSP_PID_H__

#include "bsp_config.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { PID_POSITION = 0, PID_INCREMENTAL } PID_Mode;

typedef struct {
    PID_Mode mode;
    float Kp, Ki, Kd;
    float target, current;
    float err, err_last, err_prev;
    float integral, integral_max, integral_sep;
    float output, output_max, output_min;
    float dead_zone;
} PID_Controller;

void PID_Init(PID_Controller *pid, PID_Mode mode,
              float Kp, float Ki, float Kd,
              float integral_max, float output_max, float output_min);
void PID_SetTarget(PID_Controller *pid, float target);
void PID_SetParam(PID_Controller *pid, float Kp, float Ki, float Kd);
float PID_Calculate(PID_Controller *pid, float current);
void PID_Clear(PID_Controller *pid);

#ifdef __cplusplus
}
#endif
#endif

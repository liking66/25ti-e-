/**
 ******************************************************************************
 * @file    bsp_pid.c
 * @brief   PID 控制器实现 (平台无关, 从 STM32 直接移植)
 ******************************************************************************
 */
#include "bsp_pid.h"
#include <string.h>
#include <math.h>

void PID_Init(PID_Controller *pid, PID_Mode mode,
              float Kp, float Ki, float Kd,
              float integral_max, float output_max, float output_min)
{
    if (pid == NULL) return;
    memset(pid, 0, sizeof(PID_Controller));
    pid->mode = mode;
    pid->Kp = Kp; pid->Ki = Ki; pid->Kd = Kd;
    pid->integral_max = integral_max;
    pid->integral_sep = output_max * 0.7f;
    pid->output_max = output_max;
    pid->output_min = output_min;
    pid->dead_zone = 0.0f;
}

void PID_SetTarget(PID_Controller *pid, float target)
{
    if (pid != NULL) pid->target = target;
}

void PID_SetParam(PID_Controller *pid, float Kp, float Ki, float Kd)
{
    if (pid != NULL) { pid->Kp = Kp; pid->Ki = Ki; pid->Kd = Kd; }
}

float PID_Calculate(PID_Controller *pid, float current)
{
    if (pid == NULL) return 0.0f;
    pid->current = current;
    pid->err = pid->target - pid->current;
    if (fabsf(pid->err) < pid->dead_zone) pid->err = 0.0f;

    if (pid->mode == PID_POSITION) {
        float p_out = pid->Kp * pid->err;
        if (fabsf(pid->err) <= pid->integral_sep) {
            pid->integral += pid->err;
            if (pid->integral > pid->integral_max) pid->integral = pid->integral_max;
            else if (pid->integral < -pid->integral_max) pid->integral = -pid->integral_max;
        } else { pid->integral = 0.0f; }
        float i_out = pid->Ki * pid->integral;
        float d_out = pid->Kd * (pid->err - pid->err_last);
        pid->output = p_out + i_out + d_out;
        pid->err_prev = pid->err_last;
        pid->err_last = pid->err;
    } else {
        float inc = pid->Kp * (pid->err - pid->err_last)
                  + pid->Ki * pid->err
                  + pid->Kd * (pid->err - 2.0f * pid->err_last + pid->err_prev);
        pid->output += inc;
        pid->err_prev = pid->err_last;
        pid->err_last = pid->err;
    }

    if (pid->output > pid->output_max) pid->output = pid->output_max;
    else if (pid->output < pid->output_min) pid->output = pid->output_min;
    return pid->output;
}

void PID_Clear(PID_Controller *pid)
{
    if (pid != NULL) {
        pid->err = 0.0f; pid->err_last = 0.0f; pid->err_prev = 0.0f;
        pid->integral = 0.0f; pid->output = 0.0f;
    }
}

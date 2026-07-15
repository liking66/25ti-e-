/**
 ******************************************************************************
 * @file    bsp_params.h
 * @brief   可调参数 + 按键调节 (MSPM0 无 Flash EEPROM, 使用默认值)
 ******************************************************************************
 */
#ifndef __BSP_PARAMS_H__
#define __BSP_PARAMS_H__

#include "bsp_config.h"

enum {
    PARAM_KP = 0, PARAM_KI, PARAM_KD,
    PARAM_BASE_SPD, PARAM_TURN_SPD,
    PARAM_SERVO_MID, PARAM_MAX_ANGLE,
    PARAM_ACCEL, PARAM_TRACK_MODE,
    PARAM_SAVE,
    PARAM_COUNT
};

typedef struct {
    const char *name;
    int32_t    *value;
    int32_t    min;
    int32_t    max;
    int32_t    step;
} ParamDef;

typedef enum { MODE_STANDBY = 0, MODE_AUTO = 1 } SysMode;

void Params_Init(void);
void Params_HandleKey(uint8_t key);
void Params_Display(void);
SysMode Params_GetMode(void);
void Params_Save(void);

extern int32_t p_kp, p_ki, p_kd;
extern int32_t p_base_spd, p_turn_spd;
extern int32_t p_servo_mid, p_max_angle;
extern int32_t p_accel, p_track_mode;

#endif

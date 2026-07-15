/**
 ******************************************************************************
 * @file    bsp_isr.c
 * @brief   MSPM0G3507 中断服务程序
 * @note    GPIOB (编码器B), USART3 (摄像头)
 *          SysTick 在 bsp_init.c 中定义
 ******************************************************************************
 */
#include "bsp_config.h"
#include "bsp_encoder.h"
#include "bsp_uart.h"

/* 外部引用: 滴答计数器 */
extern volatile uint32_t g_systick_ms;

/* ======================== USART3 摄像头 RX ======================== */
/*
 * 需要在 NVIC 中使能 USART3 中断，并在启动文件中添加向量。
 * 
 * void USART3_IRQHandler(void) {
 *     if (DL_UART_isInterruptPending(CONFIG_UART3_CAMERA_INST)) {
 *         uint8_t data = DL_UART_receiveDataBlocking(CONFIG_UART3_CAMERA_INST);
 *         cam_rx_buf[cam_rx_head] = data;
 *         cam_rx_head = (cam_rx_head + 1) % CAMERA_RX_BUF_SIZE;
 *     }
 * }
 */

/* ======================== GPIOB 电机B编码器中断 ======================== */
/* 
 * PB4(ENC2_A), PB5(ENC2_B) 双边沿中断
 * 需在 SysConfig 中配置 GPIO 中断
 *
 * void GROUP1_IRQHandler(void) {
 *     uint8_t a = BSP_GPIO_Read(ENC2_A_PORT, ENC2_A_PIN);
 *     uint8_t b = BSP_GPIO_Read(ENC2_B_PORT, ENC2_B_PIN);
 *     uint8_t state = (a ? 2 : 0) | (b ? 1 : 0);
 *     
 *     static const int8_t enc_table[4][4] = {
 *         { 0,-1, 1, 0},
 *         { 1, 0, 0,-1},
 *         {-1, 0, 0, 1},
 *         { 0, 1,-1, 0}
 *     };
 *     extern volatile int32_t g_encB_count;
 *     extern volatile uint8_t g_encB_last;
 *     g_encB_count += enc_table[g_encB_last][state];
 *     g_encB_last = state;
 *     
 *     DL_GPIO_clearInterruptStatus(ENC2_A_PORT, ENC2_A_PIN | ENC2_B_PIN);
 * }
 */

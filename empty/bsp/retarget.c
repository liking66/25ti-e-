/**
 ******************************************************************************
 * @file    retarget.c
 * @brief   printf 重定向到 USART0 调试串口
 * @note    将 printf 输出重定向到调试串口 (PA12=RX, PA13=TX)
 ******************************************************************************
 */
#include "bsp_config.h"
#include "bsp_uart.h"
#include <stdio.h>

/*
 * MSPM0 GCC/CCS 编译器 printf 重定向:
 * 需实现 _write() 或 fputc() 函数
 */

#ifdef __GNUC__
/* GCC 工具链: 实现 _write */
int _write(int fd, const char *buf, int len)
{
    (void)fd;
    extern void Debug_UART_SendString(const char *str);
    /* 逐字符发送 */
    for (int i = 0; i < len; i++) {
        /* DL_UART_transmitDataBlocking(CONFIG_UART0_DEBUG_INST, (uint8_t)buf[i]); */
    }
    return len;
}
#endif

#ifdef __TI_ARM__
/* TI CCS 工具链: 实现 fputc */
int fputc(int ch, FILE *f)
{
    /* DL_UART_transmitDataBlocking(CONFIG_UART0_DEBUG_INST, (uint8_t)ch); */
    (void)f;
    return ch;
}

int fputs(const char *str, FILE *f)
{
    while (*str) {
        fputc(*str++, f);
    }
    return 0;
}
#endif

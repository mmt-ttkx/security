#ifndef __BLUETOOTH_H
#define __BLUETOOTH_H

#include <stdint.h>

/* JDY-24M 蓝牙(BLE5.0)收发驱动 —— 基于 USART2，直接操作寄存器
 * ---------------------------------------------------------------------------
 * 说明：
 *   本 CubeMX 工程未启用 HAL 的 UART 模块（缺少 stm32f1xx_hal_uart.c，
 *   stm32f1xx_hal_conf.h 里 HAL_UART_MODULE_ENABLED 被注释掉），
 *   因此这里与 MQ2/Flame 一样直接配置寄存器，不改动任何生成文件。
 *
 * 接线（模块 <-> 单片机，注意 RX/TX 要交叉）：
 *   模块 TXD -> PA3 (USART2_RX)   模块发出的数据由 PA3 收进来
 *   模块 RXD -> PA2 (USART2_TX)   单片机从 PA2 发数据给模块
 *   模块 VCC -> 3.3V （切勿接 5V，JDY-24M 供电范围 1.9~3.6V！）
 *   模块 GND -> GND  （必须共地）
 *
 * 通信参数：8 数据位 / 无校验 / 1 停止位，波特率 9600
 *   （JDY-24M 出厂默认 9600；本工程 PCLK1=36MHz，BRR=36000000/9600=3750）
 *
 * 用法：手机端用 BLE 调试 APP 连上模块后，向透传特征 FFE1 收发数据；
 *   模块把 FFE1 的数据从串口给到 PA3，把单片机经 PA2 发来的数据经 FFE1 回传手机。
 *   若模块出厂在 MESH(ROLE5) 模式连不上，需先用 AT 指令切到 ROLE0 从机透传。
 */

void    BT_Init(void);                 /* 初始化 USART2（PA2=TX, PA3=RX）与引脚 */

void    BT_SendByte(uint8_t byte);     /* 阻塞发送 1 字节 */
void    BT_SendString(const char *str);/* 阻塞发送以 '\0' 结尾的字符串 */
void    BT_SendNumber(uint32_t num);   /* 以十进制文本发送一个无符号整数（无前导0） */

uint8_t BT_Available(void);            /* 是否收到 1 字节：1=有数据可读，0=无 */
uint8_t BT_ReadByte(void);             /* 读取已收到的 1 字节（需先判断 BT_Available） */

#endif

#ifndef __BUZZER_H
#define __BUZZER_H

#include <stdint.h>

/* 蜂鸣器驱动
 * 接线：蜂鸣器（有源蜂鸣器/蜂鸣器模块）信号端接 PA6，VCC/GND 接电源。
 *       PA6 配置为推挽输出，输出高电平 -> 蜂鸣器发声，低电平 -> 停止。
 *
 * 说明：
 *   1. 本驱动按“高电平触发发声”设计（常见的有源蜂鸣器模块/三极管驱动电路）。
 *      若你的模块是“低电平触发”，把 BUZZER_ACTIVE_HIGH 改成 0 即可。
 *   2. 本工程里与报警 LED 联动：LED 亮时蜂鸣器同步发声，实现声光报警。
 */

/* 蜂鸣器触发极性：1=高电平发声（默认），0=低电平发声 */
#define BUZZER_ACTIVE_HIGH  1

void Buzzer_Init(void);          /* 初始化：PA6 配置为推挽输出，初始静音 */
void Buzzer_On(void);            /* 发声 */
void Buzzer_Off(void);           /* 静音 */
void Buzzer_Toggle(void);        /* 翻转当前状态（用于间歇鸣叫） */
void Buzzer_Set(uint8_t on);     /* on!=0 发声，on==0 静音 */

#endif

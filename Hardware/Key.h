#ifndef __KEY_H
#define __KEY_H

#include <stdint.h>

/* 独立按键驱动
 * 接线：按键一端接 PA11，另一端接 GND。
 *       PA11 内部配置为上拉输入：未按下=高电平(1)，按下=低电平(0)。
 *
 * 用法：在主循环里周期性调用 Key_Scan()，它在“按下后再松开”的那一刻
 *       返回一次 1（其余时刻返回 0），适合用来做“按一下切换一次”的逻辑。
 */

void    Key_Init(void);   /* 初始化 PA11 为上拉输入 */
uint8_t Key_Scan(void);   /* 检测按键：完成一次“按下-松开”返回1，否则返回0 */

/* 第二个按键（KEY2）：接 PA12，另一端接 GND，内部上拉，用法同上。
 * 本工程里用于”进入/退出历史查询界面”。 */
void    Key2_Init(void);  /* 初始化 PA12 为上拉输入 */
uint8_t Key2_Scan(void);  /* 检测 KEY2：完成一次”按下-松开”返回1，否则返回0 */

/* 第三个按键（KEY3）：接 PA15，另一端接 GND，内部上拉。
 * 历史界面下往前翻页（查看较新记录）。 */
void    Key3_Init(void);  /* 初始化 PA15 为上拉输入 */
uint8_t Key3_Scan(void);  /* 检测 KEY3：完成一次”按下-松开”返回1，否则返回0 */

/* 第四个按键（KEY4）：接 PB3，另一端接 GND，内部上拉。
 * 历史界面下往后翻页（查看较旧记录）。 */
void    Key4_Init(void);  /* 初始化 PB3 为上拉输入 */
uint8_t Key4_Scan(void);  /* 检测 KEY4：完成一次”按下-松开”返回1，否则返回0 */

#endif

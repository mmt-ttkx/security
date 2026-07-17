#ifndef __FLAME_H
#define __FLAME_H

#include <stdint.h>

/* 火焰传感器驱动
 * 原理：黑色管状红外接收器件对火焰发出的 760~1100nm 红外光敏感，
 *       火焰越强/越近，接收到的红外越强，AO 输出电压变化越明显。
 * 接线：
 *   AO -> PB0  (ADC1_IN8)  模拟输出，接 ADC 读取火焰光谱强度
 *   DO -> PB12             数字输出，超过模块电位器阈值时输出低电平(0)
 *   VCC -> 3.3V/5V   GND -> GND
 *
 * 注意：AO 与 MQ-2 的 AO 共用 ADC1（分别是通道8、通道9），
 *       两个驱动读取时都会在转换前重新指定通道，可安全共存。
 */

/* 软件报警阈值（原始ADC值，范围0~4095）
 * 本模块 AO 为“有火时电压降低”，故约定：读数【低于】此值即判定为“检测到火焰”。
 * 标定方法：无火时记下 AO 读数(较高)，用打火机/火焰靠近记下读数(较低)，
 * 取两者中间值作为阈值。默认 1500 仅供参考，请按实测调整。 */
#define FLAME_ALARM_THRESHOLD   2000

void     Flame_Init(void);      /* 初始化 ADC(PB0) 与数字输入(PB12) */
uint16_t Flame_GetADC(void);    /* 读取 AO 原始ADC值，0~4095，越大火焰越强 */
uint8_t  Flame_GetDigital(void);/* 读取 DO：1=检测到火焰(DO为低)，0=无火焰 */

#endif

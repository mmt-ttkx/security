#ifndef __MQ2_H
#define __MQ2_H

#include <stdint.h>

/* MQ-2 烟雾传感器驱动
 * 接线：
 *   AOUT -> [10k] -> PB1，且该节点再经 [10k] -> GND（1:2 分压）
 *           因此 PB1 电压 = AOUT/2，把最高5V的AOUT降到<=2.5V，
 *           保护3.3V的ADC引脚。ADC读到的是"实际电压的一半"刻度。
 *   AOUT 节点 -> PB1  (ADC1_IN9)  读取烟雾浓度
 *   DOUT -> PB10                  数字输出，超硬件阈值时输出低电平
 *   VCC  -> 5V   GND -> GND
 */

/* 软件报警阈值（原始ADC值，范围0~4095）
 * 该值需根据实际环境标定：洁净空气下读数偏低，
 * 烟雾/可燃气体浓度升高时读数增大，超过此值即判定为超标。 */
#define MQ2_ALARM_THRESHOLD   1200

void     MQ2_Init(void);        /* 初始化ADC与引脚 */
uint16_t MQ2_GetADC(void);      /* 读取原始ADC值，0~4095，反映烟雾浓度 */
uint8_t  MQ2_GetDigital(void);  /* 读取DOUT：1=超硬件阈值(DOUT低)，0=正常 */

#endif

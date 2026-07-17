#include "main.h"      /* 提供 CMSIS 寄存器定义：GPIOB、RCC 等 */
#include "PIR.h"

#define PIR_PIN   11u    /* HC-SR501 的 OUT 接 PB11 */

/**
  * @brief  人体红外感应模块初始化：PB11 配置为浮空输入
  * @param  无
  * @retval 无
  * @note   OUT 由模块内部主动输出高/低电平，MCU 侧无需上下拉，用浮空输入即可。
  */
void PIR_Init(void)
{
	/* 开启 GPIOB 时钟 */
	RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

	/* PB11 属于 CRH，位偏移 (11-8)*4=12，配置为浮空输入：CNF=01, MODE=00 -> 0x4 */
	GPIOB->CRH &= ~(0xFu << ((PIR_PIN - 8) * 4));
	GPIOB->CRH |=  (0x4u << ((PIR_PIN - 8) * 4));
}

/**
  * @brief  读取人体感应状态
  * @param  无
  * @retval 1=检测到人体活动（OUT为高电平）；0=无人（OUT为低电平）
  */
uint8_t PIR_GetStatus(void)
{
	return (GPIOB->IDR & (1u << PIR_PIN)) ? 1u : 0u;
}

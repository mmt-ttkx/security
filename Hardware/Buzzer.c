#include "main.h"      /* 提供 CMSIS 寄存器定义：GPIOA、RCC 等 */
#include "Buzzer.h"

#define BUZZER_PIN   6u    /* 蜂鸣器接 PA6 */

/**
  * @brief  蜂鸣器初始化：PA6 配置为推挽输出，初始静音
  * @param  无
  * @retval 无
  */
void Buzzer_Init(void)
{
	/* 开启 GPIOA 时钟 */
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

	/* PA6 属于 CRL，位偏移 6*4=24，配置为推挽输出(2MHz)：CNF=00, MODE=10 -> 0x2 */
	GPIOA->CRL &= ~(0xFu << (BUZZER_PIN * 4));
	GPIOA->CRL |=  (0x2u << (BUZZER_PIN * 4));

	Buzzer_Off();          /* 上电先静音 */
}

/**
  * @brief  蜂鸣器发声
  * @param  无
  * @retval 无
  */
void Buzzer_On(void)
{
#if BUZZER_ACTIVE_HIGH
	GPIOA->BSRR = (1u << BUZZER_PIN);            /* 置高 -> 发声 */
#else
	GPIOA->BSRR = (1u << (BUZZER_PIN + 16u));    /* 置低 -> 发声 */
#endif
}

/**
  * @brief  蜂鸣器静音
  * @param  无
  * @retval 无
  */
void Buzzer_Off(void)
{
#if BUZZER_ACTIVE_HIGH
	GPIOA->BSRR = (1u << (BUZZER_PIN + 16u));    /* 置低 -> 静音 */
#else
	GPIOA->BSRR = (1u << BUZZER_PIN);            /* 置高 -> 静音 */
#endif
}

/**
  * @brief  翻转蜂鸣器当前状态（用于报警时的间歇鸣叫）
  * @param  无
  * @retval 无
  */
void Buzzer_Toggle(void)
{
	GPIOA->ODR ^= (1u << BUZZER_PIN);
}

/**
  * @brief  按开关量设置蜂鸣器
  * @param  on 非0=发声，0=静音
  * @retval 无
  */
void Buzzer_Set(uint8_t on)
{
	if (on) { Buzzer_On(); }
	else    { Buzzer_Off(); }
}

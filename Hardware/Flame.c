#include "main.h"      /* 提供 CMSIS 寄存器定义：ADC1、GPIOB、RCC 等 */
#include "Flame.h"

/*----------------------------------------------------------------------------*/
/* 说明：                                                                       */
/*   本 CubeMX 工程未启用 HAL 的 ADC 模块（缺少 stm32f1xx_hal_adc.c），          */
/*   因此这里与 MQ2 一样，直接操作寄存器配置 ADC1，不改动任何生成文件。          */
/*                                                                             */
/*   AO -> PB0  = ADC1_IN8（模拟输入）                                          */
/*   DO -> PB12 = 上拉数字输入                                                  */
/*                                                                             */
/*   ADC1 由本驱动或 MQ2 驱动其中之一完成一次上电+校准即可（用 ADON 位判断），   */
/*   之后每次读取都会在转换前重新指定通道，实现两路模拟量共用 ADC1。            */
/*----------------------------------------------------------------------------*/

#define FLAME_ADC_CHANNEL   8u        /* PB0 对应 ADC1 通道8 */
#define FLAME_DOUT_PIN      12u       /* DO 接 PB12 */

/**
  * @brief  火焰传感器初始化：配置 ADC1（PB0）与数字输入（PB12）
  * @param  无
  * @retval 无
  */
void Flame_Init(void)
{
	/* 1. 开启时钟：GPIOB、ADC1 */
	RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_ADC1EN;

	/* 2. PB0 配置为模拟输入（CNF=00, MODE=00） */
	GPIOB->CRL &= ~(0xFu << (0 * 4));

	/* 3. PB12 配置为上拉输入（CNF=10, MODE=00），读取 DO */
	GPIOB->CRH &= ~(0xFu << ((FLAME_DOUT_PIN - 8) * 4));
	GPIOB->CRH |=  (0x8u << ((FLAME_DOUT_PIN - 8) * 4)); /* CNF=10：带上下拉输入 */
	GPIOB->ODR |=  (1u << FLAME_DOUT_PIN);               /* ODR置1 -> 上拉 */

	/* 4. 通道8 采样时间设为最长 239.5 周期，读数更稳 */
	ADC1->SMPR2 |= (0x7u << (FLAME_ADC_CHANNEL * 3));

	/* 5. 若 ADC1 尚未上电（例如 MQ2_Init 未先执行），在此完成一次基本配置+校准 */
	if (!(ADC1->CR2 & ADC_CR2_ADON))
	{
		RCC->CFGR &= ~RCC_CFGR_ADCPRE;
		RCC->CFGR |=  RCC_CFGR_ADCPRE_1;               /* PCLK2/6 = 12MHz */
		ADC1->CR1  = 0;                                /* 非扫描、独立模式 */
		ADC1->CR2  = 0;
		ADC1->CR2 |= ADC_CR2_EXTSEL;                   /* EXTSEL=111：软件触发 */
		ADC1->CR2 |= ADC_CR2_EXTTRIG;                  /* 允许规则通道触发 */
		ADC1->SQR1 = 0;                                /* 规则序列长度=1 */
		ADC1->CR2 |= ADC_CR2_ADON;                     /* 开启 ADC */
		for (volatile uint32_t i = 0; i < 10000; i++); /* 等待稳定 */
		ADC1->CR2 |= ADC_CR2_RSTCAL;                   /* 复位校准 */
		while (ADC1->CR2 & ADC_CR2_RSTCAL);
		ADC1->CR2 |= ADC_CR2_CAL;                      /* 开始校准 */
		while (ADC1->CR2 & ADC_CR2_CAL);
	}
}

/**
  * @brief  读取一次 AO 的原始 ADC 值
  * @param  无
  * @retval 0~4095，值越大表示火焰红外越强
  */
uint16_t Flame_GetADC(void)
{
	ADC1->SQR3 = FLAME_ADC_CHANNEL;                    /* 转换前重新指定为通道8 */
	ADC1->CR2 |= ADC_CR2_SWSTART;                      /* 软件启动一次转换 */
	while (!(ADC1->SR & ADC_SR_EOS));                  /* 等待转换完成(EOS, bit1) */
	return (uint16_t)(ADC1->DR & 0x0FFF);              /* 12位右对齐结果 */
}

/**
  * @brief  读取 DO 数字输出状态
  * @param  无
  * @retval 1=检测到火焰(DO为低)，0=无火焰
  */
uint8_t Flame_GetDigital(void)
{
	return (GPIOB->IDR & (1u << FLAME_DOUT_PIN)) ? 0u : 1u;
}

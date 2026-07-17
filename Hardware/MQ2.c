#include "main.h"      /* 提供 CMSIS 寄存器定义：ADC1、GPIOB、RCC 等 */
#include "MQ2.h"

/*----------------------------------------------------------------------------*/
/* 说明：                                                                       */
/*   本 CubeMX 工程未启用 HAL 的 ADC 模块（缺少 stm32f1xx_hal_adc.c，且         */
/*   HAL_ADC_MODULE_ENABLED 未定义），因此这里直接操作寄存器配置 ADC1，          */
/*   无需改动任何 CubeMX 生成的文件。                                            */
/*                                                                             */
/*   AOUT -> PB1  = ADC1_IN9（模拟输入）                                         */
/*   DOUT -> PB10 = 上拉数字输入                                                 */
/*----------------------------------------------------------------------------*/

#define MQ2_ADC_CHANNEL   9u        /* PB1 对应 ADC1 通道9 */
#define MQ2_DOUT_PIN      10u       /* DOUT 接 PB10 */

/**
  * @brief  MQ-2 初始化：配置 ADC1（PB1）与数字输入（PB10）
  * @param  无
  * @retval 无
  */
void MQ2_Init(void)
{
	/* 1. 开启时钟：GPIOB、ADC1 */
	RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_ADC1EN;

	/* 2. ADC 时钟分频：PCLK2(72MHz)/6 = 12MHz（不超过 14MHz 上限） */
	RCC->CFGR &= ~RCC_CFGR_ADCPRE;
	RCC->CFGR |=  RCC_CFGR_ADCPRE_1;                    /* 0b10 = 6分频 */

	/* 3. PB1 配置为模拟输入（CNF=00, MODE=00） */
	GPIOB->CRL &= ~(0xFu << (1 * 4));

	/* 4. PB10 配置为上拉输入（CNF=10, MODE=00），读取 DOUT */
	GPIOB->CRH &= ~(0xFu << ((MQ2_DOUT_PIN - 8) * 4));
	GPIOB->CRH |=  (0x8u << ((MQ2_DOUT_PIN - 8) * 4)); /* CNF=10：带上下拉输入 */
	GPIOB->ODR |=  (1u << MQ2_DOUT_PIN);               /* ODR置1 -> 上拉 */

	/* 5. ADC1 基本配置：独立模式、单通道、软件触发 */
	ADC1->CR1  = 0;                                    /* 非扫描、独立模式 */
	ADC1->CR2  = 0;
	ADC1->CR2 |= ADC_CR2_EXTSEL;                       /* EXTSEL=111：软件触发(SWSTART) */
	ADC1->CR2 |= ADC_CR2_EXTTRIG;                      /* 允许规则通道触发 */
	ADC1->SQR1 = 0;                                    /* 规则序列长度=1 */
	ADC1->SQR3 = MQ2_ADC_CHANNEL;                      /* 序列第1个转换为通道9 */

	/* 采样时间取最长 239.5 周期，适应传感器高输出阻抗，读数更稳 */
	ADC1->SMPR2 |= (0x7u << (MQ2_ADC_CHANNEL * 3));

	/* 6. 上电并自校准 */
	ADC1->CR2 |= ADC_CR2_ADON;                         /* 开启 ADC */
	for (volatile uint32_t i = 0; i < 10000; i++);     /* 等待稳定 */
	ADC1->CR2 |= ADC_CR2_RSTCAL;                       /* 复位校准 */
	while (ADC1->CR2 & ADC_CR2_RSTCAL);
	ADC1->CR2 |= ADC_CR2_CAL;                          /* 开始校准 */
	while (ADC1->CR2 & ADC_CR2_CAL);
}

/**
  * @brief  读取一次 AOUT 的原始 ADC 值
  * @param  无
  * @retval 0~4095，值越大表示烟雾/可燃气体浓度越高
  */
uint16_t MQ2_GetADC(void)
{
	ADC1->SQR3 = MQ2_ADC_CHANNEL;                      /* 转换前重新指定为通道9，兼容多通道共用ADC1 */
	ADC1->CR2 |= ADC_CR2_SWSTART;                      /* 软件启动一次转换 */
	while (!(ADC1->SR & ADC_SR_EOS));                  /* 等待转换完成(EOC/EOS, bit1) */
	return (uint16_t)(ADC1->DR & 0x0FFF);              /* 12位右对齐结果 */
}

/**
  * @brief  读取 DOUT 数字输出状态
  * @param  无
  * @retval 1=超过模块硬件阈值(DOUT为低)，0=正常
  */
uint8_t MQ2_GetDigital(void)
{
	return (GPIOB->IDR & (1u << MQ2_DOUT_PIN)) ? 0u : 1u;
}

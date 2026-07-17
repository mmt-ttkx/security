#include "main.h"      /* 提供 CMSIS 寄存器定义：GPIOA、RCC 等 */
#include "Key.h"

#define KEY_PIN   11u    /* 按键接 PA11 */
#define KEY2_PIN  12u    /* 第二个按键接 PA12 */
#define KEY3_PIN  15u    /* 第三个按键接 PA15（原JTDI，已由HAL MSP禁用JTAG） */
#define KEY4_PIN  3u     /* 第四个按键接 PB3 （原JTDO，已由HAL MSP禁用JTAG） */

/**
  * @brief  按键初始化：PA11 配置为上拉输入
  * @param  无
  * @retval 无
  */
void Key_Init(void)
{
	/* 开启 GPIOA 时钟 */
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

	/* PA11（属于 CRH，位偏移 (11-8)*4=12）配置为上拉输入：CNF=10, MODE=00 */
	GPIOA->CRH &= ~(0xFu << ((KEY_PIN - 8) * 4));
	GPIOA->CRH |=  (0x8u << ((KEY_PIN - 8) * 4));   /* CNF=10：带上下拉输入 */
	GPIOA->ODR |=  (1u << KEY_PIN);                 /* ODR置1 -> 上拉，未按下读到高电平 */
}

/**
  * @brief  扫描按键，检测一次完整的"按下-松开"动作
  * @param  无
  * @retval 1=本次调用检测到按键刚被松开（按下后释放）；0=无事件
  * @note   建议在主循环里以一定间隔（如几十~200ms）周期调用，
  *         该间隔本身即起到消抖作用，故内部不再额外延时。
  */
uint8_t Key_Scan(void)
{
	static uint8_t prev = 1;                        /* 上次电平，1=松开(默认) */
	uint8_t cur   = (GPIOA->IDR & (1u << KEY_PIN)) ? 1u : 0u; /* 1=松开, 0=按下 */
	uint8_t event = 0;

	if (prev == 0u && cur == 1u)                    /* 上次按下、这次松开 -> 触发 */
	{
		event = 1u;
	}
	prev = cur;
	return event;
}

/**
  * @brief  第二个按键初始化：PA12 配置为上拉输入
  * @param  无
  * @retval 无
  */
void Key2_Init(void)
{
	/* 开启 GPIOA 时钟（与 KEY1 同一端口，重复置位无副作用） */
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

	/* PA12（属于 CRH，位偏移 (12-8)*4=16）配置为上拉输入：CNF=10, MODE=00 */
	GPIOA->CRH &= ~(0xFu << ((KEY2_PIN - 8) * 4));
	GPIOA->CRH |=  (0x8u << ((KEY2_PIN - 8) * 4));   /* CNF=10：带上下拉输入 */
	GPIOA->ODR |=  (1u << KEY2_PIN);                 /* ODR置1 -> 上拉，未按下读到高电平 */
}

/**
  * @brief  扫描第二个按键，检测一次完整的"按下-松开"动作
  * @param  无
  * @retval 1=本次调用检测到 KEY2 刚被松开；0=无事件
  */
uint8_t Key2_Scan(void)
{
	static uint8_t prev = 1;                        /* 上次电平，1=松开(默认) */
	uint8_t cur   = (GPIOA->IDR & (1u << KEY2_PIN)) ? 1u : 0u; /* 1=松开, 0=按下 */
	uint8_t event = 0;

	if (prev == 0u && cur == 1u)                    /* 上次按下、这次松开 -> 触发 */
	{
		event = 1u;
	}
	prev = cur;
	return event;
}

/**
  * @brief  第三个按键初始化：PA15 配置为上拉输入
  * @param  无
  * @retval 无
  * @note   JTAG 已在 HAL_MspInit 中通过 __HAL_AFIO_REMAP_SWJ_NOJTAG() 禁用，
  *         此处不再重复操作 AFIO 寄存器。
  */
void Key3_Init(void)
{
	/* 开启 GPIOA 时钟（与 KEY1/KEY2 同一端口，重复置位无副作用） */
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

	/* PA15（属于 CRH，位偏移 (15-8)*4=28）配置为上拉输入：CNF=10, MODE=00 */
	GPIOA->CRH &= ~(0xFu << ((KEY3_PIN - 8) * 4));
	GPIOA->CRH |=  (0x8u << ((KEY3_PIN - 8) * 4));   /* CNF=10：带上下拉输入 */
	GPIOA->ODR |=  (1u << KEY3_PIN);                 /* ODR置1 -> 上拉，未按下读到高电平 */
}

/**
  * @brief  扫描第三个按键，检测一次完整的"按下-松开"动作
  * @param  无
  * @retval 1=本次调用检测到 KEY3 刚被松开；0=无事件
  */
uint8_t Key3_Scan(void)
{
	static uint8_t prev = 1;                               /* 上次电平，1=松开(默认) */
	uint8_t cur   = (GPIOA->IDR & (1u << KEY3_PIN)) ? 1u : 0u; /* 1=松开, 0=按下 */
	uint8_t event = 0;

	if (prev == 0u && cur == 1u)                           /* 上次按下、这次松开 -> 触发 */
	{
		event = 1u;
	}
	prev = cur;
	return event;
}

/**
  * @brief  第四个按键初始化：PB3 配置为上拉输入
  * @param  无
  * @retval 无
  * @note   JTAG 已在 HAL_MspInit 中通过 __HAL_AFIO_REMAP_SWJ_NOJTAG() 禁用，
  *         此处不再重复操作 AFIO 寄存器。
  */
void Key4_Init(void)
{
	/* 开启 GPIOB 时钟 */
	RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

	/* PB3（属于 CRL，位偏移 3*4=12）配置为上拉输入：CNF=10, MODE=00 */
	GPIOB->CRL &= ~(0xFu << (KEY4_PIN * 4));
	GPIOB->CRL |=  (0x8u << (KEY4_PIN * 4));   /* CNF=10：带上下拉输入 */
	GPIOB->ODR |=  (1u << KEY4_PIN);           /* ODR置1 -> 上拉，未按下读到高电平 */
}

/**
  * @brief  扫描第四个按键，检测一次完整的"按下-松开"动作
  * @param  无
  * @retval 1=本次调用检测到 KEY4 刚被松开；0=无事件
  */
uint8_t Key4_Scan(void)
{
	static uint8_t prev = 1;                               /* 上次电平，1=松开(默认) */
	uint8_t cur   = (GPIOB->IDR & (1u << KEY4_PIN)) ? 1u : 0u; /* 1=松开, 0=按下 */
	uint8_t event = 0;

	if (prev == 0u && cur == 1u)                           /* 上次按下、这次松开 -> 触发 */
	{
		event = 1u;
	}
	prev = cur;
	return event;
}

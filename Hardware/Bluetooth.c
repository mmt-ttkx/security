#include "main.h"       /* 提供 CMSIS 寄存器定义：USART2、GPIOA、RCC 等 */
#include "Bluetooth.h"

/*----------------------------------------------------------------------------*/
/* JDY-24M 蓝牙模块驱动实现（USART2，寄存器直控）                              */
/*   TX(模块) -> PA3 = USART2_RX                                               */
/*   RX(模块) -> PA2 = USART2_TX                                               */
/*   USART2 挂在 APB1 上，本工程 PCLK1 = 36MHz。                                */
/*----------------------------------------------------------------------------*/

/**
  * @brief  蓝牙(USART2)初始化：配置 PA2/PA3 与串口参数（9600,8N1）
  * @param  无
  * @retval 无
  */
void BT_Init(void)
{
	/* 1. 开启时钟：GPIOA、AFIO（APB2）与 USART2（APB1） */
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

	/* 2. PA2 = USART2_TX：复用推挽输出，50MHz -> CNF=10,MODE=11 = 0xB */
	GPIOA->CRL &= ~(0xFu << (2 * 4));
	GPIOA->CRL |=  (0xBu << (2 * 4));

	/* 3. PA3 = USART2_RX：浮空输入 -> CNF=01,MODE=00 = 0x4 */
	GPIOA->CRL &= ~(0xFu << (3 * 4));
	GPIOA->CRL |=  (0x4u << (3 * 4));

	/* 4. 波特率：BRR = PCLK1 / 波特率 = 36000000 / 9600 = 3750 */
	USART2->BRR = 3750u;

	/* 5. 帧格式默认 8 数据位、无校验、1 停止位（CR1.M=0, CR2/CR3 清零即可） */
	USART2->CR1 = 0;
	USART2->CR2 = 0;
	USART2->CR3 = 0;

	/* 6. 使能发送、接收，最后使能串口 */
	USART2->CR1 |= USART_CR1_TE | USART_CR1_RE;
	USART2->CR1 |= USART_CR1_UE;
}

/**
  * @brief  阻塞方式发送 1 字节
  * @param  byte 待发送的数据
  * @retval 无
  */
void BT_SendByte(uint8_t byte)
{
	while (!(USART2->SR & USART_SR_TXE));   /* 等发送数据寄存器空 */
	USART2->DR = byte;
}

/**
  * @brief  发送以 '\0' 结尾的字符串
  * @param  str 字符串指针
  * @retval 无
  */
void BT_SendString(const char *str)
{
	while (*str != '\0')
	{
		BT_SendByte((uint8_t)(*str));
		str++;
	}
}

/**
  * @brief  以十进制文本发送一个无符号整数（无前导0，0 输出 "0"）
  * @param  num 待发送的数值
  * @retval 无
  */
void BT_SendNumber(uint32_t num)
{
	char    buf[10];      /* 32位无符号最多10位十进制 */
	uint8_t i = 0;

	if (num == 0u)
	{
		BT_SendByte('0');
		return;
	}
	while (num > 0u)      /* 逐位取余，得到的是低位在前（倒序） */
	{
		buf[i++] = (char)('0' + (num % 10u));
		num /= 10u;
	}
	while (i > 0u)        /* 再倒着发出去，恢复正常顺序 */
	{
		BT_SendByte((uint8_t)buf[--i]);
	}
}

/**
  * @brief  查询是否收到 1 字节
  * @param  无
  * @retval 1=接收数据寄存器非空(有数据可读)，0=无
  */
uint8_t BT_Available(void)
{
	return (USART2->SR & USART_SR_RXNE) ? 1u : 0u;
}

/**
  * @brief  读取已收到的 1 字节（读 DR 会自动清 RXNE）
  * @param  无
  * @retval 收到的字节；调用前应先用 BT_Available() 判断是否有数据
  */
uint8_t BT_ReadByte(void)
{
	return (uint8_t)(USART2->DR & 0xFFu);
}

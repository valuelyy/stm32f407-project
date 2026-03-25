#include "./usart.h"

void usart_init(uint32_t sclk, uint32_t baudrate)
{
	RCC->AHB1ENR |= 1 << 0;
	
	GPIOA->MODER |= 2<<18;//端口复用模式
	GPIOA->MODER |= 2<<20;
	
	GPIOA->OTYPER &= ~(0<<9);//PA9推挽输出
	GPIOA->PUPDR |= 1<<0;
	
	GPIOA->AFR[1] |= 7<<4;//复用功能AF7
	GPIOA->AFR[1] |= 7<<8;
	
	RCC->APB2ENR |= 1 << 4;
	
	USART1->CR1 &= ~(1<<12);//字长8+1起始+1停止
	USART1->CR1 &= ~(1<<10);//禁止奇偶校验
	USART1->CR1 |= 1 << 3;//发送使能
	USART1->CR1 |= 1 <<2;//接收使能
	
	USART1->GTPR |= //预分频器
	//过采样
	//波特率
	USART1->CR1 |= 1 << 13;//使能
	
}
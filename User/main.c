#include "./SYSTEM/sys/sys.h"


int main(void)
{
	sys_stm32_clock_init(336, 8, 2, 7);
	
	RCC->AHB1ENR |= 1 << 5;//时钟使能
	
	GPIOF->MODER |= 1 << 18;//LED0 PF9通用输出模式
	GPIOF->OTYPER |= 0 << 9;//推挽输出
	GPIOF->OSPEEDR |= 2 << 18;//输出速度
	GPIOF->PUPDR |= 1 << 18;//上拉电阻
	GPIOF->BSRR |= 1 << 9;//置位输出1;
	GPIOF->BSRR |= 1 << 25;//复位输出0
	while(1)
	{
		//GPIOF->BSRR |= 1 << 25;//复位输出0
	}
}

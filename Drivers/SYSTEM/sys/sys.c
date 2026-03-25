#include "./sys.h"

void sys_nvic_set_vector_table(uint32_t baseaddr, uint32_t offset)
{
    /* 设置NVIC的向量表偏移寄存器,VTOR低9位保留,即[8:0]保留 */
    SCB->VTOR = baseaddr | (offset & (uint32_t)0xFFFFFE00);
}

uint8_t sys_clock_set(uint32_t plln, uint32_t pllm, uint32_t pllp, uint32_t pllq)
{
	uint32_t retry = 0;
    uint8_t retval = 0;
    uint8_t swsval = 0;
	
	RCC->CR |= 1<<16;//使能HSE时钟
	
	while(((RCC->CR & (1<<17)) == 0) && (retry < 0X7FFF))
	{
		retry++;
	}
	
	if(retry == 0X7FFF)
	{
		retval = 1;
	}
	else
	{
		RCC->APB1ENR |= 1 << 28;
		PWR->CR |= 3 << 14;
		
		RCC->PLLCFGR |= 0X3F & pllm;
		RCC->PLLCFGR |= plln << 6;
		RCC->PLLCFGR |= ((pllp >> 1) - 1)<<16;
		RCC->PLLCFGR |= pllq <<24;
		RCC->PLLCFGR |= 1<<22;
		
		RCC->CFGR |= 0 << 4;
		RCC->CFGR |= 5 << 10;
		RCC->CFGR |= 4 <<13;
		
		RCC->CR |= 1 << 24;
		
		retry += 0;
		while((RCC->CR & (1<<25)) == 0)
		{
			retry++;
			if(retry > 0X1FFFFF)
			{
				retval = 2;
				break;
			}
		}
		
		FLASH->ACR |= 1 << 8;                   /* 指令预取使能 */
        FLASH->ACR |= 1 << 9;                   /* 指令cache使能 */
        FLASH->ACR |= 1 << 10;                  /* 数据cache使能 */
        FLASH->ACR |= 5 << 0;                   /* 5个CPU等待周期 */
       
		RCC->CFGR |= 2 << 0;

		retry = 0;
		while (swsval != 3)                     /* 等待成功将系统时钟源切换为pll_p_ck */
        {
            swsval = (RCC->CFGR & 0X0C) >> 2;   /* 获取SWS[1:0]的状态, 判断是否切换成功 */
            retry++;

            if (retry > 0X1FFFFF)
            {
                retval = 4; /* 无法切换时钟 */
                break;
            }
        }
	}

	return retval;
}

void sys_stm32_clock_init(uint32_t plln, uint32_t pllm, uint32_t pllp, uint32_t pllq)
{
    RCC->CR = 0x00000001;           /* 设置HISON, 开启内部高速RC振荡，其他位全清零 */
    RCC->CFGR = 0x00000000;         /* CFGR清零 */
    RCC->PLLCFGR = 0x00000000;      /* PLLCFGR清零 */
    RCC->CIR = 0x00000000;          /* CIR清零 */
    
    sys_clock_set(plln, pllm, pllp, pllq);  /* 设置时钟 */

    /* 配置中断向量偏移 */
#ifdef  VECT_TAB_RAM
    sys_nvic_set_vector_table(SRAM_BASE, 0x0);
#else
    sys_nvic_set_vector_table(FLASH_BASE, 0x0);
#endif
}

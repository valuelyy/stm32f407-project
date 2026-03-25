#ifndef __SYS_H
#define __SYS_H

#include "stm32f4xx.h"

#if !defined  (HSE_VALUE) 
  #define HSE_VALUE    ((uint32_t)8000000)  /*!< Value of the External oscillator in Hz */
#endif /* HSE_VALUE */

#define SYS_SUPPORT_OS         1

uint8_t sys_clock_set(uint32_t plln, uint32_t pllm, uint32_t pllp, uint32_t pllq);      /* 时钟设置函数 */
void sys_stm32_clock_init(uint32_t plln, uint32_t pllm, uint32_t pllp, uint32_t pllq);  /* 系统时钟初始化函数 */
void sys_qspi_enable_memmapmode(uint8_t ftype); /* QSPI进入内存映射模式 */

void sys_nvic_set_vector_table(uint32_t baseaddr, uint32_t offset);  

#endif

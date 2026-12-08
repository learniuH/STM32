#include "stm32f10x.h"
#include "stm32f10x_conf.h"
#include "rtthread.h"

/**
 * RT-Thread 内核移植步骤
 * 1. 准备裸机工程
 * 2. 添加 RT-Thread 内核源码(src, include,libcpu, rtconfig.h)
 * 3. 添加时钟管理(Systick配置)
 * 4. 实现控制台输出(rt_hw_console_output)
 * 5. 实现动态内存管理(rt_system_heap_init)
 */

#if defined(__CC_ARM) || defined(__CLANG_ARM)
extern int Image$$RW_IRAM1$$ZI$$Limit;
#define HEAP_BEGIN ((void *)&Image$$RW_IRAM1$$ZI$$Limit)
#elif __ICCARM__
#pragma section = "CSTACK"
#define HEAP_BEGIN (__segment_end("CSTACK"))
#else
extern int __bss_end;
#define HEAP_BEGIN ((void *)&__bss_end)
#endif

#define HEAP_END    ((void *)(0x20000000 + 20 * 1024))

void *rt_heap_begin_get(void) { return HEAP_BEGIN; }
void *rt_heap_end_get(void)   { return HEAP_END; }

void SysTick_Handler(void)
{
    rt_interrupt_enter();

    rt_tick_increase();

    rt_interrupt_leave();
}

void rt_hw_console_output(const char *str);

void rt_hw_board_init(void)
{
	/* 设置中断向量表地址 */	
	NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x2000);

    SysTick_Config(SystemCoreClock / RT_TICK_PER_SECOND);

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitTypeDef gpio_init_st;
	gpio_init_st.GPIO_Mode = GPIO_Mode_Out_PP;
	gpio_init_st.GPIO_Pin = GPIO_Pin_0;
	gpio_init_st.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &gpio_init_st);
    
    rt_system_heap_init(rt_heap_begin_get(), rt_heap_end_get());
}


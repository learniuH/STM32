#include "stm32f10x.h"
#include "misc.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"

#include "Delay.h"

int main()
{
	/* 设置中断向量表地址 */	
	NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x2000);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitTypeDef gpio_init_st;
	gpio_init_st.GPIO_Mode = GPIO_Mode_Out_PP;
	gpio_init_st.GPIO_Pin = GPIO_Pin_0;
	gpio_init_st.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &gpio_init_st);
	
	while (1) 
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_0, 
			(BitAction)!GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_0));
		Delay_ms(500);
	}
	return 0;
}

#include "stm32f10x.h"
#include "misc.h"

#include "Delay.h"

int main()
{
	/* 设置中断向量表地址 */	
	NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x2000);
	
	while (1) 
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_0, 
			(BitAction)!GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_0));
		Delay_ms(500);
	}
	return 0;
}

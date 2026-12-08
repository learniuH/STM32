#include "stm32f10x.h"
#include "rtthread.h"
#include "misc.h"

int main()
{
	
	while (1) 
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_0, 
			(BitAction)!GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_0));
		rt_thread_mdelay(1000);
	}
	return 0;
}

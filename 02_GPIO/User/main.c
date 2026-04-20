#include "stm32f10x.h"                  // Device header
#include "Delay.h"

int main(void)
{
	/* 配置PA0为推挽模式输出 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIOA_InitStructure = {
		.GPIO_Mode  = GPIO_Mode_Out_PP,
		.GPIO_Pin   = GPIO_Pin_0,
		.GPIO_Speed = GPIO_Speed_50MHz,
	};
	GPIO_Init(GPIOA, &GPIOA_InitStructure);
	
	/* 配置PB11为上拉输入模式 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef GPIOB_InitStructure = {
		.GPIO_Mode  = GPIO_Mode_IPU,
		.GPIO_Pin   = GPIO_Pin_11,
		.GPIO_Speed = GPIO_Speed_50MHz,
	};
	GPIO_Init(GPIOB, &GPIOB_InitStructure);
	
	while (1)
	{
		/* stm32f10x_gpio.h */
		if (0 == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11))
		{
			Delay_ms(20);	/* 按键消抖 */
			while (0 == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11));	/* 检测按键松手 */
			Delay_ms(20);	/* 按键消抖 */
			
			GPIO_WriteBit(GPIOA, GPIO_Pin_0, 
						  (BitAction)!GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_0));
		}
	}
}

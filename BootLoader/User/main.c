#include "stm32f10x.h"
#include "bsp_usart.h"
#include "W25Q64.h"

extern uint8_t usart1_rcved_data;
extern uint8_t usart1_rcved_flag;

extern spi_st soft_spi;
extern spi_st spi1;

extern void app_jump(void);

int main()
{
	app_jump();
	
	usart1_init();
	while (1) 
	{
		if (usart1_rcved_flag)
		{
			usart1_rcved_flag = 0;
			usart1_send_buf((char *)&usart1_rcved_data, 1);
		}
	}
	return 0;
}

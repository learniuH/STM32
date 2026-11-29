#include "stm32f10x.h"
#include "bsp_usart.h"
#include "W25Q64.h"

extern uint8_t usart1_rcved_data;
extern uint8_t usart1_rcved_flag;

uint8_t buf[] = { 0x00, 0x01, 0x02 };
uint8_t read[10] = { 0 };

int main()
{
	usart1_init();
	W25Q64_init();
	W25Q64_SectorErase(0x000000);
	W25Q64_PageProgram(0x000000, buf, sizeof(buf));
	W25Q64_ReadData(0x000000, read, sizeof(read));
	usart1_send_buf((char *)read, sizeof(read));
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

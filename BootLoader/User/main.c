#include "stm32f10x.h"
#include "bsp_usart.h"
#include "W25Q64.h"

extern uint8_t usart1_rcved_data;
extern uint8_t usart1_rcved_flag;

extern spi_st soft_spi;
extern spi_st spi1;

uint8_t buf[W25_PAGE_SIZE*2];
uint8_t buf_read[W25_SECTOR_SIZE];

int main()
{
	usart1_init();

	W25Q64_init(&spi1);
	W25Q64_SectorErase(0x000000);
	for (int i = 0; i < sizeof(buf); i++)
		buf[i] = i+1;
	W25Q64_PageProgram(W25_PAGE_SIZE/2, buf, sizeof(buf));
	W25Q64_ReadData(0x000000, buf_read, sizeof(buf_read));
	usart1_send_buf((char *)buf_read, sizeof(buf_read));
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

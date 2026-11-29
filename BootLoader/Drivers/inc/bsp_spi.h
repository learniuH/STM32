#ifndef __BSP_SPI_H__
#define __BSP_SPI_H__

void soft_spi_init(void);
void soft_spi_start(void);
void soft_spi_stop(void);
uint8_t soft_spi_swap_byte(uint8_t byte);

#endif /* __BSP_SPI_H__ */

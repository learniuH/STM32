#ifndef __BSP_SPI_H__
#define __BSP_SPI_H__

typedef struct 
{
    void *spi_periph;
    void (*init)(void *spi);
    void (*start)(void *spi);
    void (*stop)(void *spi);
    uint8_t (*swap_byte)(void *spi, uint8_t byte);
} spi_st;
typedef spi_st *spi_ptr;

#endif /* __BSP_SPI_H__ */

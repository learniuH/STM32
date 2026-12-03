#ifndef __BSP_SPI_H__
#define __BSP_SPI_H__

#include <stddef.h>

typedef struct 
{
    void *spi_periph;
    void (*init)(void);
    void (*start)(void);
    void (*stop)(void);
    uint8_t (*swap_byte)(uint8_t byte);
} spi_st;
typedef spi_st *spi_ptr;

#endif /* __BSP_SPI_H__ */

#include <stddef.h>
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "bsp_spi.h"

static void spi_w_ss(uint8_t BitValue)
{
    GPIO_WriteBit(GPIOA, GPIO_Pin_4, (BitValue) ? Bit_SET : Bit_RESET);
}

static void spi_w_sck(uint8_t BitValue)
{
    GPIO_WriteBit(GPIOA, GPIO_Pin_5, (BitValue) ? Bit_SET : Bit_RESET);
}

static void spi_w_mosi(uint8_t BitValue)
{
    GPIO_WriteBit(GPIOA, GPIO_Pin_7, (BitValue) ? Bit_SET : Bit_RESET);
}

static uint8_t spi_r_miso(void)
{
    return GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_6);
}

/** @brief 软件SPI初始化 */
static void soft_spi_init(void *spi)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    /**
     * PA4初始化为推挽输出模式，作SPI-SS
     * PA5初始化为推挽输出模式，作SPI-SCK
     * PA7初始化为推挽输出模式，作SPI-MOSI
     * PA6初始化为上拉输入模式，作SPI-MISO
     */
    GPIO_InitTypeDef gpio_init_st;

    gpio_init_st.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7;
    gpio_init_st.GPIO_Mode = GPIO_Mode_Out_PP;
    gpio_init_st.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_init_st);

    gpio_init_st.GPIO_Pin = GPIO_Pin_6;
    gpio_init_st.GPIO_Mode = GPIO_Mode_IPU;
    gpio_init_st.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_init_st);
    
    /* 初始SS为高电平，SCK为低电平 */
    spi_w_ss(1);
    spi_w_sck(0);
}

static void soft_spi_start(void *spi)
{
    spi_w_ss(0);
}

static void soft_spi_stop(void *spi)
{
    spi_w_ss(1);
}

/** @brief 软件实现SPI模式0单字节(高位先行)数据交换时序 */
static uint8_t soft_spi_swap_byte(void *spi, uint8_t byte)
{
    for (int i = 0; i < 8; i++)
    {
        /* SS下降沿将数据移出到移位寄存器 */
        spi_w_mosi(byte & 0x80);
        byte <<= 1;
        spi_w_sck(1);
        /* SCK上升沿读取从机移位寄存器上的数据 */
        if (spi_r_miso()) byte |= 0x01;
        spi_w_sck(0);
        /* SCK下降沿将数据移出到移位寄存器 */
    }
    return byte;
}

spi_st soft_spi = {
    .spi_periph = NULL,
    .init = soft_spi_init,
    .start = soft_spi_start,
    .stop = soft_spi_stop,
    .swap_byte = soft_spi_swap_byte,
};

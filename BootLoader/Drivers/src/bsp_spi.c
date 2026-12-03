#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_spi.h"
#include "bsp_spi.h"

static void spi1_w_ss(uint8_t BitValue)
{
    GPIO_WriteBit(GPIOA, GPIO_Pin_4, (BitValue) ? Bit_SET : Bit_RESET);
}

static void spi1_init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);

    /* PA4初始化为通用推挽输出模式，软件模拟SPI-SS */
    GPIO_InitTypeDef gpio_init_st;
    gpio_init_st.GPIO_Mode = GPIO_Mode_Out_PP;
    gpio_init_st.GPIO_Pin = GPIO_Pin_4;
    gpio_init_st.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_init_st);
    /**
     * PA5初始化为复用推挽输出模式，作SPI-SCK
     * PA7初始化为复用推挽输出模式，作SPI-MOSI
     */
    gpio_init_st.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_init_st.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    gpio_init_st.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_init_st);

    /* PA6初始化为上拉输入模式，软件模拟SPI-MISO */
    gpio_init_st.GPIO_Mode = GPIO_Mode_IPU;
    gpio_init_st.GPIO_Pin = GPIO_Pin_6;
    gpio_init_st.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_init_st);
    
    SPI_InitTypeDef spi1_init_st;
    spi1_init_st.SPI_Direction = SPI_Direction_2Lines_FullDuplex;   /* 双线全双工 */
    spi1_init_st.SPI_Mode = SPI_Mode_Master;                        /* SPI主机 */
    spi1_init_st.SPI_DataSize = SPI_DataSize_8b;                    /* 8位数据帧 */
    spi1_init_st.SPI_CPOL = SPI_CPOL_Low;                           /* 时钟极性默认低电平 */
    spi1_init_st.SPI_CPHA = SPI_CPHA_1Edge;                         /* 时钟相位第一个边缘采样 */
    spi1_init_st.SPI_NSS = SPI_NSS_Soft;                            /* 软件NSS */
    spi1_init_st.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;   /* 波特率预分频系数，72MHz(APB2总线频率)/2=36MHz */
    spi1_init_st.SPI_FirstBit = SPI_FirstBit_MSB;                   /* 高位先行 */
    spi1_init_st.SPI_CRCPolynomial = 7;                             /* ... */
    SPI_Init(SPI1, &spi1_init_st);
    SPI_Cmd(SPI1, ENABLE);
    
    spi1_w_ss(1);
}

static void spi1_start(void)
{
    spi1_w_ss(0);
}

static void spi1_stop(void)
{
    spi1_w_ss(1);
}

static uint8_t spi1_swap_byte(uint8_t byte)
{
    /* 等待发送寄存器TXE为空 */
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) != SET);
    /* 写入数据至SPI_DR, 之后自动转入数据移位寄存器 */
    SPI_I2S_SendData(SPI1, byte);
    /* 等待接收寄存器RXNE非空, 表示收到1字节数据，并且发送时序产生完成 */
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) != SET);
    /* 读取SPI_DR */
    return SPI_I2S_ReceiveData(SPI1);
}

spi_st spi1 = {
    .spi_periph = NULL,
    .init = spi1_init,
    .start = spi1_start,
    .stop = spi1_stop,
    .swap_byte = spi1_swap_byte,
};

#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_usart.h"
#include "misc.h"

uint8_t usart1_rcved_data = 0;
uint8_t usart1_rcved_flag = 0;

void usart1_init(void)
{
    /* 开启APB2上外设USART1/GOIOA的时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    /* PA9初始化为复用推挽输出模式，作USART1-RX */
    GPIO_InitTypeDef pa9 = {
        .GPIO_Mode = GPIO_Mode_AF_PP,
        .GPIO_Pin = GPIO_Pin_9,
        .GPIO_Speed = GPIO_Speed_50MHz,
    };
    GPIO_Init(GPIOA, &pa9);
    /* PA10初始化为上拉输入模式，作USART1-RX */
    GPIO_InitTypeDef pa10 = {
        .GPIO_Mode = GPIO_Mode_IPU,
        .GPIO_Pin = GPIO_Pin_10,
        .GPIO_Speed = GPIO_Speed_50MHz,
    };
    GPIO_Init(GPIOA, &pa10);
    
    USART_InitTypeDef usart1 = {
        .USART_BaudRate = 115200,
        .USART_WordLength = USART_WordLength_8b,
        .USART_StopBits = USART_StopBits_1,
        .USART_Parity = USART_Parity_No,
        .USART_Mode = USART_Mode_Rx | USART_Mode_Tx,
        .USART_HardwareFlowControl = USART_HardwareFlowControl_None,
    };
    USART_Init(USART1, &usart1);

    /**
     * 开启RXNE标志到NVIC的输出
     */
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef usart1_irq = {
        .NVIC_IRQChannel = USART1_IRQn,
        .NVIC_IRQChannelPreemptionPriority = 1,
        .NVIC_IRQChannelSubPriority = 1,
        .NVIC_IRQChannelCmd = ENABLE,
    };
    NVIC_Init(&usart1_irq);

    USART_Cmd(USART1, ENABLE);
}

/** @brief 通过USART1外设发送数据 */
static void usart1_send_byte(uint8_t byte)
{
    /**
     * 发送数据寄存器空标志位，对USART_DR的写操作会自动将该位置0
     * 0: 数据还没有转移到移位寄存器
     * 1: 数据已经被转移到移位寄存器
     */
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    USART_SendData(USART1, byte);
}

void usart1_send_buf(char *buf, uint16_t len)
{
    for (int i = 0; i < len; i++)
    {
        usart1_send_byte(buf[i]);
    }
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

/** @brief USART1接收中断 */
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
    {
        usart1_rcved_data = USART_ReceiveData(USART1);
        usart1_rcved_flag = 1;
        // USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}


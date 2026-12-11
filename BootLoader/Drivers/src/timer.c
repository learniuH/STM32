#include "stm32f10x_conf.h"

void timer_init(void)
{
    /* TIM2通用定时器时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    /* 配置TIM2时钟源由内部时钟驱动 */
    TIM_InternalClockConfig(TIM2);
    /* 配置时基单元 */
    TIM_TimeBaseInitTypeDef timebase;
    timebase.TIM_Prescaler = 7200 - 1;                      /* PSC 预分频系数,对72MHz进行7200分频得10kHz */
    timebase.TIM_CounterMode = TIM_CounterMode_Up;          /* 向上计数模式 */
    timebase.TIM_Period = 10000 - 1;                        /* ARR 自动重装计数器,计数10000次为1s */
    timebase.TIM_ClockDivision = TIM_CKD_DIV1;              /* 将时钟输入信号一分频 */
    timebase.TIM_RepetitionCounter = 0;                     /* 重复计数器(高级定时器才有) */
    TIM_TimeBaseInit(TIM2, &timebase);
    /* 使能更新中断 到NVIC的通路 */
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef nvic_st;
    nvic_st.NVIC_IRQChannel = TIM2_IRQn;
    nvic_st.NVIC_IRQChannelPreemptionPriority = 2;
    nvic_st.NVIC_IRQChannelSubPriority = 1;
    nvic_st.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic_st);
    
    /* 启动定时器 */
    TIM_Cmd(TIM2, ENABLE);
}

void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    }
}

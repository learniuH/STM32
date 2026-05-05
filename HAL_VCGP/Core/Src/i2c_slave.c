#include "main.h"
#include "vgpio.h"

extern I2C_HandleTypeDef hi2c2;

/* 模拟数据寄存器（索引为寄存器地址，值为寄存器值） */
// uint16_t reg_map[MAX_REG_NUM];

/* 主机当前访问的寄存器 */
static uint8_t current_reg = 0;

/* 接收Buffer（I2C从机一般接收的是寄存器地址） */
static uint8_t rx_buf[REG_ADDR_LEN];

/* 发送Buffer（I2C从机一般发送寄存器数值） */
static uint8_t tx_buf[REG_DATA_LEN];

void I2C_Slave_Init(void)
{
    /* 0x10寄存器固定返回0x1234 */
    // reg_map[0x10] = 0x12;
    // reg_map[0x11] = 0x34;

    /* 开启监听模式 */
    HAL_I2C_EnableListen_IT(&hi2c2);
}

/************************************************************
 * 地址匹配回调
 ************************************************************/
void HAL_I2C_AddrCallback(I2C_HandleTypeDef *hi2c, 
                          uint8_t TransferDirection, 
                          uint16_t AddrMatchCode)
{
    if (I2C2 != hi2c->Instance)
    {
        return;
    }

    /*
        TransferDirection:

        I2C_DIRECTION_TRANSMIT
            主机写从机

        I2C_DIRECTION_RECEIVE
            主机读从机
    */
    if (I2C_DIRECTION_TRANSMIT == TransferDirection)
    {
        /*
            主机先写寄存器地址
        */
        HAL_I2C_Slave_Seq_Receive_IT(
            hi2c,
            rx_buf,
            REG_ADDR_LEN,
            I2C_FIRST_FRAME
        );
    }
    else
    {
        /*
            主机开始读数据
        */
        // tx_buf[0] = reg_map[current_reg];
        // tx_buf[1] = reg_map[current_reg + 1];
        vitual_gpio_get(current_reg, tx_buf, REG_DATA_LEN);

        HAL_I2C_Slave_Seq_Transmit_IT(
            hi2c,
            tx_buf,
            REG_DATA_LEN,
            I2C_LAST_FRAME);
    }
}

/************************************************************
 * 接收完成回调
 ************************************************************/
void HAL_I2C_SlaveRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance != I2C2)
        return;

    /*
        收到主机写入的寄存器地址
    */

    current_reg = rx_buf[0];
}

/************************************************************
 * 发送完成回调
 ************************************************************/
void HAL_I2C_SlaveTxCpltCallback(I2C_HandleTypeDef *hi2c)
{

}

/************************************************************
 * 监听完成
 ************************************************************/
void HAL_I2C_ListenCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance != I2C2)
        return;

    /* 重新开启监听 */
    HAL_I2C_EnableListen_IT(&hi2c2);
}

/************************************************************
 * 错误回调
 ************************************************************/
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance != I2C2)
        return;

    HAL_I2C_EnableListen_IT(&hi2c2);
}

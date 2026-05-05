#include "i2c_master.h"
#include "usbd_cdc_if.h"

extern I2C_HandleTypeDef hi2c1;

static uint8_t rx_data[2];

void I2C_Master_Test(uint8_t reg)
{
    HAL_StatusTypeDef ret;

    /*
        先发送寄存器地址
    */
    ret = HAL_I2C_Master_Transmit(
        &hi2c1,
        0x42 << 1,
        &reg,
        1,
        100);

    if (ret != HAL_OK)
    {
        return;
    }

    HAL_Delay(10);

    /*
        再读取数据
    */
    ret = HAL_I2C_Master_Receive(
        &hi2c1,
        0x42 << 1,
        rx_data,
        2,
        100);

    if (ret != HAL_OK)
    {
        return;
    }

	/*
        USB CDC返回结果
    */
    CDC_Transmit_FS(rx_data, 2);
}

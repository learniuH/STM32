#include "vgpio.h"
#include "string.h"	/* memcpy() */

/* 模拟数据寄存器（索引为寄存器地址，值为寄存器值） */
static uint16_t reg_map[MAX_REG_NUM];

/**
  * @brief              初始化数据数据寄存器数组，DIN设备值初始化为1，AIN设备初始化为中位ADC值
  * 
  * @retval             成功 0 | 失败 -x
  * @note               无
  */
int vitual_gpio_init(void)
{
    for (int i = 0; i < MAX_REG_NUM; i++)
    {
        if (i < DIN_REG_START_ADDR + MAX_DIN_REG_NUM)
        {
            reg_map[i] = 0xFF;
        }
        else if (i < KEY_REG_START_ADDR + MAX_KEY_REG_NUM)
        {
            reg_map[i] = 0x3F;
        }
        else 
        {
            /* 除DIN/KEY外全为AIN设备，AIN设备中位ADC值待定 */
            reg_map[i] = 1800;
        }
    }
    return 0;
}

/**
  * @brief                  获取寄存器的值
  * 
  * @param[in]   reg_addr   寄存器的地址
  * @param[out] value_ptr   返回的寄存器的值
  * @param[in]        len   返回数据的长度
  * 
  * @retval                 成功 0 | 失败 -x
  * @note                   无
  */
int vitual_gpio_get(uint8_t reg_addr, uint8_t *value_ptr, uint8_t len)
{
    if (reg_addr >= MAX_REG_NUM || NULL == value_ptr || 0 == len)
    {
        return -1;
    }

    /*
        转为大端数据传输
    */
    uint8_t temp[len];
    for (int i = 0; i < len; i++)
    {
        temp[i] = reg_map[reg_addr] >> ((len - i - 1) * 8);
    }

    memcpy(value_ptr, temp, len);

    // memcpy(value_ptr, (uint8_t *)&reg_map[reg_addr], len);   /* 自身小端数据 */

    return 0;
}

/**
  * @brief              按位设置DIN寄存器值
  * 
  * @param[in]    din   DIN设备的索引，从0开始表示DIN1，扩展板DIN索引为板载设备数量加索引号，例如：33(32+1)-EDIN2
  * @param[in]  value   要设置的DIN的值，0/1
  * 
  * @retval             成功 0 | 失败 -x
  * @note               无
  */
int vitual_DIN_set(uint8_t din, uint8_t value)
{
    /* DIN设备的索引应该小于所有DIN寄存器包含的设备数量 */
    if (din >= DIN_NUM_PER_REG * MAX_DIN_REG_NUM || value > 1)
    {
        return -1;
    }
    
    /* DIN所在的寄存器地址 */
    uint8_t din_reg = DIN_REG_START_ADDR + din / DIN_NUM_PER_REG;
    /* DIN在寄存器中的索引 */
    uint8_t din_index = din % DIN_NUM_PER_REG;

    if (din_reg >= DIN_REG_START_ADDR + MAX_DIN_REG_NUM || din_reg > MAX_REG_NUM)
    {
        return -1;
    }
    
    if (1 == value)
    {
        reg_map[din_reg] |= (1 << din_index);
    }
    else    /* (0 == value) */
    {
        reg_map[din_reg] &= ~(1 << din_index);
    }

    return 0;
}

/**
  * @brief                  按位设置KEY寄存器值
  * 
  * @param[in]    key       KEY设备的索引，从0开始表示KEY1，注：KEY设备无需扩展板
  * @param[in]  value       要设置的KYE的值，0/1
  * 
  * @retval                 成功 0 | 失败 -x
  * @note                   无
  */
int vitual_KEY_set(uint8_t key, uint8_t value)
{
    /* KEY设备的索引应该小于所有KEY寄存器包含的设备数量 */
    if (key >= KEY_NUM_PER_REG * MAX_KEY_REG_NUM || value > 1)
    {
        return -1;
    }

    /* KEY所在的寄存器地址（应该始终为KEY_REG_START_ADDR） */
    uint8_t key_reg = KEY_REG_START_ADDR + key / KEY_NUM_PER_REG;
    /* KEY在寄存器中的索引 */
    uint8_t key_index = key % KEY_NUM_PER_REG;

    if (key_reg >= KEY_REG_START_ADDR + MAX_KEY_REG_NUM || key_reg > MAX_REG_NUM)
    {
        return -1;
    }
    
    if (1 == value)
    {
        reg_map[key_reg] |= (1 << key_index);
    }
    else    /* (0 == value) */
    {
        reg_map[key_reg] &= ~(1 << key_index);
    }

    return 0;
}

/**
  * @brief              设置AIN寄存器值
  * 
  * @param[in]    ain   AIN设备的索引，从0开始表示AIN1，扩展板AIN索引为板载设备数量加索引号，例如：17(16+1)-EAIN2
  * @param[in]  value   要设置的vgpio的原始ADC值
  * 
  * @retval             成功 0 | 失败 -x
  * @note               无
  */
int vitual_AIN_set(uint8_t ain, uint16_t value)
{
    /* AIN设备的索引应该小于所有AIN寄存器包含的设备数量*/
    if (ain >= (MAX_REG_NUM - AIN_REG_START_ADDR))
    {
        return -1;
    }
    
    /* AIN所在的寄存器地址 */
    uint8_t ain_reg = AIN_REG_START_ADDR + ain;
    
    reg_map[ain_reg] = value;

    return 0;
}

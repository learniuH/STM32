#ifndef __VGPIO_H__
#define __VGPIO_H__

#include "stdint.h"

#define MAX_DIN_REG_NUM     (7)     /* DIN设备寄存器最大使用量 */
#define MAX_KEY_REG_NUM     (1)     /* KEY设备寄存器最大使用量 */
#define MAX_REG_NUM         (256)   /* 寄存器最大数量 */

#define DIN_NUM_PER_REG     (16)    /* 每个寄存器存储的DIN数量 */
#define KEY_NUM_PER_REG     (6)     /* 每个寄存器存储的KEY数量 */
#define AIN_NUM_PER_REG     (1)     /* 每个寄存器存储的AIN数量 */

#define REG_DATA_LEN        (2)     /* 寄存器存储数据的长度 */
#define REG_ADDR_LEN        (1)     /* 寄存器地址的长度 */

#define BOARD_DIN_NUM       (32)    /* 板载DIN设备数量 */
#define BOARD_KEY_NUM       (6)     /* 板载KEY设备数量 */
#define BOARD_AIN_NUM       (16)    /* 板载AIN设备数量（实际为14个） */

#define DIN_REG_START_ADDR  (0x00)                                      /* DIN设备寄存器的起始地址 */
#define KEY_REG_START_ADDR  ((DIN_REG_START_ADDR) + (MAX_DIN_REG_NUM))  /* KEY设备寄存器的起始地址 */
#define AIN_REG_START_ADDR  ((KEY_REG_START_ADDR) + (MAX_KEY_REG_NUM))  /* AIN设备寄存器的起始地址 */

/**
  * @brief                  初始化数据数据寄存器数组，DIN设备为1，AIN设备为中位ADC值
  * 
  * @retval                 成功 0 | 失败 -x
  * @note                   无
  */
int vitual_gpio_init(void);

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
int vitual_gpio_get(uint8_t reg_addr, uint8_t *value_ptr, uint8_t len);

/**
  * @brief                  按位设置DIN寄存器值
  * 
  * @param[in]    din       DIN设备的索引，从0开始表示DIN1，扩展板DIN索引为板载设备数量加索引号，例如：33(32+1)-EDIN2
  * @param[in]  value       要设置的DIN的值，0/1
  * 
  * @retval                 成功 0 | 失败 -x
  * @note                   无
  */
int vitual_DIN_set(uint8_t din, uint8_t value);

/**
  * @brief                  按位设置KEY寄存器值
  * 
  * @param[in]    key       KEY设备的索引，从0开始表示KEY1，注：KEY设备无需扩展板
  * @param[in]  value       要设置的KYE的值，0/1
  * 
  * @retval                 成功 0 | 失败 -x
  * @note                   无
  */
int vitual_KEY_set(uint8_t key, uint8_t value);

/**
  * @brief                  设置AIN寄存器值
  * 
  * @param[in]    ain       AIN设备的索引，从0开始表示AIN1，扩展板AIN索引为板载设备数量加索引号，例如：17(16+1)-EAIN2
  * @param[in]  value       要设置的vgpio的原始ADC值
  * 
  * @retval                 成功 0 | 失败 -x
  * @note                   无
  */
int vitual_AIN_set(uint8_t ain, uint16_t value);

/**
  * @brief                  硬件I2C1初始化（从机）
  * 
  * @retval                 无
  * @note                   无
  */
void I2C_Slave_Init(void);

#endif  /* __VGPIO_H__ */

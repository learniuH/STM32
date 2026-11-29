#include "stm32f10x.h"
#include "bsp_spi.h"
#include "W25Q64.h"
#include "W25Q64_Ins.h"

void W25Q64_init(void)
{
    soft_spi_init();
}

/** @brief W25Q64写使能 */
static void W25Q64_WriteEnable(void)
{
    soft_spi_start();
    soft_spi_swap_byte(W25Q64_WRITE_ENABLE);
    soft_spi_stop();
}

/** 
 * @brief W25Q64读取状态寄存器1
 * @note  状态寄存器1最低位代表BUSY
 */
static void W25Q64_WaitBusy(void)
{
    soft_spi_start();
    soft_spi_swap_byte(W25Q64_READ_STATUS_REGISTER_1);
    /* The Status Register can be read continuously */
    while (soft_spi_swap_byte(W25Q64_DUMMY_BYTE) & 0x01);
    soft_spi_stop();
}

/** @brief W25Q64页编程 */
void W25Q64_PageProgram(uint32_t address, uint8_t *buf, uint16_t len)
{
    /* 写使能 */
    W25Q64_WriteEnable();

    soft_spi_start();                           /* SPI起始 */
    soft_spi_swap_byte(W25Q64_PAGE_PROGRAM);    /* 交换发送页编程指令 */
    soft_spi_swap_byte(address >> 16);          /* 交换发送地址23~16位 */
    soft_spi_swap_byte(address >> 8);           /* 交换发送地址15~8位*/
    soft_spi_swap_byte(address);                /* 交换发送地址7~0位*/
    for (int i = 0; i < len; i++)
    {
        soft_spi_swap_byte(buf[i]);             /* 循环写入数据（写入的地址范围不能跨页） */
    }
    soft_spi_stop();                            /* SPI终止 */
    
    /* 保证W25Q64在函数外不BUSY */
    W25Q64_WaitBusy();
}

/** @brief W25Q64扇区擦除（4KB） */
void W25Q64_SectorErase(uint32_t address)
{
    /* 写使能 */
    W25Q64_WriteEnable();

    soft_spi_start();                           /* SPI起始 */
    soft_spi_swap_byte(W25Q64_SECTOR_ERASE_4KB);/* 交换发送扇区擦除指令 */
    soft_spi_swap_byte(address >> 16);          /* 交换发送地址23~16位 */
    soft_spi_swap_byte(address >> 8);           /* 交换发送地址15~8位*/
    soft_spi_swap_byte(address);                /* 交换发送地址7~0位*/
    soft_spi_stop();                            /* SPI终止 */
    
    /* 保证W25Q64在函数外不BUSY */
    W25Q64_WaitBusy();

}

/** @brief 读取数据 */
void W25Q64_ReadData(uint32_t address, uint8_t *buf, uint32_t len)
{
    soft_spi_start();                                   /* SPI起始 */
    soft_spi_swap_byte(W25Q64_READ_DATA);               /* 交换发送读取数据指令 */
    soft_spi_swap_byte(address >> 16);                  /* 交换发送地址23~16位 */
    soft_spi_swap_byte(address >> 8);                   /* 交换发送地址15~8位*/
    soft_spi_swap_byte(address);                        /* 交换发送地址7~0位*/
    for (int i = 0; i < len; i++)
    {
        buf[i] = soft_spi_swap_byte(W25Q64_DUMMY_BYTE); /* 从起始地址一次读取数据 */
    }
    soft_spi_stop();                                    /* SPI终止 */
}

#include "stm32f10x.h"
#include "bsp_spi.h"
#include "W25Q64.h"
#include "W25Q64_Ins.h"

static spi_ptr flash_spi = NULL;

void W25Q64_init(spi_ptr spi)
{
    flash_spi = spi;
    spi->init(flash_spi);
}

/** @brief W25Q64写使能，必须在擦除/变成前调用 */
static void W25Q64_WriteEnable(void)
{
    flash_spi->start(flash_spi);
    flash_spi->swap_byte(flash_spi, W25Q64_WRITE_ENABLE);
    flash_spi->stop(flash_spi);
}

/** 
 * @brief W25Q64读取状态寄存器1
 * @note  状态寄存器1最低位代表BUSY
 */
static uint8_t W25Q64_IsBusy(void)
{
    uint8_t status_reg1;
    flash_spi->start(flash_spi);
    flash_spi->swap_byte(flash_spi, W25Q64_READ_STATUS_REGISTER_1);
    /* The Status Register can be read continuously */
    status_reg1 = flash_spi->swap_byte(flash_spi, W25Q64_DUMMY_BYTE);
    flash_spi->stop(flash_spi);
    return (status_reg1 & 0x01);
}

/** @brief W25Q64页编程 */
void W25Q64_PageProgram(uint32_t address, uint8_t *buf, uint16_t len)
{
    /* 写使能 */
    W25Q64_WriteEnable();

    flash_spi->start(flash_spi);                            /* SPI起始 */
    flash_spi->swap_byte(flash_spi, W25Q64_PAGE_PROGRAM);   /* 交换发送页编程指令 */
    flash_spi->swap_byte(flash_spi, address >> 16);         /* 交换发送地址23~16位 */
    flash_spi->swap_byte(flash_spi, address >> 8);          /* 交换发送地址23~16位 */
    flash_spi->swap_byte(flash_spi, address);               /* 交换发送地址7~0位 */
    for (int i = 0; i < len; i++)
        flash_spi->swap_byte(flash_spi, buf[i]);            /* 循环写入数据（写入的地址范围不能跨页）*/
    flash_spi->stop(flash_spi);                             /* SPI终止 */
    
    /* 保证W25Q64在函数外不BUSY */
    while (W25Q64_IsBusy());
}

/** @brief W25Q64扇区擦除（4KB） */
void W25Q64_SectorErase(uint32_t address)
{
    /* 写使能 */
    W25Q64_WriteEnable();

    flash_spi->start(flash_spi);                             /* SPI起始 */
    flash_spi->swap_byte(flash_spi, W25Q64_SECTOR_ERASE_4KB);/* 交换发送扇区擦除指令 */
    flash_spi->swap_byte(flash_spi, address >> 16);          /* 交换发送地址23~16位 */
    flash_spi->swap_byte(flash_spi, address >> 8);           /* 交换发送地址23~16位 */
    flash_spi->swap_byte(flash_spi, address);                /* 交换发送地址7~0位 */
    flash_spi->stop(flash_spi);                              /* SPI终止 */

    /* 保证W25Q64在函数外不BUSY */
    while (W25Q64_IsBusy());

}

/** @brief 读取数据 */
void W25Q64_ReadData(uint32_t address, uint8_t *buf, uint32_t len)
{
    flash_spi->start(flash_spi);                            /* SPI起始 */
    flash_spi->swap_byte(flash_spi, W25Q64_READ_DATA);      /* 交换发送读取数据指令 */
    flash_spi->swap_byte(flash_spi, address >> 16);         /* 交换发送地址23~16位 */
    flash_spi->swap_byte(flash_spi, address >> 8);          /* 交换发送地址23~16位 */
    flash_spi->swap_byte(flash_spi, address);               /* 交换发送地址7~0位 */
    for (int i = 0; i < len; i++)
        buf[i] = flash_spi->swap_byte(flash_spi, W25Q64_DUMMY_BYTE);/* 从起始地址依次读取数据 */
    flash_spi->stop(flash_spi);                             /* SPI终止 */
}

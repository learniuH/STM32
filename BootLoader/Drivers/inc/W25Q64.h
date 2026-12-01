#ifndef __W25Q64_H__
#define __W25Q64_H__

#include "bsp_spi.h"

#define W25_PAGE_SIZE       0x100           /* 256B */

#define W25_SECTOR_SIZE     0x1000          /* 4KB */
#define W25_SECTOR_MASK     0xFFFFF000      

void W25Q64_init(spi_ptr spi);
void W25Q64_PageProgram(uint32_t address, uint8_t *buf, uint16_t len);
void W25Q64_SectorErase(uint32_t address);
void W25Q64_ReadData(uint32_t address, uint8_t *buf, uint32_t len);

#endif /* __W25Q64_H__ */

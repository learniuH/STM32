#ifndef __W25Q64_H__
#define __W25Q64_H__

void W25Q64_init(void);
void W25Q64_PageProgram(uint32_t address, uint8_t *buf, uint16_t len);
void W25Q64_SectorErase(uint32_t address);
void W25Q64_ReadData(uint32_t address, uint8_t *buf, uint32_t len);

#endif /* __W25Q64_H__ */

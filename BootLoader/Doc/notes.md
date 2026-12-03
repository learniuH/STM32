# STM32F103C8T6存储器结构
## 内部Flash(默认程序存储区)
- 64KB
- 地址：0x08000000 ~ 0x0800FFFF
- 存储BootLoader/APP/参数等

## 内部SRAM(运行时数据存储)
- 20KB
- 地址：0x20000000 ~ 0x20004FFF
- 存储全局变量/局部变量/栈/堆等

## Keil Target配置示意
### IROM1(Internal Read Only Memory)实际对应内部Flash
- IROM1 Start = 0x08000000
- IROM1 Size  = 0x00010000

### IRAM1内部RAM
- IRAM1 Start = 0x20000000
- IRAM1 Size  = 0x00005000

# 项目IROM配置
## BootLoader配置8KB
- IROM1 Start = 0x08000000
- IROM1 Size  = 0x00002000
## APP配置55KB
- IROM1 Start = 0x08002000
- IROM1 Size  = 0x0000DC00
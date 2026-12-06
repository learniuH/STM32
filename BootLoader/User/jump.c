#include "stm32f10x.h"

#define FLASH_BASE_ADDRESS  ((uint32_t)0x08000000)
#define APPLICATIONADDRESS  ((uint32_t)0x08002000)

uint32_t JumpAddress = 0;

typedef void (*pFunction)(void);
pFunction Jump_To_Application;

void app_jump(void)
{
    JumpAddress = *(__IO uint32_t *)(APPLICATIONADDRESS + 4);   /* APP ResetHandlerµÿ÷∑ */
    Jump_To_Application = (pFunction)JumpAddress;
    __set_MSP(*(__IO uint32_t *)APPLICATIONADDRESS);            /* APP MSPµÿ÷∑ */
    Jump_To_Application();
}

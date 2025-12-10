#ifndef EEPROM_EMUL_H
#define EEPROM_EMUL_H

#include "stm32h7xx_hal.h"
#include <stdint.h>

HAL_StatusTypeDef EE_Init(void);
HAL_StatusTypeDef EE_SaveToFlash(void);
float EE_GetFloat(uint16_t index);
void EE_SetFloat(uint16_t index, float value);

#endif
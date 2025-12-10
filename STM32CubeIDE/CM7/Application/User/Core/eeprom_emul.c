#include "eeprom_emul.h"
#include "eeprom_conf.h"
#include <string.h>
#include <math.h>

static float ee_ram_cache[EE_NUM_FLOATS];

HAL_StatusTypeDef EE_Init(void)
{
    HAL_FLASH_Unlock();

    memcpy(ee_ram_cache, (void *)(EE_START_PAGE_ADDRESS + EE_DATA_OFFSET), EE_NUM_FLOATS * sizeof(float));

    int invalid_data = 0;
    for (uint16_t i = 0; i < EE_NUM_FLOATS; i++) {
        if (!isfinite(ee_ram_cache[i]) || ee_ram_cache[i] < -1e6 || ee_ram_cache[i] > 1e6) {
            invalid_data = 1;
            break;
        }
    }

    if (invalid_data) {
        for (uint16_t i = 0; i < EE_NUM_FLOATS; i++) {
            ee_ram_cache[i] = 0.0f;
        }
    }

    HAL_FLASH_Lock();
    return HAL_OK;
}

HAL_StatusTypeDef EE_SaveToFlash(void)
{
    HAL_StatusTypeDef status = HAL_OK;
    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t SectorError = 0;

    EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;
    EraseInitStruct.Banks = FLASH_BANK_1;
    EraseInitStruct.Sector = FLASH_SECTOR_7;
    EraseInitStruct.NbSectors = 1;
    EraseInitStruct.VoltageRange = FLASH_VOLTAGE_RANGE_3;

    if (HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError) != HAL_OK) {
        HAL_FLASH_Lock();
        return HAL_ERROR;
    }

    for (uint16_t i = 0; i < EE_NUM_FLOATS; i += 8) {
        uint32_t flashword_addr = EE_START_PAGE_ADDRESS + EE_DATA_OFFSET + i * sizeof(float);
        __attribute__((aligned(32))) uint64_t buffer[4] = {
            0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF,
            0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF
        };
        uint8_t *bufptr = (uint8_t *)buffer;
        memset(bufptr, 0xFF, 32);
        memcpy(bufptr, &ee_ram_cache[i], ((EE_NUM_FLOATS - i) >= 8 ? 8 : (EE_NUM_FLOATS - i)) * sizeof(float));

        SCB_CleanDCache_by_Addr((uint32_t *)buffer, 32);
        SCB_CleanDCache_by_Addr((uint32_t *)flashword_addr, 32);

        status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_FLASHWORD, flashword_addr, (uint32_t)(uint64_t)buffer);
        if (status != HAL_OK) break;
    }

    HAL_FLASH_Lock();
    return status;
}

float EE_GetFloat(uint16_t index)
{
    if (index >= EE_NUM_FLOATS) return 0.0f;
    return ee_ram_cache[index];
}

void EE_SetFloat(uint16_t index, float value)
{
    if (index < EE_NUM_FLOATS) {
        ee_ram_cache[index] = value;
    }
}
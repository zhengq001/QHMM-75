/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32h747i_discovery_qspi.h"
#include "stm32h747i_discovery_sdram.h"
#include "stm32h747i_discovery_bus.h"
#include "stm32h747i_discovery_errno.h"
#include "../Components/otm8009a/otm8009a.h"
//#include <TouchGFXGeneratedHAL.hpp>
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
extern int32_t DSI_IO_Write(uint16_t ChannelNbr, uint16_t Reg, uint8_t *pData, uint16_t Size);
extern int32_t DSI_IO_Read(uint16_t ChannelNbr, uint16_t Reg, uint8_t *pData, uint16_t Size);

typedef union {
    float value;
    uint8_t bytes[4];
} FloatConverter;

typedef struct
{
    float adcValues[128];  // Adjust the size based on the number of ADC values
    uint16_t count;
    uint16_t min;
    uint16_t max;
    uint16_t pkpk;
}ADCfloatdata;

typedef struct
{
    float FFTValues[2];  // Adjust the size based on the number of ADC values
    uint16_t count;
}FFTfloatdata;

//typedef struct
//{
//    uint8_t CoilDriverValues[11];  // Adjust the size based on the number of ADC values
//}CoilDriverdata;

typedef struct
{
    float CoilDriverValues[5];  // Adjust the size based on the number of values.  Here INA values are [0] to [2], Thermister 1 [3], Thermistor 2 [4]
    uint16_t count;
    uint16_t min;
    uint16_t max;
    uint16_t pkpk;
}CoilDriverdata;




typedef union {
    uint8_t ID;
    uint8_t data;
} DeviceData;

typedef struct {
    char filename[14];   // Adjust size as needed for the filename on SD card
    float values[100];    // Array to hold 100 float values
} SD_FileData_t;

typedef struct {
    char filenamesArray[10][14];
    int numFiles;
} FilenamesStruct;



/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Data_Recieve_GPIO_Pin GPIO_PIN_3
#define Data_Recieve_GPIO_GPIO_Port GPIOD
#define LCD_BL_Pin GPIO_PIN_12
#define LCD_BL_GPIO_Port GPIOJ
#define FRAME_RATE_Pin GPIO_PIN_7
#define FRAME_RATE_GPIO_Port GPIOG
#define LED_Gr_Pin GPIO_PIN_12
#define LED_Gr_GPIO_Port GPIOI
#define LED_Ornag_Pin GPIO_PIN_13
#define LED_Ornag_GPIO_Port GPIOI
#define LED_Red_Pin GPIO_PIN_14
#define LED_Red_GPIO_Port GPIOI
#define LCD_RESET_Pin GPIO_PIN_3
#define LCD_RESET_GPIO_Port GPIOG
#define RENDER_TIME_Pin GPIO_PIN_2
#define RENDER_TIME_GPIO_Port GPIOG
#define MCU_ACTIVE_Pin GPIO_PIN_8
#define MCU_ACTIVE_GPIO_Port GPIOF
#define Embed_Reset_Pin GPIO_PIN_10
#define Embed_Reset_GPIO_Port GPIOF
#define PWM_Duplicate_Monitor_Pin GPIO_PIN_0
#define PWM_Duplicate_Monitor_GPIO_Port GPIOJ
#define LED_Blue_Pin GPIO_PIN_15
#define LED_Blue_GPIO_Port GPIOI
#define Motor_Reset_Pin GPIO_PIN_4
#define Motor_Reset_GPIO_Port GPIOA
#define VSYNC_FREQ_Pin GPIO_PIN_3
#define VSYNC_FREQ_GPIO_Port GPIOJ

/* USER CODE BEGIN Private defines */

#define ADC_packet_size 10
#define Display_Points 128
#define START_FRAME_SIZE 4
#define START_FRAME_VALUE 0x00
#define FLOAT_SIZE 4
#define MAX_FLOAT_ARRAY_SIZE Display_Points
#define SAMPLE_COUNT_SIZE 2

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

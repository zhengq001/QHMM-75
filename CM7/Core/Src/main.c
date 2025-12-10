/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "fatfs.h"
#include "app_touchgfx.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "string.h"
#include "SD_Card.h"
#include "stdio.h"
#include "eeprom_emul.h"

// 添加电压更新相关声明
#ifdef __cplusplus
extern "C" {
#endif

void updateUIVoltage(float voltage);

#ifdef __cplusplus
}
#endif

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* 任务相关变量 -------------------------------------------------------------*/
static float val = 3.0f;
static char tx_buf[32];  // 缓冲区，用于存放转换后的字符串

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif

#define TXBUFLEN 20

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

CRC_HandleTypeDef hcrc;

DMA2D_HandleTypeDef hdma2d;

DSI_HandleTypeDef hdsi;

JPEG_HandleTypeDef hjpeg;
MDMA_HandleTypeDef hmdma_jpeg_infifo_th;
MDMA_HandleTypeDef hmdma_jpeg_outfifo_th;

LTDC_HandleTypeDef hltdc;

QSPI_HandleTypeDef hqspi;

SD_HandleTypeDef hsd1;

SPI_HandleTypeDef hspi5;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart4;
UART_HandleTypeDef huart8;
UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_uart8_rx;
DMA_HandleTypeDef hdma_usart1_tx;

SDRAM_HandleTypeDef hsdram1;

/* Definitions for TouchGFXTask */
osThreadId_t TouchGFXTaskHandle;
const osThreadAttr_t TouchGFXTask_attributes = {
  .name = "TouchGFXTask",
  .stack_size = 3048 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for videoTask */
osThreadId_t videoTaskHandle;
const osThreadAttr_t videoTask_attributes = {
  .name = "videoTask",
  .stack_size = 1000 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for embTimeOutTask */
osThreadId_t embTimeOutTaskHandle;
const osThreadAttr_t embTimeOutTask_attributes = {
  .name = "embTimeOutTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for DataSyncErrorTa */
osThreadId_t DataSyncErrorTaHandle;
const osThreadAttr_t DataSyncErrorTa_attributes = {
  .name = "DataSyncErrorTa",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for PeripheralsTask */
osThreadId_t PeripheralsTaskHandle;
const osThreadAttr_t PeripheralsTask_attributes = {
  .name = "PeripheralsTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for motorsTask */
osThreadId_t motorsTaskHandle;
const osThreadAttr_t motorsTask_attributes = {
  .name = "motorsTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for motorTimeOutTas */
osThreadId_t motorTimeOutTasHandle;
const osThreadAttr_t motorTimeOutTas_attributes = {
  .name = "motorTimeOutTas",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for RxDataQueue */
osMessageQueueId_t RxDataQueueHandle;
const osMessageQueueAttr_t RxDataQueue_attributes = {
  .name = "RxDataQueue"
};
/* Definitions for DataBytesQueue */
osMessageQueueId_t DataBytesQueueHandle;
const osMessageQueueAttr_t DataBytesQueue_attributes = {
  .name = "DataBytesQueue"
};
/* Definitions for ADCPacketQueue */
osMessageQueueId_t ADCPacketQueueHandle;
const osMessageQueueAttr_t ADCPacketQueue_attributes = {
  .name = "ADCPacketQueue"
};
/* Definitions for ScreenValueQueue */
osMessageQueueId_t ScreenValueQueueHandle;
const osMessageQueueAttr_t ScreenValueQueue_attributes = {
  .name = "ScreenValueQueue"
};
/* Definitions for ADCDatawCountQueue */
osMessageQueueId_t ADCDatawCountQueueHandle;
const osMessageQueueAttr_t ADCDatawCountQueue_attributes = {
  .name = "ADCDatawCountQueue"
};
/* Definitions for FFTDatawCountQueue */
osMessageQueueId_t FFTDatawCountQueueHandle;
const osMessageQueueAttr_t FFTDatawCountQueue_attributes = {
  .name = "FFTDatawCountQueue"
};
/* Definitions for SamplesCountQueue */
osMessageQueueId_t SamplesCountQueueHandle;
const osMessageQueueAttr_t SamplesCountQueue_attributes = {
  .name = "SamplesCountQueue"
};
/* Definitions for EncoderTaskQueue */
osMessageQueueId_t EncoderTaskQueueHandle;
const osMessageQueueAttr_t EncoderTaskQueue_attributes = {
  .name = "EncoderTaskQueue"
};
/* Definitions for CoilDriverQueue */
osMessageQueueId_t CoilDriverQueueHandle;
const osMessageQueueAttr_t CoilDriverQueue_attributes = {
  .name = "CoilDriverQueue"
};
/* Definitions for KeyBoard_Queue */
osMessageQueueId_t KeyBoard_QueueHandle;
const osMessageQueueAttr_t KeyBoard_Queue_attributes = {
  .name = "KeyBoard_Queue"
};
/* Definitions for motorResetScanWaitQueue */
osMessageQueueId_t motorResetScanWaitQueueHandle;
const osMessageQueueAttr_t motorResetScanWaitQueue_attributes = {
  .name = "motorResetScanWaitQueue"
};
/* Definitions for ScanTimeQueue */
osMessageQueueId_t ScanTimeQueueHandle;
const osMessageQueueAttr_t ScanTimeQueue_attributes = {
  .name = "ScanTimeQueue"
};
/* USER CODE BEGIN PV */
OTM8009A_Object_t OTM8009AObj;
OTM8009A_IO_t IOCtx;

osThreadId_t printTaskHandle;
const osThreadAttr_t printTask_attributes = {
  .name = "PrintTask",
  .stack_size = 256 * 4,  // 堆栈大小，单位是字节，这里乘以4是因为在CMSIS-V2中，堆栈大小以字（4字节）为单位，但这里设置的是字节数，所以要根据实际情况调整。实际上，在CMSIS-V2中，堆栈大小的单位是字节，但是建议查看文档确认。
  .priority = (osPriority_t) osPriorityNormal,
};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
static void MX_GPIO_Init(void);
static void MX_MDMA_Init(void);
static void MX_DMA_Init(void);
static void MX_FMC_Init(void);
static void MX_QUADSPI_Init(void);
static void MX_DMA2D_Init(void);
static void MX_DSIHOST_DSI_Init(void);
static void MX_LTDC_Init(void);
static void MX_CRC_Init(void);
static void MX_JPEG_Init(void);
static void MX_SPI5_Init(void);
static void MX_UART8_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM1_Init(void);
static void MX_SDMMC1_SD_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_UART4_Init(void);
static void MX_TIM4_Init(void);
void TouchGFX_Task(void *argument);
extern void videoTaskFunc(void *argument);
void StartEmbTimeOutTask(void *argument);
void StartDataSyncErrorTask(void *argument);
void StartPeripheralsTask(void *argument);
void StartMotorTask(void *argument);
void StartMotorTimeOutTask(void *argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */



/*
These lines have been added to TouchGFXHAL.cpp to improve display speed:
setAnimationStorage((void*)0xD0180000); // right after frame buffer, to enable slide transitions.
  HAL::getInstance()->setFrameRateCompensation(true); // to make slide transitions blazing fast.
 */





uint8_t spiRxBufRawFrame2[START_FRAME_SIZE + 1 + FLOAT_SIZE * MAX_FLOAT_ARRAY_SIZE + SAMPLE_COUNT_SIZE];

/*These should be in main.h
 * #define START_FRAME_SIZE 4
#define START_FRAME_VALUE 0x00
#define FLOAT_SIZE 4
#define MAX_FLOAT_ARRAY_SIZE Display_Points
#define SAMPLE_COUNT_SIZE 2
 */

uint8_t spiRxBuf[11];      // 4 bytes for float + 2 bytes for sample count
int datacounter=0;
uint8_t UartRxBuf[27];
uint8_t gridValuesBuf[15];

uint8_t UART1rxBuf[1]={0};

float ADC_Value = 0.0;
float ADC_Packet[ADC_packet_size+1]={0.0};
int packetCounter=0;
int screenValue=1;
int screenCounter=0;
float adc_values[Display_Points]={0};
uint16_t sample_count_raw;
uint8_t DataTransmit[2];
uint8_t UartDataValid=0;
uint8_t dataValid=0;
int Voltage_Max=0;
int Voltage_Min=0;
int VoltagePkPk=0;
int errorState=0;
int DataSyncError=0;


float FFTValue[1]={0};
int fftcount=0;
float FFT[1000]={0};
int fftcountMain=0;

uint16_t timerValue=0;

uint8_t StateA=0;
uint8_t StateB=0;


//Embedded Board

uint8_t uart8Handshake=0;
uint8_t expectedID=0;
uint8_t expectedValue=0;
uint8_t embErrorCounter=0;
uint8_t simulationCounter=0;
uint8_t embSendCounter=0;
uint16_t timeOutValue=2000; //200ms timeouts (1 count = 100us)

//INA226
float current[5];          //The current is is not measured in this version, but the spi data read is used for initial settings
uint16_t UartSample_count;

//initial values of coil, bias, PGA
float initValues[5];
uint16_t dataSampleCount;

//keyboard Settings
int numpad=1;

//ADC Normal Data Array

#define Xmax 5000 //max x pixels
//int xSize=130;  //This will be set by (startx-endx)/Stepx
float lineData[Xmax];
float ADCNormalData[Xmax];
int xCount=0;
int remote=0;
int remoteEnabled=0;
char lineBuffer[32];

//Grid Values

float gridValues[9]={0,50,0.25,0,65,0.25,0,0,0};
int numPointsX;
int numPointsY;
int numPointsZ;
uint8_t gridDataSent=0;
uint16_t numPointsXValue=0;
uint16_t ADC_TimerSetting=0;

//Motor Commands

uint8_t uart4Handshake=0;
uint8_t uart4HandshakeCounter=0;
uint8_t motorsInstalledEMB=1;
uint8_t motorsInstalledDISCO=0;
float motCommand[5]={0};
uint8_t scanEnabled=0;
int lineCounterScan=0;
uint8_t UART4rxMotBuf[3]={0};
float UART4floatReply[6]={0};
int motReply=0;
int lineCompleteScan=0.0;
int yinc=0;
float lineScanSend=0.0;
int uartReplyCounter=0;
int MotCommandSent=0;
int dataSend=0;
uint8_t biDirectional=0;
uint8_t MotoResetCounter=0;
uint8_t initialReplyStatusCounter=0;
uint8_t initialReplyStatus=0;
uint8_t resetComplete=0;
uint8_t resetCounter=0;
uint8_t motPosition=0;
uint16_t motTimerValue=0;
uint16_t motTimeOutValue=0;
float timeForwardX=0;
float timeReverseX=0;
float timeForwardY=0;
float timeReverseY=0;
float estimatedLineTime=0;
float estimatedFullScanTime=0;
float remainingScanTime=0;
uint8_t scansettingsUsed=0;
uint8_t motorError=0;
uint8_t motErrorCounter=0;
uint8_t motorErrorNumber=0;
float forwardStepTime=50;
float reverseStepTime=20;
float forwardYStepTime=20;
float resetStepTime=20;
uint8_t scanComplete=0;
uint8_t TestMode=0;
float minpixelTime=8;


//UART

uint8_t DataTransmitFrame[5]={0,0,0,0,128};
uint8_t DataSendPacket[12]={0};
uint8_t UartData[12]={0};
uint8_t UartDataExport[7]={0}; //Grid data
uint8_t embCommandSent=0;

//Save And Resore Settings
float initialSettings[14]={0.00}; //restored coil,bias,PGA,Averaging,gridData,count
float settings[14]={0.00}; //current coil,bias,PGA,Averaging,gridData,count
uint8_t peripheralReply=0;
uint8_t peripheralCounter=0;
uint8_t settingsRestored=0;
uint8_t settingsSaved=0;

#define HEADER_SIZE 7
#define TERMINATOR_SIZE 1
#define LINE_SCAN_SIZE sizeof(float)

uint8_t header[HEADER_SIZE] = {0, 0, 0, 0, 128, 17, 17};
volatile uint8_t tx_ready = 1;      // DMA complete flag

void delay_us (uint16_t us)
{
	__HAL_TIM_SET_COUNTER(&htim3,0);  // set the counter value a 0
	while (__HAL_TIM_GET_COUNTER(&htim3) < us);  // wait for the counter to reach the us input in the parameter
}

void motorCommand(float motorID, float value, float steptime)
{
	motPosition=0;
	motCommand[0]=motorID;
	motCommand[1]=value;

	if (motCommand[0]==0)
	{
		if(biDirectional==0)
		{
			if (motCommand[1]>0) motCommand[2]=0.5; //use step of 0.5 for return
			if (motCommand[1]<0) motCommand[2]=gridValues[2]; //use step requested in the grid settings
		}

		if (biDirectional==1) motCommand[2]=gridValues[2];
	}
	if (motCommand[1]==1)
	{
		motCommand[2]=gridValues[5];
	}
	if (motCommand[1]==2)
	{
		motCommand[2]=gridValues[8];
	}

	if(scanEnabled==2 || scanEnabled==3) motCommand[2]=0.5;

	motCommand[3]=steptime;
	motCommand[4]=motCommand[0]+motCommand[1]+motCommand[2]+motCommand[3];
	motReply=0;
	motErrorCounter=0;

	HAL_UART_Transmit_IT(&huart4, (uint8_t*)motCommand , sizeof(motCommand));

	__HAL_TIM_SET_COUNTER(&htim4, 0); //resets counter for reply timeout


	if (motorID==0 && value<0) // right
	{
		resetComplete=2;
		osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
	}

	if (motorID==0 && value>0) // left
	{
		resetComplete=3;
		osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
	}

	if (motorID==1 && value<0) // up
	{
		resetComplete=4;
		osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
	}

	if (motorID==1 && value>0) // down
	{
		resetComplete=5;
		osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
	}





}


void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart) {
	if (huart->Instance == UART8) {
		if (__HAL_UART_GET_FLAG(huart, UART_FLAG_ORE)) {
			// Overrun Error: Clear the ORE flag
			__HAL_UART_CLEAR_OREFLAG(huart);
		}
		if (__HAL_UART_GET_FLAG(huart, UART_FLAG_FE)) {
			// Framing Error: Clear the FE flag
			__HAL_UART_CLEAR_FEFLAG(huart);
		}
		if (__HAL_UART_GET_FLAG(huart, UART_FLAG_NE)) {
			// Noise Error: Clear the NE flag
			__HAL_UART_CLEAR_NEFLAG(huart);
		}
		if (__HAL_UART_GET_FLAG(huart, UART_FLAG_PE)) {
			// Parity Error: Clear the PE flag
			__HAL_UART_CLEAR_PEFLAG(huart);
		}


		HAL_UART_Receive_IT(&huart8, (uint8_t*)UartRxBuf, sizeof(UartRxBuf));

		// Optionally log the error or take corrective action
		// Restart the UART reception to recover from the error

		//       DataSyncError=1;
	}
}


void SaveSettingsToEEPROM(float *settings)
{
	for (int i = 0; i < 14; i++) {
		EE_SetFloat(i, settings[i]);
	}
	EE_SaveToFlash();
}


void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart == &huart1)
	{
		tx_ready = 1;
	}
}

void send_uart_frame_dynamic(uint16_t numPointsX)
{
	if(remote==1)
	{
		if (!tx_ready) return;  // Previous transmission still in progress

		tx_ready = 0;  // Mark busy

		// Calculate total frame size
		size_t total_bytes = HEADER_SIZE + LINE_SCAN_SIZE + (numPointsX * sizeof(float));

		// Allocate buffer dynamically
		uint8_t *txBuffer = malloc(total_bytes);
		if (txBuffer == NULL) return;  // Safety check

		// Allocate data array dynamically
		float *values = malloc(numPointsX * sizeof(float));
		if (values == NULL)
		{
			free(txBuffer);
			return;
		}

		// Fill test float values
		for (int i = 0; i < numPointsX; i++)
		{
			values[i] = (float)i;
		}

		lineScanSend=(lineCompleteScan-1);

		// Build the frame
		uint32_t offset = 0;

		memcpy(&txBuffer[offset], header, HEADER_SIZE);
		offset += HEADER_SIZE;

		memcpy(&txBuffer[offset], &lineScanSend, sizeof(float));
		offset += sizeof(float);

		memcpy(&txBuffer[offset], lineData, numPointsX * sizeof(float));
		offset += numPointsX * sizeof(float);

		//    txBuffer[offset] = '\n';  // End-of-frame

		// Start DMA transmission
		HAL_UART_Transmit_DMA(&huart1, txBuffer, total_bytes);

		// Cleanup: You must free these later in TxCpltCallback if buffer is reused!
		// For simple use case:
		free(values);
		free(txBuffer);
	}

	if(remote==2)
	{
		if (!tx_ready) return;  // Previous transmission still in progress

		tx_ready = 0;  // Mark busy

		// Calculate total frame size
		size_t total_bytes = HEADER_SIZE + LINE_SCAN_SIZE + (numPointsX * sizeof(float));

		// Allocate buffer dynamically
		uint8_t *txBuffer = malloc(total_bytes);
		if (txBuffer == NULL) return;  // Safety check

		// Allocate data array dynamically
		float *values = malloc(numPointsX * sizeof(float));
		if (values == NULL)
		{
			free(txBuffer);
			return;
		}

		// Fill test float values
		for (int i = 0; i < numPointsX; i++)
		{
			values[i] = (float)i;
		}

		lineScanSend=(lineCompleteScan-1);

		// Build the frame
		uint32_t offset = 0;

		memcpy(&txBuffer[offset], header, HEADER_SIZE);
		offset += HEADER_SIZE;

		memcpy(&txBuffer[offset], &lineScanSend, sizeof(float));
		offset += sizeof(float);

		memcpy(&txBuffer[offset], lineData, numPointsX * sizeof(float));
		offset += numPointsX * sizeof(float);

		//    txBuffer[offset] = '\n';  // End-of-frame

		// Start DMA transmission
		HAL_UART_Transmit_DMA(&huart1, txBuffer, total_bytes);

		// Cleanup: You must free these later in TxCpltCallback if buffer is reused!
		// For simple use case:
		free(values);
		free(txBuffer);
	}

}



void pack_grid_data(float* data, uint16_t num_floats, uint16_t sample_count)
{
	int index = 0;

	// Add start frame
	memset(gridValuesBuf, 0x00, START_FRAME_SIZE); // 4-byte start frame
	index += START_FRAME_SIZE;

	// Add data type indicator
	gridValuesBuf[index++] = (num_floats == FLOAT_SIZE) ? 11 : 11;

	// Add float data
	for (uint16_t i = 0; i < num_floats; i++)
	{
		FloatConverter converter;
		converter.value = data[i];
		memcpy(&gridValuesBuf[index], converter.bytes, FLOAT_SIZE);
		index += FLOAT_SIZE;
	}

	// Add sample count
	gridValuesBuf[index++] = (sample_count >> 8) & 0xFF; // High byte
	gridValuesBuf[index++] = sample_count & 0xFF;        // Low byte

	HAL_UART_Transmit(&huart4, gridValuesBuf , sizeof(gridValuesBuf), 1);
}

void unpack_data(const uint8_t* initData, float* initValues, uint16_t* dataSampleCount, uint16_t num_floats) {
	// Unpack the float array

	for (int i = 0; i < num_floats; ++i) {
		FloatConverter converter;
		converter.bytes[0] = initData[START_FRAME_SIZE + 1 + i * 4];
		converter.bytes[1] = initData[START_FRAME_SIZE + 1 + i * 4 + 1];
		converter.bytes[2] = initData[START_FRAME_SIZE + 1 + i * 4 + 2];
		converter.bytes[3] = initData[START_FRAME_SIZE + 1 + i * 4 + 3];
		initValues[i] = converter.value;
	}

	// Unpack the sample count
	*dataSampleCount = (initData[START_FRAME_SIZE + 1 + num_floats * 4] << 8) |
			initData[START_FRAME_SIZE + 1 + num_floats * 4 + 1];
}

void receive_UartData(uint16_t num_floats) {
	//	uint16_t expected_frame_size = START_FRAME_SIZE + 1 + (num_floats * 4) + SAMPLE_COUNT_SIZE;
	UartDataValid = 1;
	HAL_UART_Receive_IT(&huart8, (uint8_t*)UartRxBuf, sizeof(UartRxBuf));

	// Check for the start frame validity
	UartDataValid = 1;

	for (int i = 0; i < START_FRAME_SIZE; ++i)
	{

		if (UartRxBuf[i] != START_FRAME_VALUE)
		{
			UartDataValid = 0;
			break;
		}
	}

	//   Check if the number of floats matches the expected value

	if (UartRxBuf[4] != 8 && UartRxBuf[4] !=10) UartDataValid = 0;

	if(UartRxBuf[4]==64 )
	{
		peripheralReply=1;
		embCommandSent=0;
		//		__HAL_TIM_SET_COUNTER(&htim3, 0);
		if (UartRxBuf[5]!=expectedID || UartRxBuf[6]!=expectedValue)
		{
			memcpy(DataSendPacket, DataTransmitFrame, 5);
			DataSendPacket[5]=expectedID;
			DataSendPacket[6]=expectedValue;
			HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
			peripheralReply=0;
			embCommandSent=1;
			__HAL_TIM_SET_COUNTER(&htim3, 0);
		}
	}

	if(UartRxBuf[4]==10)  //These are returned initial values
	{
		peripheralReply=1;
		embCommandSent=0;
		//		__HAL_TIM_SET_COUNTER(&htim3, 0);
	}



	if (UartDataValid == 1)
	{
		// Reset the timeout timer


		// Unpack and process the data

		unpack_data(UartRxBuf, current, &UartSample_count, num_floats);


		if(osMessageQueueGetSpace(CoilDriverQueueHandle)>0)
		{
			CoilDriverdata INADataPacketToSend;
			// Fill the array with float values
			for (int i = 0; i < num_floats; i++)
			{
				INADataPacketToSend.CoilDriverValues[i] = current[i];

			}

			INADataPacketToSend.count = UartSample_count;
			osMessageQueuePut(CoilDriverQueueHandle, &INADataPacketToSend, 0, 0);

			if(current[4]==1)
			{
				uart4Handshake=1;
				resetComplete=7;
				osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
				motorsInstalledEMB=1;
				motorsInstalledDISCO=0;
			}


		}
	}
	else
	{

		memcpy(DataSendPacket, DataTransmitFrame, 5);
		DataSendPacket[5]=10;
		DataSendPacket[6]=0;
		//		HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);

	}






}


void receive_UARTMOTdat()
{

	HAL_UART_Receive_IT(&huart4, (uint8_t*)UART4floatReply, sizeof(UART4floatReply));

	if(uart4Handshake==0)
	{
		HAL_GPIO_WritePin(GPIOI, GPIO_PIN_15, RESET);
		if (UART4floatReply[0]==1 && UART4floatReply[1]==1 && UART4floatReply[2]==1 && UART4floatReply[3]==1 && UART4floatReply[4]==128)
		{
			uart4Handshake=1;
			resetComplete=7; //This will indicate motor board connected successfully
			osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
			HAL_GPIO_WritePin(GPIOI, GPIO_PIN_15, RESET);

			memcpy(DataSendPacket, DataTransmitFrame, 5);
			DataSendPacket[5]=22;
			DataSendPacket[6]=0;
			expectedID=22;
			expectedValue=0; // Disco Installed
			HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
			embCommandSent=1;
			__HAL_TIM_SET_COUNTER(&htim3, 0);
			peripheralReply=0;
			motorsInstalledEMB=0;
			motorsInstalledDISCO=1;
		}
	}
	if(uart4Handshake==1)
	{
		HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_15);
		motReply=1;
		for (int x=0; x<4; x++)
		{
			if (UART4floatReply[x]!=motCommand[x]) motReply=0;
		}
		motPosition=0;
		if (UART4floatReply[5]==1)
		{
			motPosition=1; //1 command sent and received, 2 position reached
			//		__HAL_TIM_SET_COUNTER(&htim4, 0); //resets counter for reply timeout
			//This provides confirmation the command has been received so next one can be sent assuming its for a different motor
			//This can be added at a later stage since a HalDelay in the motor setup
		}

		if (scanEnabled==1 && UART4floatReply[5]==2)
		{
			if(motReply==1) uartReplyCounter++,MotCommandSent=0;
			if (uartReplyCounter==3 && biDirectional==0)
				{
					uartReplyCounter=0;
				}
			if (uartReplyCounter==4 && biDirectional==1) uartReplyCounter=0;
			HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_1);
			motPosition=2;
			resetComplete=7;
			osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
		}

		if (scanEnabled!=1 && UART4floatReply[5]==2)
		{
			if(motReply==1) MotCommandSent=0;
			if(scanEnabled==2 || scanEnabled==3) MotoResetCounter++;
			motPosition=2;
			resetComplete=7;
			osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);

		}


	}

}


void receive_UARTdat()
{


	HAL_UART_Receive_IT(&huart1, (uint8_t*)UART1rxBuf, sizeof(UART1rxBuf));

	memcpy(UartData, DataTransmitFrame, 5);
	UartData[5]=1;


	if (UART1rxBuf[0]==0x00)
	{
		remote=1;
		UartData[6]=0;
//		HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);

		//HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_14); // Data_received_LED
	}

	if (UART1rxBuf[0]==0x01)
	{
		remote=1;
		UartData[6]=1;
		HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
		//	HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_13); // Data_received_LED
	}

	if (UART1rxBuf[0]==0x02)
	{
		remote=1;
		UartData[6]=2;
		HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
		//	HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_13); // Data_received_LED
	}
	if (UART1rxBuf[0]==0x03) //transfer values to computer
	{
		remote=1;
//		send_uart_frame_dynamic(numPointsX);
//		for (int i = 0; i < ((gridValues[1]-gridValues[0])/gridValues[2]); i++)
//		{
//			snprintf(lineBuffer, 8, "%.2f,", lineData[i]);
//
//
//			// Transmit the resulting string
//			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
//		}
	}

	if (UART1rxBuf[0]==0x04) //Handshake for remote computer
	{
		remote=2;
		memcpy(UartData, DataTransmitFrame, 5);
		UartData[5]=0x1;  //128
		UartData[6]=0x1;
		HAL_UART_Transmit(&huart1, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);


	}

	if (UART1rxBuf[0]==0x05) //Remote Start Scan
	{

		if(remoteEnabled==0)
		{
			float Direct=biDirectional;
			lineCompleteScan=0;
			memcpy(UartDataExport, DataTransmitFrame, 5);
			UartDataExport[5]=0x10;
			UartDataExport[6]=0x00;
			HAL_UART_Transmit(&huart1, (uint8_t*)UartDataExport, sizeof(UartDataExport), HAL_MAX_DELAY);

			snprintf(lineBuffer, sizeof(lineBuffer), "%.2f,", gridValues[0]);
			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
			snprintf(lineBuffer, sizeof(lineBuffer), "%.4f,", gridValues[1]);
			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
			snprintf(lineBuffer, sizeof(lineBuffer), "%.4f,", gridValues[2]);
			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
			snprintf(lineBuffer, sizeof(lineBuffer), "%.2f,", gridValues[3]);
			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
			snprintf(lineBuffer, sizeof(lineBuffer), "%.2f,", gridValues[4]);
			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
			snprintf(lineBuffer, sizeof(lineBuffer), "%.4f,", gridValues[5]);
			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
			snprintf(lineBuffer, sizeof(lineBuffer), "%.2f\n", Direct);
			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
			gridDataSent=1;
			remote=2;
			remoteEnabled=1;
		}
		scanEnabled=1;

	}


	if (UART1rxBuf[0]==0x06) //Disconnect
	{
		gridDataSent=0;
		remote=0;
		remoteEnabled=0;
	}

}

void unpack_raw_frame_data(const uint8_t* bufferwFrame, float* adc_values, uint16_t* sample_count, uint16_t num_floats) {
	// Unpack the float array

	for (int i = 0; i < num_floats; ++i) {
		FloatConverter converter;
		converter.bytes[0] = bufferwFrame[START_FRAME_SIZE + 1 + i * 4];
		converter.bytes[1] = bufferwFrame[START_FRAME_SIZE + 1 + i * 4 + 1];
		converter.bytes[2] = bufferwFrame[START_FRAME_SIZE + 1 + i * 4 + 2];
		converter.bytes[3] = bufferwFrame[START_FRAME_SIZE + 1 + i * 4 + 3];
		adc_values[i] = converter.value;
	}

	// Unpack the sample count
	*sample_count = (bufferwFrame[START_FRAME_SIZE + 1 + num_floats * 4] << 8) |
			bufferwFrame[START_FRAME_SIZE + 1 + num_floats * 4 + 1];
}

void receive_adc_data_with_start_frame(uint16_t num_floats) {



	if(screenValue==0) HAL_SPI_Receive_IT(&hspi5, spiRxBufRawFrame2, sizeof(spiRxBufRawFrame2));
	if(screenValue==1) HAL_SPI_Receive_IT(&hspi5, spiRxBuf, 11);


	//	HAL_SPI_Receive_IT(&hspi5, RxBufRawFrame2, expected_frame_size);

	// Check for the start frame validity
	dataValid = 1;

	for (int i = 0; i < START_FRAME_SIZE; ++i)
	{
		if (screenValue==0)
		{
			if (spiRxBufRawFrame2[i] != START_FRAME_VALUE)
			{
				dataValid = 0;
				break;
			}
		}
		if (screenValue==1)
		{
			if (spiRxBuf[i] != START_FRAME_VALUE)
			{
				dataValid = 0;
				break;
			}
		}
		datacounter++;
	}

	//   Check if the number of floats matches the expected value
	if (screenValue==0)
	{
		if (spiRxBufRawFrame2[4] != 128) dataValid = 0;
	}
	if (screenValue==1)
	{
		if (spiRxBuf[4] != 1) dataValid = 0;
	}


	if (dataValid == 0) __HAL_TIM_SET_COUNTER(&htim3, 0);

	if (dataValid == 1) {
		// Reset the timeout timer
		//		__HAL_TIM_SET_COUNTER(&htim3, 0);

		// Unpack and process the data
		if(screenValue==0) unpack_raw_frame_data(spiRxBufRawFrame2,adc_values, &sample_count_raw, num_floats);
		if(screenValue==1) unpack_raw_frame_data(spiRxBuf, adc_values, &sample_count_raw, num_floats);




		// Place the unpacked data into the message queue if space is available
		switch (screenValue) {
		case 0:  // Raw_Data
		{

			if(osMessageQueueGetSpace(ADCDatawCountQueueHandle)>0)
			{
				ADCfloatdata adcDataPacketToSend;
				// Fill the array with 128 float values
				for (int i = 0; i < 128; i++)
				{
					adcDataPacketToSend.adcValues[i] = adc_values[i];

					if (adc_values[i]>Voltage_Max)
					{
						Voltage_Max=adc_values[i];
						adcDataPacketToSend.max = Voltage_Max;
					}
					if(Voltage_Min==0)
					{
						Voltage_Min=adc_values[i];
					}
					if (adc_values[i]<Voltage_Min)
					{
						Voltage_Min=adc_values[i];
						adcDataPacketToSend.min = Voltage_Min;
					}
					VoltagePkPk=Voltage_Max-Voltage_Min;
					adcDataPacketToSend.pkpk = VoltagePkPk;
					adcDataPacketToSend.min = Voltage_Min;
					adcDataPacketToSend.max = Voltage_Max;

				}

				adcDataPacketToSend.count = sample_count_raw;

				// Check if there is space in the queue and then add the structure to the queue
				if (osMessageQueueGetSpace(ADCDatawCountQueueHandle) > 0)
				{
					osMessageQueuePut(ADCDatawCountQueueHandle, &adcDataPacketToSend, 0, 0);
				}
			}
			break;
		}
		case 1:  // Raw_Data
		{
			if (remote==1)
			{

				ADC_Packet[packetCounter]=adc_values[0];
					packetCounter++;


					//ADCNormalData[xCount]=adc_values[0];
					//lineData[xCount]=adc_values[0];
					if (biDirectional==0) lineData[xCount]=adc_values[0];
					if (biDirectional==1 && lineCompleteScan%2==0) lineData[xCount]=adc_values[0];
					if (biDirectional==1 && lineCompleteScan%2==1) lineData[numPointsX-xCount]=adc_values[0];
					xCount++;
					if (xCount==1)
						{
							embErrorCounter=0;
							timeOutValue=2000;
						}
					if (xCount==(numPointsX))
					{
						xCount=0;
						lineCompleteScan++;
						if(lineCompleteScan==numPointsY)
						{
							scanEnabled=2;
							gridDataSent=0;
							scansettingsUsed=0;
							scanComplete=1;
						}

					}

			}

			if (remote==2 && scanEnabled==1)
			{
				ADC_Packet[packetCounter]=adc_values[0];
				packetCounter++;
				if (biDirectional==0) lineData[xCount]=adc_values[0];
				if (biDirectional==1 && lineCompleteScan%2==0) lineData[xCount]=adc_values[0];
				if (biDirectional==1 && lineCompleteScan%2==1) lineData[numPointsX-xCount]=adc_values[0];
				xCount++;
				if (xCount==1)
					{
						embErrorCounter=0;
						timeOutValue=2000;
					}
				if (xCount==(numPointsX))
				{
					xCount=0;
					lineCompleteScan++;
					if(lineCompleteScan==numPointsY)
					{
						scanEnabled=2;
						gridDataSent=0;
						scansettingsUsed=0;
						scanComplete=1;
					}

				}
				//stop ADC here
			}




			// Check if there is space in the queue and then add the structure to the queue
			if (packetCounter == ADC_packet_size)
			{
				//	if(osMessageQueueGetSpace(ADCPacketQueueHandle) > 0 && sample_count_raw>30)
				if(osMessageQueueGetSpace(ADCPacketQueueHandle))
				{
					//ADC_Packet[ADC_packet_size+1]= (float)sample_count_raw;
					ADC_Packet[ADC_packet_size]= (float)sample_count_raw;
					osMessageQueuePut(ADCPacketQueueHandle, &ADC_Packet, 0, 0);

				}
				packetCounter=0;
			}
			break;
		}
		}


		if(screenValue==0)
		{

		}

	} else {
		// If start frame is invalid, send error response

		DataSyncError=1;


	}

	// Re-enable the UART DMA reception after processing
	if(screenValue==0)  HAL_SPI_Receive_IT(&hspi5, spiRxBufRawFrame2, sizeof(spiRxBufRawFrame2));
	if(screenValue==1) HAL_SPI_Receive_IT(&hspi5, spiRxBuf, 11);

	if(errorState==1)
	{
		HAL_UART_Transmit(&huart8, (uint8_t*)DataTransmit, sizeof(DataTransmit), HAL_MAX_DELAY);
		errorState=0;
	}


}


void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)

{
	if (hspi == &hspi5)
	{

		if (screenValue==0) receive_adc_data_with_start_frame(128);
		if (screenValue==1) receive_adc_data_with_start_frame(1);

		// Toggle LEDs for indication
		HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_13); // Data_received_LED
		HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_3);  // Data_received_GPIO on extension header

	}

}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart == &huart8)
	{

		if(uart8Handshake==1)
		{
			receive_UartData(5);
			HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_14); // Data_received_LED

		}


		if(UartRxBuf[0]==0 && UartRxBuf[1]==0 && UartRxBuf[2]==0 && UartRxBuf[3]==0 && UartRxBuf[4]==128 && UartRxBuf[5]==128 && UartRxBuf[6]==128 && UartRxBuf[7]==1)
		{
			uart8Handshake=1;
			HAL_GPIO_WritePin(GPIOI, GPIO_PIN_14,RESET); // Data_received_LED
			HAL_UART_Receive_IT(&huart8, (uint8_t*)UartRxBuf, sizeof(UartRxBuf));
			peripheralReply=1;
			resetComplete=6; //This will indicate a Embedded board connected successfully
			osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
		}
	}
	if (huart == &huart1)
	{
		receive_UARTdat();
		HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_14); // Data_received_LED
	}

	if (huart == &huart4)
	{
		receive_UARTMOTdat();
		//	HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_15); // Data_received_LED
	}

}


void send_floats(float singleValue, uint8_t dataCounter)
{
    FloatConverter converter;
    converter.value = singleValue;

    memcpy(&DataSendPacket[0], DataTransmitFrame, 5);
    DataSendPacket[5] = 0x10;
    DataSendPacket[6] = 0x00;
    memcpy(&DataSendPacket[7], converter.bytes, 4);
    DataSendPacket[11] = dataCounter;

    HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);

}

// 把 float 转成字符串，保留 4 位小数，不依赖 printf 浮点支持
void float_to_str(float val, char* buf)
{
    uint32_t integer   = (uint32_t)val;
    uint32_t fractional = (uint32_t)((val - integer) * 10000 + 0.5f);  // 四舍五入

    sprintf(buf, "%lu.%04lu V\r\n", integer, fractional);
}

/* 打印任务函数 ------------------------------------------------------------*/
void PrintTask(void *argument)
{
    uint32_t tickCount = 0;

    while(1)
    {
        tickCount++;

        // 浮点数转字符串并通过串口发送
        float_to_str(val, tx_buf);
        HAL_UART_Transmit(&huart1, (uint8_t*)tx_buf, strlen(tx_buf), HAL_MAX_DELAY);

        // 每2次循环更新一次UI（约1秒一次，避免频繁更新）
        if (tickCount % 2 == 0)
        {
            // 更新UI显示的电压值
          //  updateUIVoltage(val);
        }

        // 数值增加
        val += 0.0123f;
        if(val > 3.6f) val = 3.0f;

        // 翻转LED
        HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_13);

        // FreeRTOS延时
        osDelay(500);
    }
}
/**
  * @brief  The application entry point.
  * @retval int
  */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
	int32_t timeout;

/* USER CODE END Boot_Mode_Sequence_0 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* Enable the CPU Cache */

  /* Enable I-Cache---------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache---------------------------------------------------------*/
  SCB_EnableDCache();

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
	/* Wait until CPU2 boots and enters in stop mode or timeout*/
	timeout = 0xFFFF;
	while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0));
	if ( timeout < 0 )
	{
		Error_Handler();
	}
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
/* USER CODE BEGIN Boot_Mode_Sequence_2 */
	/* When system initialization is finished, Cortex-M7 will release Cortex-M4 by means of
HSEM notification */
	/*HW semaphore Clock enable*/
	__HAL_RCC_HSEM_CLK_ENABLE();
	/*Take HSEM */
	HAL_HSEM_FastTake(HSEM_ID_0);
	/*Release HSEM in order to notify the CPU2(CM4)*/
	HAL_HSEM_Release(HSEM_ID_0,0);
	/* wait until CPU2 wakes up from stop mode */
	timeout = 0xFFFF;
	while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0));
	if ( timeout < 0 )
	{
		Error_Handler();
	}
/* USER CODE END Boot_Mode_Sequence_2 */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_MDMA_Init();
  MX_DMA_Init();
  MX_FMC_Init();
  MX_QUADSPI_Init();
  MX_DMA2D_Init();
  MX_DSIHOST_DSI_Init();
  MX_LTDC_Init();
  MX_CRC_Init();
  MX_JPEG_Init();
  MX_SPI5_Init();
  MX_UART8_Init();
  MX_TIM3_Init();
  MX_TIM1_Init();
  //MX_SDMMC1_SD_Init();
  MX_FATFS_Init();
  MX_USART1_UART_Init();
  MX_UART4_Init();
  MX_TIM4_Init();
  MX_TouchGFX_Init();
  /* Call PreOsInit function */
  MX_TouchGFX_PreOSInit();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
	/* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
	/* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
	/* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of RxDataQueue */
  RxDataQueueHandle = osMessageQueueNew (1, sizeof(uint8_t), &RxDataQueue_attributes);

  /* creation of DataBytesQueue */
  DataBytesQueueHandle = osMessageQueueNew (1, sizeof(uint8_t), &DataBytesQueue_attributes);

  /* creation of ADCPacketQueue */
  ADCPacketQueueHandle = osMessageQueueNew (1, sizeof(uint8_t), &ADCPacketQueue_attributes);

  /* creation of ScreenValueQueue */
  ScreenValueQueueHandle = osMessageQueueNew (1, sizeof(uint8_t), &ScreenValueQueue_attributes);

  /* creation of ADCDatawCountQueue */
  ADCDatawCountQueueHandle = osMessageQueueNew (16, sizeof(uint16_t), &ADCDatawCountQueue_attributes);

  /* creation of FFTDatawCountQueue */
  FFTDatawCountQueueHandle = osMessageQueueNew (16, sizeof(uint16_t), &FFTDatawCountQueue_attributes);

  /* creation of SamplesCountQueue */
  SamplesCountQueueHandle = osMessageQueueNew (10, sizeof(uint16_t), &SamplesCountQueue_attributes);

  /* creation of EncoderTaskQueue */
  EncoderTaskQueueHandle = osMessageQueueNew (16, sizeof(uint8_t), &EncoderTaskQueue_attributes);

  /* creation of CoilDriverQueue */
  CoilDriverQueueHandle = osMessageQueueNew (16, sizeof(uint8_t), &CoilDriverQueue_attributes);

  /* creation of KeyBoard_Queue */
  KeyBoard_QueueHandle = osMessageQueueNew (2, sizeof(uint8_t), &KeyBoard_Queue_attributes);

  /* creation of motorResetScanWaitQueue */
  motorResetScanWaitQueueHandle = osMessageQueueNew (5, sizeof(uint8_t), &motorResetScanWaitQueue_attributes);

  /* creation of ScanTimeQueue */
  ScanTimeQueueHandle = osMessageQueueNew (2, sizeof(uint16_t), &ScanTimeQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
	/* add queues, ... */

	/*This section is added to allow arrays and floats to be sent via the queue*/

	RxDataQueueHandle = osMessageQueueNew (1, sizeof(ADCfloatdata), &RxDataQueue_attributes);
	//	DataBytesQueueHandle = osMessageQueueNew (1, sizeof(RxBufRaw), &DataBytesQueue_attributes);
	ADCPacketQueueHandle = osMessageQueueNew (10, sizeof(ADC_Packet), &ADCPacketQueue_attributes);
	ADCDatawCountQueueHandle = osMessageQueueNew(10, sizeof(ADCfloatdata), &ADCDatawCountQueue_attributes);
	FFTDatawCountQueueHandle = osMessageQueueNew (10, sizeof(FFTfloatdata), &FFTDatawCountQueue_attributes);
	CoilDriverQueueHandle = osMessageQueueNew (16, sizeof(CoilDriverdata), &CoilDriverQueue_attributes);
	ScanTimeQueueHandle = osMessageQueueNew (2, sizeof(float), &ScanTimeQueue_attributes);

  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of TouchGFXTask */
  TouchGFXTaskHandle = osThreadNew(TouchGFX_Task, NULL, &TouchGFXTask_attributes);

  /* creation of videoTask */
  videoTaskHandle = osThreadNew(videoTaskFunc, NULL, &videoTask_attributes);

  /* creation of embTimeOutTask */
  embTimeOutTaskHandle = osThreadNew(StartEmbTimeOutTask, NULL, &embTimeOutTask_attributes);

  /* creation of DataSyncErrorTa */
  DataSyncErrorTaHandle = osThreadNew(StartDataSyncErrorTask, NULL, &DataSyncErrorTa_attributes);

  /* creation of PeripheralsTask */
  PeripheralsTaskHandle = osThreadNew(StartPeripheralsTask, NULL, &PeripheralsTask_attributes);

  /* creation of motorsTask */
  motorsTaskHandle = osThreadNew(StartMotorTask, NULL, &motorsTask_attributes);

  /* creation of motorTimeOutTas */
  motorTimeOutTasHandle = osThreadNew(StartMotorTimeOutTask, NULL, &motorTimeOutTas_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
	/* add threads, ... */

  // 方法2：手动创建
  osThreadNew(PrintTask, NULL, &printTask_attributes);

  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
	/* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1)
	{
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		/*
			  float_to_str(val, tx_buf);
			  HAL_UART_Transmit(&huart1, (uint8_t*)tx_buf, strlen(tx_buf), HAL_MAX_DELAY);

			  HAL_Delay(500);
			  val += 0.0123f;
			  if(val > 3.6f) val = 3.0f;

			  HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12);
			  HAL_Delay(500);
			  */
	}
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 512;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_0;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_HSI, RCC_MCODIV_1);
}

/**
  * @brief CRC Initialization Function
  * @param None
  * @retval None
  */
static void MX_CRC_Init(void)
{

  /* USER CODE BEGIN CRC_Init 0 */

  /* USER CODE END CRC_Init 0 */

  /* USER CODE BEGIN CRC_Init 1 */

  /* USER CODE END CRC_Init 1 */
  hcrc.Instance = CRC;
  hcrc.Init.DefaultPolynomialUse = DEFAULT_POLYNOMIAL_ENABLE;
  hcrc.Init.DefaultInitValueUse = DEFAULT_INIT_VALUE_ENABLE;
  hcrc.Init.InputDataInversionMode = CRC_INPUTDATA_INVERSION_NONE;
  hcrc.Init.OutputDataInversionMode = CRC_OUTPUTDATA_INVERSION_DISABLE;
  hcrc.InputDataFormat = CRC_INPUTDATA_FORMAT_BYTES;
  if (HAL_CRC_Init(&hcrc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CRC_Init 2 */

  /* USER CODE END CRC_Init 2 */

}

/**
  * @brief DMA2D Initialization Function
  * @param None
  * @retval None
  */
static void MX_DMA2D_Init(void)
{

  /* USER CODE BEGIN DMA2D_Init 0 */

  /* USER CODE END DMA2D_Init 0 */

  /* USER CODE BEGIN DMA2D_Init 1 */

  /* USER CODE END DMA2D_Init 1 */
  hdma2d.Instance = DMA2D;
  hdma2d.Init.Mode = DMA2D_R2M;
  hdma2d.Init.ColorMode = DMA2D_OUTPUT_RGB888;
  hdma2d.Init.OutputOffset = 0;
  if (HAL_DMA2D_Init(&hdma2d) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DMA2D_Init 2 */

  /* USER CODE END DMA2D_Init 2 */

}

/**
  * @brief DSIHOST Initialization Function
  * @param None
  * @retval None
  */
static void MX_DSIHOST_DSI_Init(void)
{

  /* USER CODE BEGIN DSIHOST_Init 0 */
	HAL_GPIO_WritePin(GPIOG , GPIO_PIN_3 , GPIO_PIN_RESET);
	HAL_Delay(20);/* wait 20 ms */
	HAL_GPIO_WritePin(GPIOG , GPIO_PIN_3, GPIO_PIN_SET);/* Deactivate XRES */
	HAL_Delay(10);/* Wait for 10ms after releasing XRES before sending commands */
  /* USER CODE END DSIHOST_Init 0 */

  DSI_PLLInitTypeDef PLLInit = {0};
  DSI_HOST_TimeoutTypeDef HostTimeouts = {0};
  DSI_PHY_TimerTypeDef PhyTimings = {0};
  DSI_LPCmdTypeDef LPCmd = {0};
  DSI_CmdCfgTypeDef CmdCfg = {0};

  /* USER CODE BEGIN DSIHOST_Init 1 */

  /* USER CODE END DSIHOST_Init 1 */
  hdsi.Instance = DSI;
  hdsi.Init.AutomaticClockLaneControl = DSI_AUTO_CLK_LANE_CTRL_DISABLE;
  hdsi.Init.TXEscapeCkdiv = 2;
  hdsi.Init.NumberOfLanes = DSI_TWO_DATA_LANES;
  PLLInit.PLLNDIV = 20;
  PLLInit.PLLIDF = DSI_PLL_IN_DIV1;
  PLLInit.PLLODF = DSI_PLL_OUT_DIV2;
  if (HAL_DSI_Init(&hdsi, &PLLInit) != HAL_OK)
  {
    Error_Handler();
  }
  HostTimeouts.TimeoutCkdiv = 1;
  HostTimeouts.HighSpeedTransmissionTimeout = 0;
  HostTimeouts.LowPowerReceptionTimeout = 0;
  HostTimeouts.HighSpeedReadTimeout = 0;
  HostTimeouts.LowPowerReadTimeout = 0;
  HostTimeouts.HighSpeedWriteTimeout = 0;
  HostTimeouts.HighSpeedWritePrespMode = DSI_HS_PM_DISABLE;
  HostTimeouts.LowPowerWriteTimeout = 0;
  HostTimeouts.BTATimeout = 0;
  if (HAL_DSI_ConfigHostTimeouts(&hdsi, &HostTimeouts) != HAL_OK)
  {
    Error_Handler();
  }
  PhyTimings.ClockLaneHS2LPTime = 20;
  PhyTimings.ClockLaneLP2HSTime = 18;
  PhyTimings.DataLaneHS2LPTime = 10;
  PhyTimings.DataLaneLP2HSTime = 13;
  PhyTimings.DataLaneMaxReadTime = 0;
  PhyTimings.StopWaitTime = 0;
  if (HAL_DSI_ConfigPhyTimer(&hdsi, &PhyTimings) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_DSI_ConfigFlowControl(&hdsi, DSI_FLOW_CONTROL_BTA) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_DSI_SetLowPowerRXFilter(&hdsi, 10000) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_DSI_ConfigErrorMonitor(&hdsi, HAL_DSI_ERROR_NONE) != HAL_OK)
  {
    Error_Handler();
  }
  LPCmd.LPGenShortWriteNoP = DSI_LP_GSW0P_ENABLE;
  LPCmd.LPGenShortWriteOneP = DSI_LP_GSW1P_ENABLE;
  LPCmd.LPGenShortWriteTwoP = DSI_LP_GSW2P_ENABLE;
  LPCmd.LPGenShortReadNoP = DSI_LP_GSR0P_ENABLE;
  LPCmd.LPGenShortReadOneP = DSI_LP_GSR1P_ENABLE;
  LPCmd.LPGenShortReadTwoP = DSI_LP_GSR2P_ENABLE;
  LPCmd.LPGenLongWrite = DSI_LP_GLW_ENABLE;
  LPCmd.LPDcsShortWriteNoP = DSI_LP_DSW0P_ENABLE;
  LPCmd.LPDcsShortWriteOneP = DSI_LP_DSW1P_ENABLE;
  LPCmd.LPDcsShortReadNoP = DSI_LP_DSR0P_ENABLE;
  LPCmd.LPDcsLongWrite = DSI_LP_DLW_ENABLE;
  LPCmd.LPMaxReadPacket = DSI_LP_MRDP_ENABLE;
  LPCmd.AcknowledgeRequest = DSI_ACKNOWLEDGE_ENABLE;
  if (HAL_DSI_ConfigCommand(&hdsi, &LPCmd) != HAL_OK)
  {
    Error_Handler();
  }
  CmdCfg.VirtualChannelID = 0;
  CmdCfg.ColorCoding = DSI_RGB888;
  CmdCfg.CommandSize = 400;
  CmdCfg.TearingEffectSource = DSI_TE_EXTERNAL;
  CmdCfg.TearingEffectPolarity = DSI_TE_RISING_EDGE;
  CmdCfg.HSPolarity = DSI_HSYNC_ACTIVE_HIGH;
  CmdCfg.VSPolarity = DSI_VSYNC_ACTIVE_HIGH;
  CmdCfg.DEPolarity = DSI_DATA_ENABLE_ACTIVE_HIGH;
  CmdCfg.VSyncPol = DSI_VSYNC_RISING;
  CmdCfg.AutomaticRefresh = DSI_AR_DISABLE;
  CmdCfg.TEAcknowledgeRequest = DSI_TE_ACKNOWLEDGE_ENABLE;
  if (HAL_DSI_ConfigAdaptedCommandMode(&hdsi, &CmdCfg) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_DSI_SetGenericVCID(&hdsi, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DSIHOST_Init 2 */

  /* USER CODE END DSIHOST_Init 2 */

}

/**
  * @brief JPEG Initialization Function
  * @param None
  * @retval None
  */
static void MX_JPEG_Init(void)
{

  /* USER CODE BEGIN JPEG_Init 0 */

  /* USER CODE END JPEG_Init 0 */

  /* USER CODE BEGIN JPEG_Init 1 */

  /* USER CODE END JPEG_Init 1 */
  hjpeg.Instance = JPEG;
  if (HAL_JPEG_Init(&hjpeg) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN JPEG_Init 2 */

  /* USER CODE END JPEG_Init 2 */

}

/**
  * @brief LTDC Initialization Function
  * @param None
  * @retval None
  */
static void MX_LTDC_Init(void)
{

  /* USER CODE BEGIN LTDC_Init 0 */

  /* USER CODE END LTDC_Init 0 */

  LTDC_LayerCfgTypeDef pLayerCfg = {0};

  /* USER CODE BEGIN LTDC_Init 1 */

  /* USER CODE END LTDC_Init 1 */
  hltdc.Instance = LTDC;
  hltdc.Init.HSPolarity = LTDC_HSPOLARITY_AH;
  hltdc.Init.VSPolarity = LTDC_VSPOLARITY_AH;
  hltdc.Init.DEPolarity = LTDC_DEPOLARITY_AL;
  hltdc.Init.PCPolarity = LTDC_PCPOLARITY_IPC;
  hltdc.Init.HorizontalSync = 0;
  hltdc.Init.VerticalSync = 0;
  hltdc.Init.AccumulatedHBP = 2;
  hltdc.Init.AccumulatedVBP = 2;
  hltdc.Init.AccumulatedActiveW = 402;
  hltdc.Init.AccumulatedActiveH = 482;
  hltdc.Init.TotalWidth = 403;
  hltdc.Init.TotalHeigh = 483;
  hltdc.Init.Backcolor.Blue = 0;
  hltdc.Init.Backcolor.Green = 0;
  hltdc.Init.Backcolor.Red = 0;
  if (HAL_LTDC_Init(&hltdc) != HAL_OK)
  {
    Error_Handler();
  }
  pLayerCfg.WindowX0 = 0;
  pLayerCfg.WindowX1 = 400;
  pLayerCfg.WindowY0 = 0;
  pLayerCfg.WindowY1 = 480;
  pLayerCfg.PixelFormat = LTDC_PIXEL_FORMAT_RGB888;
  pLayerCfg.Alpha = 255;
  pLayerCfg.Alpha0 = 0;
  pLayerCfg.BlendingFactor1 = LTDC_BLENDING_FACTOR1_PAxCA;
  pLayerCfg.BlendingFactor2 = LTDC_BLENDING_FACTOR2_PAxCA;
  pLayerCfg.FBStartAdress = 0xD0000000;
  pLayerCfg.ImageWidth = 400;
  pLayerCfg.ImageHeight = 480;
  pLayerCfg.Backcolor.Blue = 0;
  pLayerCfg.Backcolor.Green = 0;
  pLayerCfg.Backcolor.Red = 0;
  if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LTDC_Init 2 */

	/* Configure DSI PHY HS2LP and LP2HS timings */

	__HAL_LTDC_DISABLE(&hltdc);
	DSI_LPCmdTypeDef LPCmd;

	HAL_DSI_Start(&hdsi);

	/* Configure the audio driver */
	IOCtx.Address     = 0;
	IOCtx.GetTick     = BSP_GetTick;
	IOCtx.WriteReg    = DSI_IO_Write;
	IOCtx.ReadReg     = DSI_IO_Read;
	OTM8009A_RegisterBusIO(&OTM8009AObj, &IOCtx);

	OTM8009A_Init(&OTM8009AObj ,OTM8009A_FORMAT_RGB888, OTM8009A_ORIENTATION_LANDSCAPE);
	HAL_DSI_ShortWrite(&hdsi, 0, DSI_DCS_SHORT_PKT_WRITE_P1, OTM8009A_CMD_DISPOFF, 0x00);

	LPCmd.LPGenShortWriteNoP = DSI_LP_GSW0P_DISABLE;
	LPCmd.LPGenShortWriteOneP = DSI_LP_GSW1P_DISABLE;
	LPCmd.LPGenShortWriteTwoP = DSI_LP_GSW2P_DISABLE;
	LPCmd.LPGenShortReadNoP = DSI_LP_GSR0P_DISABLE;
	LPCmd.LPGenShortReadOneP = DSI_LP_GSR1P_DISABLE;
	LPCmd.LPGenShortReadTwoP = DSI_LP_GSR2P_DISABLE;
	LPCmd.LPGenLongWrite = DSI_LP_GLW_DISABLE;
	LPCmd.LPDcsShortWriteNoP = DSI_LP_DSW0P_DISABLE;
	LPCmd.LPDcsShortWriteOneP = DSI_LP_DSW1P_DISABLE;
	LPCmd.LPDcsShortReadNoP = DSI_LP_DSR0P_DISABLE;
	LPCmd.LPDcsLongWrite = DSI_LP_DLW_DISABLE;
	HAL_DSI_ConfigCommand(&hdsi, &LPCmd);

	HAL_LTDC_SetPitch(&hltdc, 800, 0);
	__HAL_LTDC_ENABLE(&hltdc);
  /* USER CODE END LTDC_Init 2 */

}

/**
  * @brief QUADSPI Initialization Function
  * @param None
  * @retval None
  */
static void MX_QUADSPI_Init(void)
{

  /* USER CODE BEGIN QUADSPI_Init 0 */

  /* USER CODE END QUADSPI_Init 0 */

  /* USER CODE BEGIN QUADSPI_Init 1 */

  /* USER CODE END QUADSPI_Init 1 */
  /* QUADSPI parameter configuration*/
  hqspi.Instance = QUADSPI;
  hqspi.Init.ClockPrescaler = 3;
  hqspi.Init.FifoThreshold = 1;
  hqspi.Init.SampleShifting = QSPI_SAMPLE_SHIFTING_NONE;
  hqspi.Init.FlashSize = 1;
  hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_1_CYCLE;
  hqspi.Init.ClockMode = QSPI_CLOCK_MODE_0;
  hqspi.Init.DualFlash = QSPI_DUALFLASH_ENABLE;
  if (HAL_QSPI_Init(&hqspi) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN QUADSPI_Init 2 */
	BSP_QSPI_Init_t init ;
	init.InterfaceMode=MT25TL01G_QPI_MODE;
	init.TransferRate= MT25TL01G_DTR_TRANSFER ;
	init.DualFlashMode= MT25TL01G_DUALFLASH_ENABLE;
	if (BSP_QSPI_Init(0,&init) != BSP_ERROR_NONE)
	{
		Error_Handler();
	}
	if (BSP_QSPI_EnableMemoryMappedMode(0) != BSP_ERROR_NONE)
	{
		Error_Handler();
	}
  /* USER CODE END QUADSPI_Init 2 */

}

/**
  * @brief SDMMC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SDMMC1_SD_Init(void)
{

  /* USER CODE BEGIN SDMMC1_Init 0 */

  /* USER CODE END SDMMC1_Init 0 */

  /* USER CODE BEGIN SDMMC1_Init 1 */

  /* USER CODE END SDMMC1_Init 1 */
  hsd1.Instance = SDMMC1;
  hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
  hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
  hsd1.Init.BusWide = SDMMC_BUS_WIDE_4B;
  hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;
  hsd1.Init.ClockDiv = 4;
  if (HAL_SD_Init(&hsd1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SDMMC1_Init 2 */

  /* USER CODE END SDMMC1_Init 2 */

}

/**
  * @brief SPI5 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI5_Init(void)
{

  /* USER CODE BEGIN SPI5_Init 0 */

  /* USER CODE END SPI5_Init 0 */

  /* USER CODE BEGIN SPI5_Init 1 */

  /* USER CODE END SPI5_Init 1 */
  /* SPI5 parameter configuration*/
  hspi5.Instance = SPI5;
  hspi5.Init.Mode = SPI_MODE_SLAVE;
  hspi5.Init.Direction = SPI_DIRECTION_2LINES;
  hspi5.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi5.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi5.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi5.Init.NSS = SPI_NSS_SOFT;
  hspi5.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi5.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi5.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi5.Init.CRCPolynomial = 0x0;
  hspi5.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  hspi5.Init.NSSPolarity = SPI_NSS_POLARITY_LOW;
  hspi5.Init.FifoThreshold = SPI_FIFO_THRESHOLD_01DATA;
  hspi5.Init.TxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
  hspi5.Init.RxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
  hspi5.Init.MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
  hspi5.Init.MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
  hspi5.Init.MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE;
  hspi5.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE;
  hspi5.Init.IOSwap = SPI_IO_SWAP_DISABLE;
  if (HAL_SPI_Init(&hspi5) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI5_Init 2 */

  /* USER CODE END SPI5_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 128-1;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 50-1;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TOGGLE;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_OC_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 12800-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 65535;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 12800-1;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 65535;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief UART4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART4_Init(void)
{

  /* USER CODE BEGIN UART4_Init 0 */

  /* USER CODE END UART4_Init 0 */

  /* USER CODE BEGIN UART4_Init 1 */

  /* USER CODE END UART4_Init 1 */
  huart4.Instance = UART4;
  huart4.Init.BaudRate = 115200;
  huart4.Init.WordLength = UART_WORDLENGTH_8B;
  huart4.Init.StopBits = UART_STOPBITS_1;
  huart4.Init.Parity = UART_PARITY_NONE;
  huart4.Init.Mode = UART_MODE_TX_RX;
  huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart4.Init.OverSampling = UART_OVERSAMPLING_16;
  huart4.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart4.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart4.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart4) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart4, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart4, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART4_Init 2 */

  /* USER CODE END UART4_Init 2 */

}

/**
  * @brief UART8 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART8_Init(void)
{

  /* USER CODE BEGIN UART8_Init 0 */

  /* USER CODE END UART8_Init 0 */

  /* USER CODE BEGIN UART8_Init 1 */

  /* USER CODE END UART8_Init 1 */
  huart8.Instance = UART8;
  huart8.Init.BaudRate = 1152000;
  huart8.Init.WordLength = UART_WORDLENGTH_8B;
  huart8.Init.StopBits = UART_STOPBITS_1;
  huart8.Init.Parity = UART_PARITY_NONE;
  huart8.Init.Mode = UART_MODE_TX_RX;
  huart8.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart8.Init.OverSampling = UART_OVERSAMPLING_16;
  huart8.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart8.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart8.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart8, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart8, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart8) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART8_Init 2 */

  /* USER CODE END UART8_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream0_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
  /* DMA1_Stream1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);

}

/**
  * Enable MDMA controller clock
  */
static void MX_MDMA_Init(void)
{

  /* MDMA controller clock enable */
  __HAL_RCC_MDMA_CLK_ENABLE();
  /* Local variables */

  /* MDMA interrupt initialization */
  /* MDMA_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(MDMA_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(MDMA_IRQn);

}

/* FMC initialization function */
void MX_FMC_Init(void)
{

  /* USER CODE BEGIN FMC_Init 0 */

  /* USER CODE END FMC_Init 0 */

  FMC_SDRAM_TimingTypeDef SdramTiming = {0};

  /* USER CODE BEGIN FMC_Init 1 */
	FMC_Bank1_R->BTCR[0] &= ~FMC_BCRx_MBKEN;
  /* USER CODE END FMC_Init 1 */

  /** Perform the SDRAM1 memory initialization sequence
  */
  hsdram1.Instance = FMC_SDRAM_DEVICE;
  /* hsdram1.Init */
  hsdram1.Init.SDBank = FMC_SDRAM_BANK2;
  hsdram1.Init.ColumnBitsNumber = FMC_SDRAM_COLUMN_BITS_NUM_9;
  hsdram1.Init.RowBitsNumber = FMC_SDRAM_ROW_BITS_NUM_12;
  hsdram1.Init.MemoryDataWidth = FMC_SDRAM_MEM_BUS_WIDTH_32;
  hsdram1.Init.InternalBankNumber = FMC_SDRAM_INTERN_BANKS_NUM_4;
  hsdram1.Init.CASLatency = FMC_SDRAM_CAS_LATENCY_3;
  hsdram1.Init.WriteProtection = FMC_SDRAM_WRITE_PROTECTION_DISABLE;
  hsdram1.Init.SDClockPeriod = FMC_SDRAM_CLOCK_PERIOD_2;
  hsdram1.Init.ReadBurst = FMC_SDRAM_RBURST_ENABLE;
  hsdram1.Init.ReadPipeDelay = FMC_SDRAM_RPIPE_DELAY_0;
  /* SdramTiming */
  SdramTiming.LoadToActiveDelay = 2;
  SdramTiming.ExitSelfRefreshDelay = 7;
  SdramTiming.SelfRefreshTime = 4;
  SdramTiming.RowCycleDelay = 7;
  SdramTiming.WriteRecoveryTime = 3;
  SdramTiming.RPDelay = 2;
  SdramTiming.RCDDelay = 2;

  if (HAL_SDRAM_Init(&hsdram1, &SdramTiming) != HAL_OK)
  {
    Error_Handler( );
  }

  /* USER CODE BEGIN FMC_Init 2 */
	BSP_SDRAM_DeInit(0);
	if(BSP_SDRAM_Init(0) != BSP_ERROR_NONE)
	{
		Error_Handler();
	}
  /* USER CODE END FMC_Init 2 */
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOJ_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOK_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(Data_Recieve_GPIO_GPIO_Port, Data_Recieve_GPIO_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOJ, LCD_BL_Pin|PWM_Duplicate_Monitor_Pin|VSYNC_FREQ_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOG, FRAME_RATE_Pin|LCD_RESET_Pin|RENDER_TIME_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOI, LED_Gr_Pin|LED_Ornag_Pin|LED_Blue_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_Red_GPIO_Port, LED_Red_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MCU_ACTIVE_GPIO_Port, MCU_ACTIVE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(Embed_Reset_GPIO_Port, Embed_Reset_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(Motor_Reset_GPIO_Port, Motor_Reset_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : Data_Recieve_GPIO_Pin */
  GPIO_InitStruct.Pin = Data_Recieve_GPIO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Data_Recieve_GPIO_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LCD_BL_Pin PWM_Duplicate_Monitor_Pin VSYNC_FREQ_Pin */
  GPIO_InitStruct.Pin = LCD_BL_Pin|PWM_Duplicate_Monitor_Pin|VSYNC_FREQ_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOJ, &GPIO_InitStruct);

  /*Configure GPIO pin : PI8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

  /*Configure GPIO pin : PA8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF0_MCO;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : FRAME_RATE_Pin RENDER_TIME_Pin */
  GPIO_InitStruct.Pin = FRAME_RATE_Pin|RENDER_TIME_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_Gr_Pin LED_Ornag_Pin LED_Red_Pin LED_Blue_Pin */
  GPIO_InitStruct.Pin = LED_Gr_Pin|LED_Ornag_Pin|LED_Red_Pin|LED_Blue_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_RESET_Pin */
  GPIO_InitStruct.Pin = LCD_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(LCD_RESET_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : MCU_ACTIVE_Pin */
  GPIO_InitStruct.Pin = MCU_ACTIVE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(MCU_ACTIVE_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Embed_Reset_Pin */
  GPIO_InitStruct.Pin = Embed_Reset_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Embed_Reset_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Motor_Reset_Pin */
  GPIO_InitStruct.Pin = Motor_Reset_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Motor_Reset_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

uint32_t pwm_period = 49; // For 20 kHz PWM frequency
uint32_t pwm_pulse = 0;   // Initial duty cycle (0%)

void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim)
{

	if (htim->Instance == TIM1 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
	{
		HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_12, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_0, GPIO_PIN_RESET);
	}
	if (htim->Instance == TIM1 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
	{
		HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_12, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_0, GPIO_PIN_SET);
	}
}

void Set_Backlight_Brightness(uint8_t brightness_percent)
{
	if (brightness_percent > 100)
		brightness_percent = 100;

	// Calculate pulse value based on duty cycle
	pwm_pulse = ((pwm_period + 1) * brightness_percent) / 100 - 1;

	// Ensure that the pulse value does not exceed pwm_period
	if (pwm_pulse > pwm_period)
		pwm_pulse = pwm_period;

	// Update the compare value for TIM1

	HAL_TIM_OC_Stop_IT(&htim1, TIM_CHANNEL_1);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, pwm_pulse);
	HAL_TIM_OC_Start_IT(&htim1, TIM_CHANNEL_1);

}

void Start_PWM(void)
{
	if (HAL_TIM_OC_Start_IT(&htim1, TIM_CHANNEL_1) != HAL_OK)
	{
		// Starting Error
		Error_Handler();
	}
	if (HAL_TIM_OC_Start_IT(&htim1, TIM_CHANNEL_2) != HAL_OK)
	{
		// Starting Error
		Error_Handler();
	}
}


// C++接口包装函数，用于从C代码更新电压值
#ifdef __cplusplus
extern "C" {
#endif

void updateUIVoltage(float voltage)
{
    // 这里需要调用Model的方法，但由于是C代码，我们通过全局函数实现
    // 这个函数需要在C++文件中实现
    extern void updateModelVoltage(float voltage);
    updateModelVoltage(voltage);
}

#ifdef __cplusplus
}
#endif
/* USER CODE END 4 */

/* USER CODE BEGIN Header_TouchGFX_Task */
/**
 * @brief  Function implementing the TouchGFXTask thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_TouchGFX_Task */
__weak void TouchGFX_Task(void *argument)
{
  /* USER CODE BEGIN 5 */

	/* Infinite loop */
	for(;;)
	{


		osDelay(1);
	}
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_StartEmbTimeOutTask */
/**
 * @brief Function implementing the embTimeOutTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartEmbTimeOutTask */
void StartEmbTimeOutTask(void *argument)
{
  /* USER CODE BEGIN StartEmbTimeOutTask */

	HAL_TIM_Base_Start(&htim3);
	/* Infinite loop */
	for(;;)
	{

		timerValue=__HAL_TIM_GET_COUNTER(&htim3);

		if(timerValue>timeOutValue && embCommandSent==1 && scanEnabled!=2 && xCount==0) //Only operates if scan is not being reset
		{
			if(embErrorCounter<10) //First try resend (soft error)
			{
//				memcpy(DataSendPacket, DataTransmitFrame, 5);
//				DataSendPacket[5]=expectedID;
//				DataSendPacket[6]=expectedValue;
//				HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
//				peripheralReply=0;
//				embCommandSent=1;
//				embSendCounter++;
//				if (scanEnabled==1)scanEnabled=3;
//				__HAL_TIM_SET_COUNTER(&htim3, 0);
				resetComplete=11; //This will indicate a Embedded board error
				osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
				embErrorCounter++;
				timeOutValue=10000;
				embCommandSent=0;
			}

			if(embErrorCounter==10) //Hard Error
			{
				HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, RESET);  //embedded board reset
				osDelay(100);
				HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, SET);
				HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, RESET);  //embedded board reset
				osDelay(100);
				HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, SET);
				osDelay(100);
				uart8Handshake=0;
				embCommandSent=0;
				peripheralCounter=0;
				if (scanEnabled==1)scanEnabled=3;
				resetComplete=8; //This will indicate a Embedded board error
				osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
				embErrorCounter++;
				embSendCounter=0;
				timeOutValue=2000;
			}
		}
		osDelay(1);
	}
  /* USER CODE END StartEmbTimeOutTask */
}

/* USER CODE BEGIN Header_StartDataSyncErrorTask */
/**
 * @brief Function implementing the DataSyncErrorTa thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartDataSyncErrorTask */
void StartDataSyncErrorTask(void *argument)
{
  /* USER CODE BEGIN StartDataSyncErrorTask */
	/* Infinite loop */
	for(;;)
	{

		if(DataSyncError==1)
		{

		}
		DataSyncError=0;

		osDelay(1);
	}
  /* USER CODE END StartDataSyncErrorTask */
}

/* USER CODE BEGIN Header_StartPeripheralsTask */
/**
 * @brief Function implementing the PeripheralsTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartPeripheralsTask */
void StartPeripheralsTask(void *argument)
{
  /* USER CODE BEGIN StartPeripheralsTask */

	HAL_UART_Abort_IT(&huart8);
	__HAL_UART_FLUSH_DRREGISTER(&huart8);
	HAL_UART_Receive_IT(&huart8, (uint8_t*)UartRxBuf, sizeof(UartRxBuf));
	HAL_UART_Receive_IT(&huart1, (uint8_t*)UART1rxBuf, sizeof(UART1rxBuf));
	HAL_UART_Receive_IT(&huart4, (uint8_t*)UART4floatReply, sizeof(UART4floatReply));

	if(screenValue==0) HAL_SPI_Receive_IT(&hspi5, spiRxBufRawFrame2, sizeof(spiRxBufRawFrame2));
	if(screenValue==1) HAL_SPI_Receive_IT(&hspi5, spiRxBuf, sizeof(spiRxBuf));

	float Uart4Init[5]={0,0,0,0,128};
	uint8_t Uart8Init[12]={0,0,0,0,128,128,128,0,0,0,0,0};

	SD_Detect();
	EE_Init();
	Start_PWM();
	Set_Backlight_Brightness(50);
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3); //3 worked before adjusting the screen control via a timer

	HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, RESET);  //embedded board reset
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, RESET);   //motor board reset
	osDelay(100);
	HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, SET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, SET);
	HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, RESET);  //embedded board reset
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, RESET);   //motor board reset
	osDelay(100);
	HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, SET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, SET);


	for (int i = 0; i < 14; i++) //Restores data stored in EEPROM
	{
		initialSettings[i]=EE_GetFloat(i);
		settings[i] = initialSettings[i];
	}

	if(initialSettings[3]==0) // This is the number of averages which must be never 0 and indicates values are invalid ==> restore 'safe' values
	{
		settings[0]=1;	//coil
		settings[1]=1;	//bias
		settings[2]=1;	//PGA
		settings[3]=5;	//averaging
		settings[4]=0;	//start x
		settings[5]=65;	//end x
		settings[6]=0.5;	//step x
		settings[7]=0;	//start y
		settings[8]=70;	//end y
		settings[9]=0.5;	//step y
		settings[10]=0;	//start z
		settings[11]=0;	//end z
		settings[12]=0;	//step z
		settings[13]=0;	//direction

		resetComplete=10;

		osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
		initialReplyStatusCounter=0;

	}

	for (int i = 0; i < 9; i++) //Restores grid Data
	{
		gridValues[i]=settings[4+i];
	}

	biDirectional=initialSettings[13];



	/* Infinite loop */
	for(;;)
	{
		//	  SD_Detect();



		if(uart8Handshake==0) //Embedded board
		{
			osDelay(100);
			HAL_UART_DeInit(&huart8);
			osDelay(100);
			HAL_UART_Init(&huart8);
			osDelay(100);
			HAL_UART_Receive_IT(&huart8, (uint8_t*)UartRxBuf, sizeof(UartRxBuf));
			HAL_UART_Transmit(&huart8, (uint8_t*)Uart8Init, sizeof(Uart8Init), HAL_MAX_DELAY);
			HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_14);
			osDelay(100);
		}

				if(uart4Handshake==0 && peripheralCounter>=5) //Motors
				{
					osDelay(100);
					HAL_UART_DeInit(&huart4);
					osDelay(10);
					HAL_UART_Init(&huart4);
					osDelay(10);
					HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12);
					HAL_UART_Receive_IT(&huart4, (uint8_t*)UART4floatReply, sizeof(UART4floatReply));
					HAL_UART_Transmit(&huart4, (uint8_t*)Uart4Init, sizeof(Uart4Init), HAL_MAX_DELAY);
					HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_15);
					uart4HandshakeCounter++;

					if(uart4Handshake==0 && uart4HandshakeCounter==10)
					{
						memcpy(DataSendPacket, DataTransmitFrame, 5);
						DataSendPacket[5]=23;
						DataSendPacket[6]=0;
						expectedID=23;
						expectedValue=0;
						HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
						embCommandSent=1;
						__HAL_TIM_SET_COUNTER(&htim3, 0);
						peripheralReply=0;
						peripheralCounter++;
					}


		//			if(current[4]==1)
		//			{
		//				uart4Handshake=1;
		//				resetComplete=7;
		//				osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
		//			}
					osDelay(100);
				}



		//		if (settingsRestored==0 && peripheralCounter==0) restoreSettings(), settingsRestored=1, peripheralCounter++;



		if(uart8Handshake==1)
		{
	//		osDelay(1000);

			if (peripheralReply==1 && peripheralCounter==0) //restoring settings from EEPROM, then sending over UART and confirming values
			{
				memcpy(DataSendPacket, DataTransmitFrame, 5);
				DataSendPacket[5]=4;
				DataSendPacket[6]=settings[0];
				expectedID=4;
				expectedValue=settings[0];
				HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
				embCommandSent=1;
				__HAL_TIM_SET_COUNTER(&htim3, 0);
				peripheralReply=0;
				peripheralCounter++;
			}

			if (peripheralReply==1 && peripheralCounter==1)
			{
				memcpy(DataSendPacket, DataTransmitFrame, 5);
				DataSendPacket[5]=5;
				DataSendPacket[6]=settings[1];
				expectedID=5;
				expectedValue=settings[1];
				HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
				embCommandSent=1;
				__HAL_TIM_SET_COUNTER(&htim3, 0);
				peripheralReply=0;
				peripheralCounter++;
			}

			if (peripheralReply==1 && peripheralCounter==2)
			{
				memcpy(DataSendPacket, DataTransmitFrame, 5);
				DataSendPacket[5]=2;
				DataSendPacket[6]=settings[2];
				expectedID=2;
				expectedValue=settings[2];
				HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
				embCommandSent=1;
				__HAL_TIM_SET_COUNTER(&htim3, 0);
				peripheralReply=0;
				peripheralCounter++;
			}

			if (peripheralReply==1 && peripheralCounter==3)
			{
				memcpy(DataSendPacket, DataTransmitFrame, 5);
				DataSendPacket[5]=6;
				DataSendPacket[6]=settings[3];
				expectedID=6;
				expectedValue=settings[3];
				HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
				embCommandSent=1;
				__HAL_TIM_SET_COUNTER(&htim3, 0);
				peripheralReply=0;
				peripheralCounter++;
			}

//			if (peripheralReply==1 && peripheralCounter==4)
//			{
//				memcpy(DataSendPacket, DataTransmitFrame, 5);
//				DataSendPacket[5]=22;
//				DataSendPacket[6]=uart8Handshake;
//				expectedID=22;
//				expectedValue=uart8Handshake;
//				HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
//				embCommandSent=1;
//				__HAL_TIM_SET_COUNTER(&htim3, 0);
//				peripheralReply=0;
//				peripheralCounter++;
//			}


			if (peripheralReply==1 && peripheralCounter==4)
			{
				memcpy(DataSendPacket, DataTransmitFrame, 5);
				DataSendPacket[5]=10;
				DataSendPacket[6]=0;
				expectedID=10;
				expectedValue=0;
				HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
				embCommandSent=1;
				__HAL_TIM_SET_COUNTER(&htim3, 0);
				peripheralReply=0;
				peripheralCounter++;
				HAL_GPIO_WritePin(GPIOI, GPIO_PIN_14,RESET);
			}

		}




		osDelay(20);
	}
  /* USER CODE END StartPeripheralsTask */
}

/* USER CODE BEGIN Header_StartMotorTask */
/**
 * @brief Function implementing the motorsTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartMotorTask */
void StartMotorTask(void *argument)
{
  /* USER CODE BEGIN StartMotorTask */
	/* Infinite loop */
	for(;;)
	{

//		if (lineCompleteScan==5)
//		{
//			if(embSendCounter==0) //First try resend
//						{
//							memcpy(DataSendPacket, DataTransmitFrame, 5);
//							DataSendPacket[5]=expectedID;
//							DataSendPacket[6]=expectedValue;
//							HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
//							peripheralReply=0;
//							embCommandSent=1;
//							embSendCounter++;
//							if (scanEnabled==1)scanEnabled=3;
//							resetComplete=8; //This will indicate a Embedded board error
////							osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
////							embErrorCounter++;
//						}
//		}

//						if (lineCompleteScan==5 && simulationCounter==0 && uartReplyCounter==2 && xCount>10) //This is a test to simulate emb communication loss
//							{
//				  			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, RESET);  //embedded board reset
//				  			osDelay(100);
//				  			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, SET);
//				  			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, RESET);  //embedded board reset
//				  			osDelay(100);
//				  			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, SET);
//				  			osDelay(100);
//				  			uart8Handshake=0;
//				  			embCommandSent=0;
//				  			peripheralCounter=0;
//				  			if (scanEnabled==1) scanEnabled=3;
//				  			simulationCounter++;
//							resetComplete=8; //This will indicate a Embedded board error
//							osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
//							embErrorCounter++;
//							}

		if(uart4Handshake==1 && scanEnabled==1 && uart8Handshake==1)
		{
			if(scansettingsUsed==0)
			{
			    if(gridValues[2]==0.500)
			    {
			    	ADC_TimerSetting=20-1;
			    	forwardStepTime=minpixelTime*settings[3];
			    }

			    if(gridValues[2]==0.250)
			    {
			    	ADC_TimerSetting=(20-1);
			    	forwardStepTime=minpixelTime*settings[3];
			    }

			    if(gridValues[2]==0.125)
			    {
			    	ADC_TimerSetting=(20-1);
			    	forwardStepTime=(minpixelTime*settings[3]);
			    }

			    if(gridValues[2]==0.0625)
			    {
			    	ADC_TimerSetting=5-1;
			    	forwardStepTime=(minpixelTime/4)*settings[3];
			    }

				numPointsX=(int)((double) (gridValues[1]-gridValues[0])/gridValues[2]);
				numPointsY=(int)((double) (gridValues[4]-gridValues[3])/gridValues[5]);
				numPointsZ=(int)((double) (gridValues[6]-gridValues[7])/gridValues[8]);

				timeForwardX=(numPointsX*forwardStepTime)+100;
				if(gridValues[2]==0.0625) timeReverseX=((numPointsX/5)*reverseStepTime)+100;
				else timeReverseX=(numPointsX*reverseStepTime)+100;
				timeForwardY=forwardYStepTime+100;
				timeReverseY=forwardYStepTime+100;

				if(biDirectional==0)
				{
					estimatedLineTime=(timeForwardX+timeReverseX+timeForwardY)/1000; //in seconds
					estimatedFullScanTime=((estimatedLineTime)*numPointsY);
					remainingScanTime=(estimatedFullScanTime-(estimatedLineTime*lineCompleteScan));
					osMessageQueuePut(ScanTimeQueueHandle, &remainingScanTime, 0, 0);
					scansettingsUsed++;
				}

				if(biDirectional==1)
				{
					estimatedLineTime=(timeForwardX+timeForwardY)/1000; //in seconds
					estimatedFullScanTime=((estimatedLineTime)*numPointsY);
					remainingScanTime=(estimatedFullScanTime-(estimatedLineTime*lineCompleteScan));
					osMessageQueuePut(ScanTimeQueueHandle, &remainingScanTime, 0, 0);
					scansettingsUsed++;
				}

			    numPointsXValue = (uint16_t)((double)numPointsX); // Example 16-bit value

			    //Transmits ADC_Clock

			    memcpy(UartData, DataTransmitFrame, 5);
			    UartData[5]=11;
			    UartData[6]=((numPointsXValue) >> 8) & 0xFF; // Extract high byte;
			    UartData[7]=(numPointsXValue) & 0xFF;
			    expectedID=11;
			    expectedValue=(numPointsXValue >> 8) & 0xFF;
			    HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
			    embCommandSent=1;
			    __HAL_TIM_SET_COUNTER(&htim3, 0);
			    osDelay(10);


			    	memcpy(UartData, DataTransmitFrame, 5);
			    	UartData[5]=12;
			    	UartData[6]=(ADC_TimerSetting >> 8) & 0xFF; // Extract high byte;
			    	UartData[7]=ADC_TimerSetting & 0xFF;
			    	expectedID=12;
			    	expectedValue=(ADC_TimerSetting >> 8) & 0xFF;
			    	HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
			    	embCommandSent=1;
			    	__HAL_TIM_SET_COUNTER(&htim3, 0);
			    	osDelay(10);

					for(int x=0; x<6; x++)
					{
						send_floats(gridValues[x], x);
						embCommandSent=1;
						__HAL_TIM_SET_COUNTER(&htim3, 0);
						osDelay(10);
					}
						send_floats(biDirectional, 6);
						embCommandSent=1;
						__HAL_TIM_SET_COUNTER(&htim3, 0);
						osDelay(10);


			}

			if(biDirectional==0 && scanEnabled==1 && TestMode==0)
			{




				if(lineCompleteScan==0 && MotCommandSent==0) //&& UART4floatReply[2]==0)
				{
					memcpy(UartData, DataTransmitFrame, 5);
					UartData[5]=1;
					UartData[6]=1;
					expectedID=1;
					expectedValue=1;
					HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
					embCommandSent=1;
					__HAL_TIM_SET_COUNTER(&htim3, 0);
					motorCommand(0, -gridValues[1], forwardStepTime);
					MotCommandSent=1;

				}

				if(lineCompleteScan>0 && uartReplyCounter==0 && MotCommandSent==0)
				{
					memcpy(UartData, DataTransmitFrame, 5);
					UartData[5]=1;
					UartData[6]=1;
					expectedID=1;
					expectedValue=1;
					HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
					embCommandSent=1;
					__HAL_TIM_SET_COUNTER(&htim3, 0);
					motorCommand(0, -gridValues[1], forwardStepTime);
					MotCommandSent=1;
				}

				if(motReply==1 && uartReplyCounter==1 && MotCommandSent==0)
				{
					motorCommand(0, gridValues[1], reverseStepTime);
					MotCommandSent=1;
					dataSend=1;
					yinc++;
				}

				if(uartReplyCounter==2 && MotCommandSent==0)
				{

					motorCommand(1, -gridValues[5], forwardYStepTime);
					MotCommandSent=1;
				}

				if(dataSend==1)
				{
					if(scanEnabled==1)
					{
						send_uart_frame_dynamic(numPointsX);
						remainingScanTime=(estimatedFullScanTime-estimatedLineTime*lineCompleteScan);
						osMessageQueuePut(ScanTimeQueueHandle, &remainingScanTime, 0, 0);
					}
					dataSend=0;
				}
			}


			if(biDirectional==1 && scanEnabled==1 && TestMode==0)
			{

				if(lineCompleteScan==0 && MotCommandSent==0) //&& UART4floatReply[2]==0)
				{
					memcpy(UartData, DataTransmitFrame, 5);
					UartData[5]=1;
					UartData[6]=1;
					expectedID=1;
					expectedValue=1;
					HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
					embCommandSent=1;
					__HAL_TIM_SET_COUNTER(&htim3, 0);
					motorCommand(0, -gridValues[1], forwardStepTime);
					MotCommandSent=1;
				}

				if(lineCompleteScan>0 && uartReplyCounter==0 && MotCommandSent==0)
				{
					memcpy(UartData, DataTransmitFrame, 5);
					UartData[5]=1;
					UartData[6]=1;
					expectedID=1;
					expectedValue=1;
					HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
					embCommandSent=1;
					__HAL_TIM_SET_COUNTER(&htim3, 0);
					motorCommand(0, -gridValues[1], forwardStepTime);
					MotCommandSent=1;
				}

				if(uartReplyCounter==1 && MotCommandSent==0)
				{

					motorCommand(1, -gridValues[5], forwardStepTime);
					MotCommandSent=1;
					dataSend=1;
				}

				if(motReply==1 && uartReplyCounter==2 && MotCommandSent==0)
				{
					memcpy(UartData, DataTransmitFrame, 5);
					UartData[5]=1;
					UartData[6]=1;
					expectedID=1;
					expectedValue=1;
					HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
					embCommandSent=1;
					__HAL_TIM_SET_COUNTER(&htim3, 0);
					motorCommand(0, gridValues[1], forwardStepTime);
					MotCommandSent=1;
				}

				if(uartReplyCounter==3 && MotCommandSent==0)
				{

					motorCommand(1, -gridValues[5], forwardStepTime);
					MotCommandSent=1;
					dataSend=1;
				}

				if(dataSend==1)
				{
					if(scanEnabled==1)
					{
						send_uart_frame_dynamic(numPointsX);
						remainingScanTime=(estimatedFullScanTime-estimatedLineTime*lineCompleteScan);
						osMessageQueuePut(ScanTimeQueueHandle, &remainingScanTime, 0, 0);
					}
					dataSend=0;
				}
			}

		}


		if(biDirectional==0 && scanEnabled==1 && TestMode==1)
						{




							if(lineCompleteScan==0 && MotCommandSent==0) //&& UART4floatReply[2]==0)
							{
								memcpy(UartData, DataTransmitFrame, 5);
								UartData[5]=1;
								UartData[6]=1;
								expectedID=1;
								expectedValue=1;
								HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
								embCommandSent=1;
								__HAL_TIM_SET_COUNTER(&htim3, 0);
								motorCommand(0, -gridValues[1], forwardStepTime);
								MotCommandSent=1;

							}

							if(lineCompleteScan>0 && uartReplyCounter==0 && MotCommandSent==0)
							{
								memcpy(UartData, DataTransmitFrame, 5);
								UartData[5]=1;
								UartData[6]=1;
								expectedID=1;
								expectedValue=1;
								HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
								embCommandSent=1;
								__HAL_TIM_SET_COUNTER(&htim3, 0);
								motorCommand(0, -gridValues[1], forwardStepTime);
								MotCommandSent=1;
							}

							if(motReply==1 && uartReplyCounter==1 && MotCommandSent==0)
							{
								motorCommand(0, gridValues[1], reverseStepTime);
								MotCommandSent=1;
								dataSend=1;
							}

							if(uartReplyCounter==2 && MotCommandSent==0)
							{

								motorCommand(1, -gridValues[5], forwardStepTime);
								MotCommandSent=1;
								yinc++;
							}

							if(dataSend==1)
							{
								if(scanEnabled==1)
								{
									send_uart_frame_dynamic(numPointsX);
									remainingScanTime=(estimatedFullScanTime-estimatedLineTime*lineCompleteScan);
									osMessageQueuePut(ScanTimeQueueHandle, &remainingScanTime, 0, 0);
								}
								dataSend=0;
							}
						}













		if (scanEnabled==2 && biDirectional==0)
		{

			if (initialReplyStatusCounter==0)
			{
				initialReplyStatus=uartReplyCounter;
				initialReplyStatusCounter=1;
			}


			switch (initialReplyStatus)
			{
			case 0:

				if (MotoResetCounter==0) // motor on positive travel
				{
					//do nothing.  Simply wait for end of line return response.
				}

				if (MotoResetCounter==1 && motReply==1 && MotCommandSent==0) // motor on positive travel
				{
					//move x, then y, then reset scanEnabled

					motorCommand(0, gridValues[1], resetStepTime);
					MotCommandSent=1;
				}

				if (MotoResetCounter==2 && motReply==1 && MotCommandSent==0)
				{
					if (lineCompleteScan==0)  //if y has not moved, do nothing else
					{
						MotCommandSent=0;
						scanEnabled=0;
						uartReplyCounter=0;
						initialReplyStatus=0;
						MotoResetCounter=0;
						xCount=0;
						lineCompleteScan=0;
						scansettingsUsed=0;
						if(scanComplete==1) resetComplete=10, scanComplete=0;
						else resetComplete=1;
						osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
						initialReplyStatusCounter=0;
					}

					else //move y
					{
						motorCommand(1, (gridValues[5]*(lineCompleteScan-1)), resetStepTime);
						MotCommandSent=1;
						scanEnabled=0;
						uartReplyCounter=0;
						initialReplyStatus=0;
						MotoResetCounter=0;
						xCount=0;
						if (lineCompleteScan!=yinc) send_uart_frame_dynamic(numPointsX);
						lineCompleteScan=0;
						scansettingsUsed=0;
						yinc=0;
						if(scanComplete==1) resetComplete=10, scanComplete=0;
						else resetComplete=1;
						osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
						initialReplyStatusCounter=0;
					}
				}
				{
					if (MotoResetCounter==3 && motReply==1 && MotCommandSent==0)
					{
						scanEnabled=0;
						uartReplyCounter=0;
						initialReplyStatus=0;
						MotoResetCounter=0;
						resetComplete=1;
						xCount=0;
						lineCompleteScan=0;
						scansettingsUsed=0;

					}

				}
				break;

			case 1: //x completed in positive, x moving negative

				if (MotoResetCounter==1 && lineCompleteScan>0)
				{
					//move y only,

					if(motReply==1 && MotCommandSent==0)
					{
						if((lineCompleteScan-1)!=0)
						{
						motorCommand(1, (gridValues[5]*(lineCompleteScan-1)), resetStepTime);
						MotCommandSent=1;
						}
						scanEnabled=0;
						uartReplyCounter=0;
						initialReplyStatus=0;
						MotoResetCounter=0;
						scansettingsUsed=0;
						initialReplyStatusCounter=0;
						if(scanComplete==1) resetComplete=10, scanComplete=0;
						else resetComplete=1;
						osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
					}

				}
				break;

			case 2: //y-step completed
				if (MotoResetCounter==1 && lineCompleteScan>0)
				{
					//move y only,

					if(motReply==1 && MotCommandSent==0)
					{
						motorCommand(1, (gridValues[5]*lineCompleteScan), resetStepTime);
						MotCommandSent=1;
						scanEnabled=0;
						uartReplyCounter=0;
						initialReplyStatus=0;
						MotoResetCounter=0;
						scansettingsUsed=0;
						initialReplyStatusCounter=0;
						if(scanComplete==1) resetComplete=10, scanComplete=0;
						else resetComplete=1;
						osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
					}
				}
				break;
			}
		}


		if (scanEnabled==2 && biDirectional==1)
			{

				if (initialReplyStatusCounter==0)
				{
					initialReplyStatus=uartReplyCounter;
					initialReplyStatusCounter=1;
				}


				switch (initialReplyStatus)
				{
				case 0:

					if (MotoResetCounter==0) // motor on positive travel
					{
						//do nothing.  Simply wait for end of line return response.
					}

					if (MotoResetCounter==1 && motReply==1 && MotCommandSent==0) // motor on positive travel
					{
						//move x, then y, then reset scanEnabled

						motorCommand(0, gridValues[1], resetStepTime);
						MotCommandSent=1;
					}

					if (MotoResetCounter==2 && motReply==1 && MotCommandSent==0)
					{
						if (lineCompleteScan==0)  //if y has not moved, do nothing else
						{
							MotCommandSent=0;
							scanEnabled=0;
							uartReplyCounter=0;
							initialReplyStatus=0;
							MotoResetCounter=0;
							xCount=0;
							lineCompleteScan=0;
							scansettingsUsed=0;
							initialReplyStatusCounter=0;
							if(scanComplete==1) resetComplete=10, scanComplete=0;
							else resetComplete=1;
							osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);

						}

						else //move y
						{
							motorCommand(1, (gridValues[5]*(lineCompleteScan-1)), resetStepTime);
							MotCommandSent=1;
							scanEnabled=0;
							uartReplyCounter=0;
							initialReplyStatus=0;
							MotoResetCounter=0;
							xCount=0;
							lineCompleteScan=0;
							scansettingsUsed=0;
							initialReplyStatusCounter=0;
							if(scanComplete==1) resetComplete=10, scanComplete=0;
							else resetComplete=1;
							osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
						}
					}
					break;

				case 1: //x completed in positive, y moving

						if (MotoResetCounter==0)
						{
							//do nothing.  Simply wait for y to finish
						}

						if (MotoResetCounter==1 && motReply==1 && MotCommandSent==0) // motor on negative travel
						{
							//wait y, move x, then y, then reset scanEnabled
							motorCommand(0, gridValues[1], resetStepTime);
							MotCommandSent=1;
						}

						if (MotoResetCounter==2 && motReply==1 && MotCommandSent==0)
						{
							if (lineCompleteScan==0)  //if y has not moved, do nothing else
							{
								MotCommandSent=0;
								scanEnabled=0;
								uartReplyCounter=0;
								initialReplyStatus=0;
								MotoResetCounter=0;
								xCount=0;
								lineCompleteScan=0;
								scansettingsUsed=0;
								initialReplyStatusCounter=0;
								if(scanComplete==1) resetComplete=10, scanComplete=0;
								else resetComplete=1;
								osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
							}

							else //move y
							{
								motorCommand(1, (gridValues[5]*(lineCompleteScan-1)), resetStepTime);
								MotCommandSent=1;
								scanEnabled=0;
								uartReplyCounter=0;
								initialReplyStatus=0;
								MotoResetCounter=0;
								xCount=0;
								lineCompleteScan=0;
								scansettingsUsed=0;
								initialReplyStatusCounter=0;
								if(scanComplete==1) resetComplete=10, scanComplete=0;
								else resetComplete=1;
								osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
							}
						}
						break;
//
				case 2: //y-step completed, x moving negative
					if (MotoResetCounter==1 && lineCompleteScan>0)
					{
						//move y only,

						if(motReply==1 && MotCommandSent==0)
						{
							motorCommand(1, (gridValues[5]*(lineCompleteScan-1)), resetStepTime);
							MotCommandSent=1;
							scanEnabled=0;
							uartReplyCounter=0;
							initialReplyStatus=0;
							MotoResetCounter=0;
							scansettingsUsed=0;
							initialReplyStatusCounter=0;
							if(scanComplete==1) resetComplete=10, scanComplete=0;
							else resetComplete=1;
							osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
						}
					}
					break;
//
				case 3: //x complete y moving
					if (MotoResetCounter==1 && lineCompleteScan>0)
					{
						//move y only,

						if(motReply==1 && MotCommandSent==0)
						{
							motorCommand(1, (gridValues[5]*(lineCompleteScan-1)), resetStepTime);
							MotCommandSent=1;
							scanEnabled=0;
							uartReplyCounter=0;
							initialReplyStatus=0;
							MotoResetCounter=0;
							scansettingsUsed=0;
							initialReplyStatusCounter=0;
							if(scanComplete==1) resetComplete=10, scanComplete=0;
							else resetComplete=1;
							osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
						}
					}
					break;
				}
			}



		if (scanEnabled==3 && biDirectional==0)
		{

			if (initialReplyStatusCounter==0)
			{
				initialReplyStatus=uartReplyCounter;
				initialReplyStatusCounter=1;
			}


			switch (initialReplyStatus)
			{
			case 0:

				if (MotoResetCounter==0) // motor on positive travel
				{
					//do nothing.  Simply wait for end of line return response.
				}

				if (MotoResetCounter==1 && motReply==1 && MotCommandSent==0) // motor on positive travel
				{
					//move x, then reset scanEnabled

					motorCommand(0, gridValues[1], resetStepTime);
					MotCommandSent=1;
				}

				if (MotoResetCounter==2 && motReply==1 && MotCommandSent==0)
				{
					MotCommandSent=0;
					scanEnabled=1;
					uartReplyCounter=0;
					initialReplyStatus=0;
					MotoResetCounter=0;
					resetComplete=1;
					xCount=0;
					scansettingsUsed=0;
					lineCompleteScan--;
					initialReplyStatusCounter=0;
					embCommandSent=0;
					osDelay(1000);
				}

				break;

			case 1: //x completed in positive, x moving negative


				if (MotoResetCounter==0 && motReply==1 && MotCommandSent==0) // motor on positive travel
				{
					//move x, then reset scanEnabled

					motorCommand(0, gridValues[1], resetStepTime);
					MotCommandSent=1;
				}


				if (MotoResetCounter==1)
				{
					MotCommandSent=0;
					scanEnabled=1;
					uartReplyCounter=0;
					initialReplyStatus=0;
					MotoResetCounter=0;
					resetComplete=1;
					xCount=0;
					scansettingsUsed=0;
					lineCompleteScan--;
					initialReplyStatusCounter=0;
					embCommandSent=0;
					osDelay(1000);
				}

				break;

			case 2: //y-step completed.  This case should be impossible as no emb commands sent
//				if (MotoResetCounter==0 && motReply==1 && MotCommandSent==0 && lineCompleteScan>0)
//				{
//					//move y only,
//				//	motorCommand(1, (gridValues[5]), resetStepTime);
//				}
//
//////				if (MotoResetCounter==0 && motReply==1 && MotCommandSent==0 && lineCompleteScan>0)
////				{
//					MotCommandSent=0;
//					scanEnabled=1;
//					uartReplyCounter=0;
//					initialReplyStatus=0;
//					MotoResetCounter=0;
//					resetComplete=1;
//					xCount=0;
//					scansettingsUsed=0;
//					lineCompleteScan--;
//					initialReplyStatusCounter=0;
//					embCommandSent=0;
//					osDelay(1000);
		//		}
				break;

			}
		}


		if (scanEnabled==3 && biDirectional==1)  //only case 0 and 2 should exist
						{

							if (initialReplyStatusCounter==0)
							{
								initialReplyStatus=uartReplyCounter;
								initialReplyStatusCounter=1;
							}


							switch (initialReplyStatus)
							{
							case 0:

								if (MotoResetCounter==0) // motor on positive travel
								{
									//do nothing.  Simply wait for end of line return response.
								}

								if (MotoResetCounter==1 && motReply==1 && MotCommandSent==0) // motor on positive travel
								{
									//move x, then reset scanEnabled

									motorCommand(0, gridValues[1], resetStepTime);
									MotCommandSent=1;
								}

								if (MotoResetCounter==2 && motReply==1 && MotCommandSent==0)
								{
										MotCommandSent=0;
										scanEnabled=1;
										uartReplyCounter=0;
										initialReplyStatus=0;
										MotoResetCounter=0;
										resetComplete=1;
										xCount=0;
										scansettingsUsed=0;
										lineCompleteScan--;
										initialReplyStatusCounter=0;
										embCommandSent=0;
										osDelay(1000);
								}

								break;

							case 2: //x completed in positive, y complete, x moving negative

								if (MotoResetCounter==0) // motor on positive travel
								{
									//do nothing.  Simply wait for end of line return response.
								}

								if (MotoResetCounter==0 && motReply==1 && MotCommandSent==0 && lineCompleteScan>0)
								{
									//move y back only,
									motorCommand(1, (gridValues[5]), resetStepTime);
								}


								if (MotoResetCounter==1 && motReply==1 && MotCommandSent==0)
								{
									MotCommandSent=0;
									scanEnabled=1;
									uartReplyCounter=0;
									initialReplyStatus=0;
									MotoResetCounter=0;
									resetComplete=1;
									xCount=0;
									scansettingsUsed=0;
									lineCompleteScan--;
									initialReplyStatusCounter=0;
									embCommandSent=0;
									osDelay(1000);
								}

																break;

							case 3: //x completed in positive, y complete, x moving negative
//							{
//								if (MotoResetCounter==0 && motReply==1 && MotCommandSent==0)
//								{
//									MotCommandSent=0;
//									uartReplyCounter=0;
//									initialReplyStatus=0;
//									MotoResetCounter=0;
//									resetComplete=1;
//									scansettingsUsed=0;
//									lineCompleteScan--;
//									initialReplyStatusCounter=0;
//									embCommandSent=0;
//									osDelay(1000);
//									scanEnabled=1;
//									xCount=0;
//								}
//
//							}
							break;
							}
						}











//			if (scanEnabled==3 && biDirectional==0) //If communication is lost to the embedded board, it will repeat the line
//			{
//
//				if (initialReplyStatusCounter==0)
//				{
//					initialReplyStatus=uartReplyCounter;
//					initialReplyStatusCounter=1;
//				}
//
//				if (initialReplyStatus==0 && MotoResetCounter==0 ) // motor on positive travel
//				{
//					//				HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12);
//					//				osDelay(20);
//					//do nothing.  Simply wait for end of line return response.  Basically uartReplyCounter=1
//
//				}
//
//				if (initialReplyStatus==0 && MotoResetCounter==1 && motReply==1 && MotCommandSent==0) // motor on positive travel
//				{
//					//move x, then y, then reset scanEnabled
//
//					motorCommand(0, gridValues[1], reverseStepTime);
//					MotCommandSent=1;
//				}
//				lineCompleteScan--;
//				scanEnabled=1;
//
//			}












			//	}



			osDelay(1);
		}
  /* USER CODE END StartMotorTask */
}

/* USER CODE BEGIN Header_StartMotorTimeOutTask */
	/**
	 * @brief Function implementing the motorTimeOutTas thread.
	 * @param argument: Not used
	 * @retval None
	 */
/* USER CODE END Header_StartMotorTimeOutTask */
void StartMotorTimeOutTask(void *argument)
{
  /* USER CODE BEGIN StartMotorTimeOutTask */

		HAL_TIM_Base_Start(&htim4);
		/* Infinite loop */

		motTimeOutValue=20000; //100ms timeouts (1 count = 100us)
		//	HAL_TIM_Base_Start(&htim3);

		for(;;)
		{
			motTimerValue=__HAL_TIM_GET_COUNTER(&htim4);



			if(motTimerValue>motTimeOutValue && MotCommandSent==1 && scanEnabled!=2) //Only operates if scan is not being reset
			{

				if(motErrorCounter==0 && motReply==0)
				{
					motorError=1;
					motorErrorNumber=resetComplete;
					resetComplete=9; //This will indicate a Embedded board error
					osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
					HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12);
					resetComplete=motorErrorNumber;
					motErrorCounter++;
				}



				//	  			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, RESET);  //embedded board reset
				//	  			osDelay(100);
				//	  			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, SET);
				//	  			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, RESET);  //embedded board reset
				//	  			osDelay(100);
				//	  			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, SET);
				//	  			osDelay(100);
				//	  			uart8Handshake=0;
				//	  			embCommandSent=0;
				//	  			peripheralCounter=0;
				//	  			scanEnabled=3;
				//	  			resetComplete=8; //This will indicate a Embedded board error
				//	  			osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
				//	  			embErrorCounter++;
			}
			osDelay(1);




			//	//  motPosition=1
			osDelay(1);
		}
  /* USER CODE END StartMotorTimeOutTask */
}

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x90000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_256MB;
  MPU_InitStruct.SubRegionDisable = 0x0;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER1;
  MPU_InitStruct.Size = MPU_REGION_SIZE_128MB;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER2;
  MPU_InitStruct.BaseAddress = 0xD0000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_32MB;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER3;
  MPU_InitStruct.BaseAddress = 0x24000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_512KB;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_ENABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER4;
  MPU_InitStruct.BaseAddress = 0x10000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_256KB;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER5;
  MPU_InitStruct.BaseAddress = 0x10040000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_32KB;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
		//    if (htim->Instance == TIM1)
		//    {
		//        // Start of PWM period: Set PJ12 High
		//        HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_12, GPIO_PIN_SET);
		//        HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_0, GPIO_PIN_SET);
		//  //      printf("CCR1 Value: %lu\n", ccr1_value);
		//    }

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

		if(htim->Instance == TIM4) //every 10ms
		{

			if(motErrorCounter==0 && motReply==0)
			{
				motorError=1;
				motorErrorNumber=resetComplete;
				resetComplete=9; //This will indicate a Embedded board error
				osMessageQueuePut(motorResetScanWaitQueueHandle, &resetComplete, 0, 0);
				HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12);
				resetComplete=motorErrorNumber;
				motErrorCounter++;
			}


		}


  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
		/* User can add his own implementation to report the HAL error return state */
		__disable_irq();
		while (1)
		{
		}
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
		/* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

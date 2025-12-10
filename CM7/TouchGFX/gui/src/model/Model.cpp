#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#ifndef SIMULATOR
#include <cmsis_os2.h>
#include "main.h"
#include <stdint.h>
#include <cstring> // Include this header for memset
#include "SD_Card.h"
#include <cstdio>

extern int screenValue;
extern float FFTValues[1000];
extern int fftcount;
extern uint8_t spiRxBuf[11];      // 4 bytes for float + 2 bytes for sample count
extern uint8_t spiRxBufRawFrame2[START_FRAME_SIZE + 1 + FLOAT_SIZE * MAX_FLOAT_ARRAY_SIZE + SAMPLE_COUNT_SIZE];
extern uint8_t encoderVal;
extern int numpad;
extern uint8_t keyboardEnt;
extern uint8_t DataTransmitFrame[5];
extern uint8_t DataSendPacket[12];
extern float gridValues[9];
extern uint8_t gridValuesBuf[19];
float gridTest[4]={2.0,3.0,4.0};
extern float motCommand[5];
float value=0;
extern int remote;
extern uint8_t scanEnabled;
extern uint8_t UartData[12];
extern uint8_t UartDataExport[7];
extern char lineBuffer[32];
extern uint8_t gridDataSent;
extern int lineCompleteScan;
extern int xCount;
extern uint8_t biDirectional;
extern float initialSettings[14];
extern float settings[14];
int settingsUpdate=0;
extern float current[5];
extern uint8_t resetComplete;
extern uint8_t expectedID;
extern uint8_t expectedValue;
extern uint8_t embCommandSent;
extern float remainingScanTime;
extern float forwardStepTime;

extern "C"
{

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart8;
extern SPI_HandleTypeDef hspi5;
extern TIM_HandleTypeDef htim3;

//To GUI
extern osMessageQueueId_t RxDataQueueHandle;
extern osMessageQueueId_t DataBytesQueueHandle;
extern osMessageQueueId_t ADCPacketQueueHandle;
extern osMessageQueueId_t ADCDatawCountQueueHandle;
extern osMessageQueueId_t FFTDatawCountQueueHandle;
extern osMessageQueueId_t EncoderTaskQueueHandle;
extern osMessageQueueId_t CoilDriverQueueHandle;
extern osMessageQueueId_t motorResetScanWaitQueueHandle;
extern osMessageQueueId_t ScanTimeQueueHandle;
//extern SD_FileName_t SD_FileName_r;

//From GUI
extern osMessageQueueId_t ScreenValueQueueHandle;

//GUI to GUI
extern osMessageQueueId_t KeyBoard_QueueHandle;

extern void SaveSettingsToEEPROM(float *settings);

extern void send_floats(float singleValue, uint8_t dataCounter);



}
#endif

Model::Model() : modelListener(0)
{
	memset(ADCPacket, 0, sizeof(ADCPacket));
	memset(RxDataPacket, 0, sizeof(RxDataPacket));
	memset(ByteValue, 0, sizeof(ByteValue));
}

//void pack_grid_data(float* data, uint16_t num_floats, uint16_t sample_count)
//{
//	int index = 0;
//
//    // Add start frame
//    memset(gridValuesBuf, 0x00, START_FRAME_SIZE); // 4-byte start frame
//    index += START_FRAME_SIZE;
//
//    // Add data type indicator
//    gridValuesBuf[index++] = (num_floats == FLOAT_SIZE) ? 11 : 11;
//
//    // Add float data
//    for (uint16_t i = 0; i < num_floats; i++)
//    {
//        FloatConverter converter;
//        converter.value = data[i];
//        memcpy(&gridValuesBuf[index], converter.bytes, FLOAT_SIZE);
//        index += FLOAT_SIZE;
//    }
//
//    // Add sample count
//    gridValuesBuf[index++] = (sample_count >> 8) & 0xFF; // High byte
//    gridValuesBuf[index++] = sample_count & 0xFF;        // Low byte
//
// //   HAL_UART_Transmit(&huart4, gridValuesBuf , sizeof(gridValuesBuf), 1);
//
//    gridTest[0]=0;
//    if (motorCommand[0]==0)
//    {
//    	motorCommand[2]=gridValues[2];
//    }
//    if (motorCommand[1]==0)
//       {
//       	motorCommand[5]=gridValues[2];
//       }
//    if (motorCommand[1]==0)
//       {
//       	motorCommand[8]=gridValues[2];
//       }
//
//    gridTest[1]=value;
//
//    gridTest[3]=10;
//
//    HAL_UART_Transmit_IT(&huart4, (uint8_t*)gridTest , sizeof(gridTest));
//}


void Model::tick()
{
//To GUI
	#ifndef SIMULATOR
	if (osMessageQueueGetCount(RxDataQueueHandle) > 0)
	{
		if (osMessageQueueGet(RxDataQueueHandle, RxDataPacket, 0, 0) == osOK)
		{
			modelListener->DataRecieved(RxDataPacket);
		}
	}
	if (osMessageQueueGetCount(ADCPacketQueueHandle) > 0)
	{
		if (osMessageQueueGet(ADCPacketQueueHandle, ADCPacket, NULL, 0) == osOK)
		{
			modelListener->ADCPacketRecieved(ADCPacket);
		}
	}

	if (osMessageQueueGetCount(DataBytesQueueHandle) > 0)
	{
		if (osMessageQueueGet(DataBytesQueueHandle, ByteValue, NULL, 0) == osOK)
		{
			modelListener->BytesDataRecieved(ByteValue);
		}
	}
    if (osMessageQueueGetCount(ADCDatawCountQueueHandle) > 0)
    {
            ADCfloatdata receivedfloatPacket;
            if (osMessageQueueGet(ADCDatawCountQueueHandle, &receivedfloatPacket, NULL, 0) == osOK)
            {
                adcFloatDataPacket = receivedfloatPacket;
                modelListener->ADCDataPacketReceived(&adcFloatDataPacket);
            }
    }

    if (osMessageQueueGetCount(CoilDriverQueueHandle) > 0)
    {
            CoilDriverdata receivedCoilPacket;
            if (osMessageQueueGet(CoilDriverQueueHandle, &receivedCoilPacket, NULL, 0) == osOK)
            {
                CoilDriverPacket = receivedCoilPacket;
                modelListener->CoilDataPacketReceived(&CoilDriverPacket);
            }
    }

    if (osMessageQueueGetCount(FFTDatawCountQueueHandle) > 0)
    {
    		FFTfloatdata receivedFFTPacket;
            if (osMessageQueueGet(FFTDatawCountQueueHandle, &receivedFFTPacket, NULL, 0) == osOK)
            {
                FFTFloatDataPacket = receivedFFTPacket;
                modelListener->FFTDataPacketReceived(&FFTFloatDataPacket);
            }
    }

    if (osMessageQueueGetCount(EncoderTaskQueueHandle) > 0)
      {
    	if (osMessageQueueGet(EncoderTaskQueueHandle, &encVal, NULL, 0) == osOK)
		{
			modelListener->endoderDataReceived(encVal);
		}
      }


    if (osMessageQueueGetCount(motorResetScanWaitQueueHandle) > 0)
      {
    	if (osMessageQueueGet(motorResetScanWaitQueueHandle, &resetComplete, NULL, 0) == osOK)
		{
			modelListener->motorResetScanComplete(resetComplete);
		}
      }

    if (osMessageQueueGetCount(ScanTimeQueueHandle) > 0)
      {
    	if (osMessageQueueGet(ScanTimeQueueHandle, &remainingScanTime, NULL, 0) == osOK)
		{
			modelListener->scanTimeRemaining(remainingScanTime);
		}
      }



    //GUI to GUI

	if (osMessageQueueGet(KeyBoard_QueueHandle, &keyboardEnt, 0, 0) == osOK)
	{
		modelListener->setKeyboardEnt(keyboardEnt);
	}


#endif
}
//From GUI
void Model::SendScreenNumber(uint8_t ScreenNumber)
{
#ifndef SIMULATOR
//	HAL_UART_Transmit(&huart8, (uint8_t*)ScreenNumber, sizeof(ScreenNumber), HAL_MAX_DELAY);
//	HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12); // Data_received_LED
#endif
}

void Model::SD_Write_Data(char *Filename)
{
#ifndef SIMULATOR
    HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12); // Data_received_LED
    SD_New_File(Filename, lineScanData, 128);
//
//    SD_Write_Float_Values(data->filename, data->values, 100);
#endif
}

void Model::SendData(uint8_t ID, float Value)
{
#ifndef SIMULATOR
	extern uint8_t DataTransmit[2];
	DataTransmit[0]=ID;
	DataTransmit[1]=Value;
	if (DataTransmit[0]==0 && DataTransmit[1]==0) screenValue=0, numpad=1;
	if (DataTransmit[0]==0 && DataTransmit[1]==1) screenValue=1, numpad=1;
	memcpy(DataSendPacket, DataTransmitFrame, 5);
	DataSendPacket[5]=ID;
	DataSendPacket[6]=Value;
	expectedID=ID;
	expectedValue=Value;

	if(ID==4) current[0]=float(Value), settings[0] = float(Value); //Coil
	if(ID==5) current[1]=float(Value), settings[1] = float(Value); //Bias
	if(ID==2) current[2]=float(Value), settings[2] = float(Value); //PGA
	if(ID==6) current[3]=float(Value), settings[3] = float(Value); //Average

//	DataSendPacket=(DataTransmitFrame|DataTransmit);

//	pack_grid_data(gridTest, 3, 0);

	if(ID!=20) HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
	if(ID==20)
		{
		    FloatConverter converter;
		    converter.value = Value;
		    memcpy(&DataSendPacket[7], converter.bytes, 4);
			HAL_UART_Transmit(&huart8, (uint8_t*)DataSendPacket, sizeof(DataSendPacket), HAL_MAX_DELAY);
		}

	embCommandSent=1;
	__HAL_TIM_SET_COUNTER(&htim3, 0);
	if(DataTransmit[0]==0)
	{
		HAL_SPI_Abort_IT(&hspi5);
//		__HAL_SPI_FLUSH_DRREGISTER(&spi5);
		if (ID==0 && Value==0) HAL_SPI_Receive_IT(&hspi5, spiRxBufRawFrame2, sizeof(spiRxBufRawFrame2));
		if (ID==0 && Value==1) HAL_SPI_Receive_IT(&hspi5, spiRxBuf, 11);
	}
	HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12); // Data_received_LED
//	osDelay(10);
#endif
}

void Model::MotorCommandModel(float motorID, float value, float steptime)
{
#ifndef SIMULATOR

	motCommand[0]=motorID;
			    motCommand[1]=value;

			    if (motorID==0)
			    {
			    	motCommand[2]=0.5;
			    }
			    if (motorID==1)
			       {
			       	motCommand[2]=0.5;
			       }
			    if (motorID==2)
			       {
			       	motCommand[2]=0.5;
			       }

			   motCommand[3]=steptime;
			   motCommand[4]=motCommand[0]+motCommand[1]+motCommand[2]+motCommand[3];

		HAL_UART_Transmit_IT(&huart4, (uint8_t*)motCommand , sizeof(motCommand));
		HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12); // Data_received_LED




#endif
}

void Model::scanEndabled(uint8_t enable)
{
#ifndef SIMULATOR

	scanEnabled=enable;

	if (enable==1)
	{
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








		//		for (int i = 0; i < 6; i++)
//		{
//			snprintf(lineBuffer, sizeof(lineBuffer), "%.3f,", gridValues[i]);
//			HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
//		}
		snprintf(lineBuffer, sizeof(lineBuffer), "%.2f\n", float(biDirectional));
		HAL_UART_Transmit(&huart1, (uint8_t*)lineBuffer, strlen(lineBuffer), HAL_MAX_DELAY);
		gridDataSent=1;

		remote=2;

		settings[0] = current[0];
		settings[1] = current[1];
		settings[2] = current[2];
		settings[3] = current[3];

		memcpy(&settings[4], gridValues, 9 * sizeof(float));

		settings[13]=biDirectional;

		for(int i=0; i<14; i++)
		{
			if(initialSettings[i]!=settings[i]) settingsUpdate=1;
		}
		if (settingsUpdate==1) SaveSettingsToEEPROM(settings); 	//save new settings if changed;
	}
		if (enable==2)
		{

//			  memcpy(UartData, DataTransmitFrame, 5);
//			  UartData[5]=1;
//			  UartData[6]=0;
//			  expectedID=1;
//			  expectedValue=0;
//			  HAL_UART_Transmit(&huart8, (uint8_t*)UartData, sizeof(UartData), HAL_MAX_DELAY);
//			  embCommandSent=1;
//				__HAL_TIM_SET_COUNTER(&htim3, 0);
	//		  xCount=0;
	//		  lineCompleteScan=0;
//				HAL_SPI_Abort_IT(&hspi5);
//		//		__HAL_SPI_FLUSH_DRREGISTER(&spi5);
//	//			if (ID==0 && Value==0) HAL_SPI_Receive_IT(&hspi5, RxBufRawFrame2, sizeof(RxBufRawFrame2));
////				if (ID==0 && Value==1) HAL_SPI_Receive_IT(&hspi5, RxBuf, 11);
//				HAL_SPI_Receive_IT(&hspi5, spiRxBuf, 11);
		}


#endif
}


void Model::SD_FileNameRequest(bool Request)
{
#ifndef SIMULATOR
	 numpad=0;
	 const int max_files = 50;
	 char filenamesArray[max_files][14]; // Array to hold filenames
	 int numfiles=GetFilenames(filenamesArray, max_files);

     // Call your function to fill filenamesArray and update numFiles
     filenamesData.numFiles = GetFilenames(filenamesData.filenamesArray, numfiles);

     // Pass a pointer to the structure to the presenter via the modelListener
     if (modelListener)
     {
         modelListener->SD_FileNamesReceived(&filenamesData);
     }

//	 if(numfiles>0) HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12); // Data_received_LED

#endif
}

void Model::Direction(uint8_t biDirectionalValue)
{
#ifndef SIMULATOR

	biDirectional=biDirectionalValue;

#endif
}








void Model::SD_FormatRequest(bool Request)
{
#ifndef SIMULATOR

	SD_Format();

#endif
}

void Model::SendGridValues(float *gridVal)
{

#ifndef SIMULATOR

	memcpy(gridValues, gridVal, 9 * sizeof(float));
	HAL_GPIO_TogglePin(GPIOI, GPIO_PIN_12); // Data_received_LED

#endif
}

//GUI to GUI

const float* Model::getSettings() const
{
	return settings;
}

void Model::storeLineScanData(const float* values, int size)
{
    // Ensure size does not exceed array bounds
    if (size > 128) size = 128;

    memcpy(lineScanData, values, size * sizeof(float));
    lineScanDataSize = size;
}

const float* Model::getLineScanData() const
{
    return lineScanData;
}

int Model::getLineScanDataSize() const
{
    return lineScanDataSize;
}

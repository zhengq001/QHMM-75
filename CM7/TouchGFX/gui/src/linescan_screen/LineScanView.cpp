#include <gui/linescan_screen/LineScanView.hpp>

int fftCount=0;
int samples=0;
int sample_countSent=0;
extern uint16_t sample_count;
extern uint8_t spiRxBuf[6];
extern int Gain;
extern int PGA_Gain_Value;
extern int coilValue;
extern int biasValue;
float FFT_Max=0;
float FFT_Min=0;
float FFTpkpk=0;
extern int refreshCount;
uint16_t dataCount=0;
uint16_t PreviousDataCount=0;

int batteryAverage[2]={0,0};
int battCount=0;
int battAvMax=10;
int battVal[2]={100,100};
float minBatt = 6.4;
float maxBatt = 8.4;

float graphValues[128];
float graphTempValues[128];
int FFTValueCounter;
int FFTindex;
int startIndex=0;
int arrayEmpty=0;

LineScanView::LineScanView()
{

}

void LineScanView::setupScreen()
{
    LineScanViewBase::setupScreen();
    presenter->SendData(0, 1);
    FFT_Max = 0;
    FFT_Min = 0;
    FFTpkpk = 0;
    fftCount = 0;
    refreshCount = 0;
    Waitmsg.setVisible(false);
    Waitmsg.invalidate();
    box2wait.setVisible(false);
    box2wait.invalidate();

    presenter->restoreLineScanData(graphValues);

    // Initialize arrayEmpty to 0 (assuming no zeros are found yet)
    arrayEmpty = 0;

    const float epsilon = 1e-6f; // Define an epsilon for floating-point comparison

    // Check for zeros in the array
    for (int graphValueIndex = 0; graphValueIndex < 128; graphValueIndex++)
    {
        if (fabsf(graphValues[graphValueIndex]) < epsilon)
        {
            arrayEmpty = 1; // Found a zero or near-zero value
            break; // Exit the loop early since a zero is found
        }
    }

    if (arrayEmpty == 0)
    {
        // Proceed if no zeros are found
        for (int graphValueIndex = 0; graphValueIndex < 128; graphValueIndex++)
        {
            dynamicGraph1.addDataPoint(graphValues[graphValueIndex]);

            if (graphValues[graphValueIndex] > FFT_Max)
            {
                FFT_Max = graphValues[graphValueIndex];
                dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);
            }

            if (FFT_Min == 0)
            {
                FFT_Min = graphValues[graphValueIndex];
            }

            if (graphValues[graphValueIndex] < FFT_Min)
            {
                FFT_Min = graphValues[graphValueIndex];
                dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);
            }

            FFTpkpk = FFT_Max - FFT_Min;
        }
    }
    else
    {
        // Handle the case where zeros are present
        // For example, display a message or skip updating the graph
        // showMessage("Data contains zero values and cannot be displayed.");
    }
}


void LineScanView::tearDownScreen()
{
    LineScanViewBase::tearDownScreen();
}

void LineScanView::ScreenNumber()
{
	presenter->SendScreenNumber(2);
}

void LineScanView::DataRecieved(float *rawADCValues)
{
//	Unicode::snprintfFloat(FFTValueBuffer, FFTVALUE_SIZE, "%.2f", Value);
//	FFTValue.invalidate();
//	Unicode::snprintf(byte0Buffer, BYTE0_SIZE, "%u", SPIrxBuf[0]);
//	byte0.invalidate();
//	Unicode::snprintf(byte1Buffer, BYTE1_SIZE, "%u", SPIrxBuf[1]);
//	byte1.invalidate();
//	Unicode::snprintf(byte2Buffer, BYTE2_SIZE, "%u", SPIrxBuf[2]);
//	byte2.invalidate();
//	Unicode::snprintf(byte3Buffer, BYTE3_SIZE, "%u", SPIrxBuf[3]);
//	byte3.invalidate();
//	samples++;
//	Unicode::snprintf(sampleCountBuffer, SAMPLECOUNT_SIZE, "%i", samples);
//	sampleCount.invalidate();
}



void LineScanView::BytesDataRecieved(uint8_t *Value)
{
//		Unicode::snprintf(byte0Buffer, BYTE0_SIZE, "%u", (Value[0]));
//		byte0.invalidate();
//		Unicode::snprintf(byte1Buffer, BYTE1_SIZE, "%u", (Value[1]));
//		byte1.invalidate();
//		Unicode::snprintf(byte2Buffer, BYTE2_SIZE, "%u", (Value[2]));
//		byte2.invalidate();
//		Unicode::snprintf(byte3Buffer, BYTE3_SIZE, "%u", (Value[3]));
//		byte3.invalidate();

		//(uint8_t) int(RxBuf[3]));

//		sample_countSent = (Value[4] << 8) | Value[5];
		sample_countSent = (spiRxBuf[4] << 8) | spiRxBuf[5];

		Unicode::snprintf(sampleSentBuffer, SAMPLESENT_SIZE, "%i",	sample_countSent);
		sampleSent.invalidate();

}

void LineScanView::ADCPacketRecieved(float *ADCValues)
{


//	if (ADCValues[2]<30)
//		{
//		dataCount=ADCValues[2];
//
//		FFT_Max=0;
//		FFT_Min=0;
//		FFTValueCounter=0;
//
//		dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);
//		FFTpkpk=FFT_Max-FFT_Min;
//		dynamicGraph1.clear();
//		Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", FFT_Min);
//		MinVal.invalidate();
//		Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", FFT_Max);
//		MaxVal.invalidate();
//		Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", FFTpkpk);
//		pkpkVal.invalidate();
//		Unicode::snprintf(sampleSentBuffer, SAMPLESENT_SIZE, "%i",	(int) ADCValues[2]);
//		sampleSent.invalidate();
//
//		Waitmsg.setVisible(true);
//		Waitmsg.invalidate();
//		box2wait.setVisible(true);
//		box2wait.invalidate();
//
//		}


//	if(ADCValues[2]>30)
//		{
			Waitmsg.setVisible(false);
			Waitmsg.invalidate();
			box2wait.setVisible(false);
			box2wait.invalidate();
			startIndex = samples+2 % 128; // Index of the oldest sample
			for (int block=0; block<2;block++)
			{
				dynamicGraph1.addDataPoint(ADCValues[block]);
				FFTindex = (samples + block) % 128;
		//		graphTempValues[FFTindex] = samples+block;
				graphTempValues[FFTindex] = ADCValues[block];
				//graphValues[FFTValueCounter+block]=ADCValues[block];
				//graphValues[samples+block]=samples;

				if (ADCValues[block]>FFT_Max)
				{
					FFT_Max=ADCValues[block];
					dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);


				}
				if(FFT_Min==0)
				{
					FFT_Min=ADCValues[block];
				}
				if (ADCValues[block]<FFT_Min)
				{
					FFT_Min=ADCValues[block];
					dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);
				}

				FFTpkpk=FFT_Max-FFT_Min;


			}
			dynamicGraph1.invalidate();
			Unicode::snprintfFloat(FFTVal0Buffer, FFTVAL0_SIZE, "%.2f", ADCValues[0]);
			FFTVal0.invalidate();
			Unicode::snprintfFloat(FFTVal1Buffer, FFTVAL1_SIZE, "%.2f", ADCValues[1]);
			FFTVal1.invalidate();
			Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", FFT_Min);
			MinVal.invalidate();
			Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", FFT_Max);
			MaxVal.invalidate();
			Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", FFTpkpk);
			pkpkVal.invalidate();
			Unicode::snprintf(sampleSentBuffer, SAMPLESENT_SIZE, "%i",	(int) ADCValues[2]);
			sampleSent.invalidate();
			Unicode::snprintf(sampleRecBuffer, SAMPLEREC_SIZE, "%i", samples);
			sampleRec.invalidate();
			samples=samples+2;

//		}

}

void LineScanView::sendDataToPresenter()
{
	for (int i = 0; i < 128; i++)
	{
	    FFTindex= (startIndex + i) % 128;
	    graphValues[i]=graphTempValues[FFTindex];

	}

	presenter->receiveDataFromView(graphValues, 128);
}

void LineScanView::SendData()
{
	presenter->SendData(0,0);
}

void LineScanView::StartScan()
{
	presenter->SendData(1,1);
}

void LineScanView::StopScan()
{
	presenter->SendData(1,0);
}

void LineScanView::ChangeScreen()
{
	application().gotoRawScreenNoTransition();
//	presenter->SendData(0,0);
}

void LineScanView::PGAup()
{
	if (Gain!=7) Gain++,presenter->SendData(2,Gain);
	if(Gain==0) PGA_Gain_Value=1;
	if(Gain==1) PGA_Gain_Value=2;
	if(Gain==2) PGA_Gain_Value=5;
	if(Gain==3) PGA_Gain_Value=10;
	if(Gain==4) PGA_Gain_Value=20;
	if(Gain==5) PGA_Gain_Value=50;
	if(Gain==6) PGA_Gain_Value=100;
	if(Gain==7) PGA_Gain_Value=200;
	Unicode::snprintf(gainSettingBuffer, GAINSETTING_SIZE, "%d", PGA_Gain_Value);
	gainSetting.invalidate();
	//if(screenValue==1)__HAL_TIM_SET_AUTORELOAD(&htim1,200-1); // 200 for 500Khz clock

}

void LineScanView::PGAdown()
{
	if (Gain!=0) Gain--,presenter->SendData(2,Gain);
	if(Gain==0) PGA_Gain_Value=1;
	if(Gain==1) PGA_Gain_Value=2;
	if(Gain==2) PGA_Gain_Value=5;
	if(Gain==3) PGA_Gain_Value=10;
	if(Gain==4) PGA_Gain_Value=20;
	if(Gain==5) PGA_Gain_Value=50;
	if(Gain==6) PGA_Gain_Value=100;
	if(Gain==7) PGA_Gain_Value=200;
	Unicode::snprintf(gainSettingBuffer, GAINSETTING_SIZE, "%d", PGA_Gain_Value);
	gainSetting.invalidate();

}


void LineScanView::updateADCData(ADCfloatdata* packet)
{
}

void LineScanView::updateFFTData(FFTfloatdata* packet)
{


	// Display ADC values
	for (int block=0; block<2;block++)
				{
		dynamicGraph1.addDataPoint(packet->FFTValues[block]);

		if (packet->FFTValues[block]>FFT_Max)
		{
			FFT_Max=packet->FFTValues[block];
			dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);
		}
		if(FFT_Min==0)
		{
			FFT_Min=packet->FFTValues[block];
		}
		if (packet->FFTValues[block]<FFT_Min)
		{
			FFT_Min=packet->FFTValues[block];
			dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);
		}

		FFTpkpk=FFT_Max-FFT_Min;

				}

	Unicode::snprintfFloat(FFTVal0Buffer, FFTVAL0_SIZE, "%.2f", packet->FFTValues[0]);
	FFTVal0.invalidate();
	Unicode::snprintfFloat(FFTVal1Buffer, FFTVAL1_SIZE, "%.2f", packet->FFTValues[1]);
	FFTVal1.invalidate();
	Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", FFT_Min);
	MinVal.invalidate();
	Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", FFT_Max);
	MaxVal.invalidate();
	Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", FFTpkpk);
	pkpkVal.invalidate();
	Unicode::snprintf(sampleSentBuffer, SAMPLESENT_SIZE, "%i",	packet->count);
	sampleSent.invalidate();
	Unicode::snprintf(sampleRecBuffer, SAMPLEREC_SIZE, "%i",fftCount);
	sampleRec.invalidate();
	fftCount=fftCount+2;

}

void LineScanView::updateCoilDriverData(CoilDriverdata* packet)
{


	Unicode::snprintfFloat(INACoilDriverCurrentBuffer, INACOILDRIVERCURRENT_SIZE, "%.0f", packet->CoilDriverValues[0]);
	INACoilDriverCurrent.invalidate();


	if(refreshCount% 10 == 0 )
		{
			if (dataCount>PreviousDataCount||dataCount==PreviousDataCount)
			{
				Waitmsg.setVisible(false);
				Waitmsg.invalidate();
				box2wait.setVisible(false);
				box2wait.invalidate();
			}


//This code makes the scanner unstable//
			if(refreshCount% 100 == 0 )
			{

			for(int x=0; x<2; x++)
			{
				if (packet->CoilDriverValues[x+1]>=maxBatt)
				{
					battVal[x]=100;
				}
				else
				{
					battVal[x] = (int)(((packet->CoilDriverValues[x+1] - minBatt) / (maxBatt - minBatt)) * 100 + 0.5);
					batteryAverage[x]+=battVal[x];

	//				if (battVal[x]<(previousBatteryPC[x]+1)) battVal[x]=previousBatteryPC[x];

				}

				if (battCount==battAvMax)
					{
						battVal[x]=(int)(batteryAverage[x]/battAvMax);
					}

				if (packet->CoilDriverValues[x+1]<=minBatt) battVal[x]=0;



				battCount++;

		//		previousBatteryPC[x]=battVal[x];

			}

// To this point




			Unicode::snprintf(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%i",battVal[0]);
			INACoilCurrent.invalidate();
			Unicode::snprintf(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%i",battVal[1]);
			INASensorCurrent.invalidate();

			Unicode::snprintfFloat(TempCoilBuffer, TEMPCOIL_SIZE, "%.0f", packet->CoilDriverValues[3]);
			TempCoil.invalidate();
			Unicode::snprintfFloat(TempDriBuffer, TEMPDRI_SIZE, "%.0f", packet->CoilDriverValues[4]);
			TempDri.invalidate();


			refreshCount=0;
			PreviousDataCount=dataCount;

			}




		}
		refreshCount++;







}


//void LineScanView::updateCoilDriverData(CoilDriverdata* packet)
//{
//			for(int x=0; x<2; x++)
//			{
//				if (packet->CoilDriverValues[x+1]>=maxBatt)
//				{
//					battVal[x]=100;
//				}
//				else
//				{
//					battVal[x] = (int)(((packet->CoilDriverValues[x+1] - minBatt) / (maxBatt - minBatt)) * 100 + 0.5);
//				}
//
//				if (packet->CoilDriverValues[x+1]<=minBatt) battVal[x]=0;
//			}
//
//
//	if(refreshCount==10)
//	{
//				if (dataCount>PreviousDataCount||dataCount==PreviousDataCount)
//				{
//					Waitmsg.setVisible(false);
//					Waitmsg.invalidate();
//					box2wait.setVisible(false);
//					box2wait.invalidate();
//				}
//
//
//
//		Unicode::snprintfFloat(INACoilDriverCurrentBuffer, INACOILDRIVERCURRENT_SIZE, "%.2f", packet->CoilDriverValues[0]);
//		INACoilDriverCurrent.invalidate();
//		Unicode::snprintf(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%i",battVal[0]);
//		INACoilCurrent.invalidate();
//		Unicode::snprintf(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%i",battVal[1]);
//		INASensorCurrent.invalidate();
//		refreshCount=0;
//	}
//	refreshCount++;
//}




//void LineScanView::updateCoilDriverData(CoilDriverdata* packet)
//{
//
//
//
//
//		for(int x=0; x<2; x++)
//		{
//			if (packet->CoilDriverValues[x+1]>=maxBatt)
//			{
//				battVal[x]=100;
//			}
//			else
//			{
//				battVal[x] = (int)(((packet->CoilDriverValues[x+1] - minBatt) / (maxBatt - minBatt)) * 100 + 0.5);
//			}
//
//			if (packet->CoilDriverValues[x+1]<=minBatt) battVal[x]=0;
//		}
//
//
//	if(refreshCount==10)
//	{
//		if (dataCount>PreviousDataCount||dataCount==PreviousDataCount)
//		{
//			Waitmsg.setVisible(false);
//			Waitmsg.invalidate();
//			box2wait.setVisible(false);
//			box2wait.invalidate();
//		}
//
//		Unicode::snprintfFloat(INACoilDriverCurrentBuffer, INACOILDRIVERCURRENT_SIZE, "%.2f", packet->CoilDriverValues[1]);
//		INACoilDriverCurrent.invalidate();
//		Unicode::snprintf(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%i",battVal[0]);
//		INACoilCurrent.invalidate();
//		Unicode::snprintf(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%i",battVal[1]);
//		INASensorCurrent.invalidate();
//		refreshCount=0;
//		PreviousDataCount=dataCount;
//	}
//	refreshCount++;
//}




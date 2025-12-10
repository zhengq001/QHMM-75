#include <gui/twodscan_screen/TwoDScanView.hpp>
#include <touchgfx/Color.hpp>
#include <platform/core/MCUInstrumentation.hpp>
#include <touchgfx/hal/HAL.hpp>
#include <stdio.h>

uint8_t experimental=1;
//Test Mode
uint8_t Test=0;
uint8_t pixelOffsetCounter=0;

uint32_t offset = 0;
uint32_t initial_offset=0;
uint32_t initial_offset_MAX=0; //used for reverse direction
uint32_t line_offset=0; // This constant is overwritten in screensetup, so value is not important.
int pixelOffset=-11;
int completed_line_count=0;
int completed_x_count=0;
uint8_t offsetSelected=0;

extern float FFT_Max;
extern float FFT_Min;
extern float FFTpkpk;
extern int FFTValueCounter;
extern int startIndex;
extern int samples;
int recalculated=0;
float FFT_MaxPreviousState=0.0;
float FFT_MinPreviousState=0.0;

uint8_t normVal[2]={0};
uint8_t storedValue=0;
float recoveredVal=0;
uint8_t updatedVal=0;


float adc_VAL[2]={0};
float colourValue=0;
float intensityValue=0;
float MagValue[2]={0};

//Screen Area

uint16_t size_x=440; //800 max
uint16_t size_y=420; //420 max
uint16_t Xmax=440;
uint16_t Ymax=420; //320 typical
uint8_t maxRange=0;
uint16_t sizewOffset=0;

double XsizeCalculation=0.0;
double YsizeCalculation=0.0;
double XfractionalPart=0.0;
double YfractionalPart=0.0;
int minPixelX=0;
int minPixelY=0;
double stepRatio=0;

//scan area

extern float gridVal[9];

extern double StartX;
extern double EndX;
extern double StepX;
extern double StartY;
extern double EndY;
extern double StepY;

//double StartX=0.0;
//double EndX=65.0;
//double StepX=0.5;
//double StartY=0.0;
//double EndY=50.0;
//double StepY=0.5;

//Scan Area Calculation

double rangeX;
double rangeY;
double pointsX;
double pointsY;
double valueX;
double valueY;


//float FFTColourValue=0.0;

uint8_t pixel_x_size=20;
uint8_t pixel_y_size=20;
uint16_t pixelCounter=0;
uint16_t max_y;

//RGB888

int Data_Conversion=0; //8-bit data
uint8_t Red=0;
uint8_t Green=0;
uint8_t Blue=0;
uint8_t* dynamicPixelBuffer = nullptr;

int block=0;
int inverse=1;
int recalculating=0;

//motors
int lineCounter=0;
uint8_t normalData[460][440]={0,0};  //Can go up to 800, but set to 460 for max screen size
float actualLineData[560]={0.0};
float fftRange[2][440]={0.0,0.0};


//float normalData[20][1]={0,0};
uint32_t RGB888[6][6]={0,0};

//ScanMode

int ScanEnabled=0;
volatile int lineComplete=0;
uint8_t commandSent=0;
extern uint8_t direction;
int recalculatingCounter=0;

//ScanTime

int timeRemainingMins=0;
int timeRemainingSecs=0;
float ScanTimeRemaining=0.0;

//STATUS

extern uint8_t EMBStatus;
extern uint8_t MOTStatus;
uint8_t EMB_HandshakeCounter=0;
uint8_t MOTerrorCounter=0;
uint8_t EMBerrorCounter=0;
uint8_t resetDoneValue=0;
uint8_t EMBfailureCounter=0;
uint8_t completedScan=0;

//Settings

extern int coilValue;
extern int biasValue;
extern int PGA_Gain_Value;
extern int Gain;
extern int coilMax;
extern int biasMax;
extern int coilValueTemp;
extern float MCUsettings[14];
extern int average;

TwoDScanView::TwoDScanView()
{

}

void TwoDScanView::setupScreen()
{
	TwoDScanViewBase::setupScreen();
	presenter->SendData(0, 1);
	leftButton.setVisible(false);
	leftButton.invalidate();
	rightButton.setVisible(false);
	rightButton.invalidate();
	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();
	pixelOffsetCounter=0;
	//   presenter->MotorCommand(1, EndY);
	//    presenter->getGridData(GridScanValues);

#ifdef SIMULATOR
	srand((uint32_t)time(0));
#endif





	if(EMBStatus==0)
	{
		EMB.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
		EMB.invalidate();
	}

	if(EMBStatus==1)
	{
		EMB.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
		EMB.invalidate();
	}

	if(MOTStatus==0)
	{
		MOT.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
		MOT.invalidate();
	}

	if(MOTStatus==1)
	{
		MOT.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
		MOT.invalidate();
	}


	presenter->restoreSettings(MCUsettings);



	coilValue=MCUsettings[0];
	biasValue=MCUsettings[1];
	Gain=MCUsettings[2];
	average=MCUsettings[3];

	if(Gain==0) PGA_Gain_Value=1;
	if(Gain==1) PGA_Gain_Value=2;
	if(Gain==2) PGA_Gain_Value=5;
	if(Gain==3) PGA_Gain_Value=10;
	if(Gain==4) PGA_Gain_Value=20;
	if(Gain==5) PGA_Gain_Value=50;
	if(Gain==6) PGA_Gain_Value=100;
	if(Gain==7) PGA_Gain_Value=200;


	for (int i = 0; i < 9; i++) //Restores grid Data
	{
		gridVal[i]=MCUsettings[4+i];
	}



	sizeCalculation();

	if(pointsX>Xmax || pointsY>Ymax)
	{
		warningBox.setVisible(true);
		warningBox.invalidate();
		warningMsg.setVisible(true);
		warningMsg.invalidate();
		maxRange=1;
	}
	else
	{
		warningBox.setVisible(false);
		warningBox.invalidate();
		warningMsg.setVisible(false);
		warningMsg.invalidate();
		maxRange=0;
	}

	if (direction==1)
	{
		leftRowShift.setVisible(true);
		leftRowShift.invalidate();
		rightRowShift.setVisible(true);
		rightRowShift.invalidate();
		pixelShiftValue.setVisible(true);
		pixelShiftValue.invalidate();
		if (pixelOffsetCounter==0)
		{
			if(gridVal[2]==0.5) pixelOffset=-12;
			if(gridVal[2]==0.25) pixelOffset=-25;
			if(gridVal[2]==0.125) pixelOffset=-50;
			if(gridVal[2]==0.0625) pixelOffset=-88;
			Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
			pixelShiftValue.invalidate();
			pixelOffsetCounter=1;
		}


	}

	if (direction==0)
	{
		leftRowShift.setVisible(false);
		leftRowShift.invalidate();
		rightRowShift.setVisible(false);
		rightRowShift.invalidate();
		pixelShiftValue.setVisible(false);
		pixelShiftValue.invalidate();
		pixelOffset=0;
		Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
		pixelShiftValue.invalidate();

	}

	experimentalSetup.forceState(true);

	if (maxRange == 0)
	{


		if(experimental==0)  sizewOffset = size_x + (abs((pixelOffset/2)) * pixel_x_size);
		if(experimental==1)  sizewOffset = size_x - (abs((pixelOffset/2)) * pixel_x_size);

		max_y = HAL::DISPLAY_HEIGHT - size_y - 70;

		if (inverse == 0) line_offset = 0;
		if (inverse == 1) line_offset = (((sizewOffset) * pixel_y_size) * 4) * ((size_y / pixel_y_size) - 1);

		offset = 0;

		FFT_Max = 0;
		FFT_Min = 0;
		pixelCounter = 0;
		lineCounter = 0;



		if ((uint8_t*)HAL::getInstance()->getAnimationStorage() != 0)
		{
			uint8_t* pixelBuffer = (uint8_t*)HAL::getInstance()->getAnimationStorage();

			// Fill only sizewOffset * size_y area
			for (int y = 0; y < size_y; y++)
			{
				for (int x = 0; x < sizewOffset; x++, offset += 4)
				{
					pixelBuffer[offset + 0] = 255; // Blue
					pixelBuffer[offset + 1] = 255; // Green
					pixelBuffer[offset + 2] = 255; // Red
					pixelBuffer[offset + 3] = 255; // Alpha
				}
			}

			pixelDataWidget.setPosition(
					((HAL::DISPLAY_WIDTH / 2) - (sizewOffset / 2)) + 113,
					HAL::DISPLAY_HEIGHT - size_y - 65,
					sizewOffset,
					size_y
			);

			pixelDataWidget.setTouchable(false);
			pixelDataWidget.setBitmapFormat(Bitmap::ARGB8888);
			pixelDataWidget.setPixelData(pixelBuffer);


			if(experimental==0)
			{
				if (pixelOffset>0)
				{
					initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
					initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
				}

				if (pixelOffset<=0)
				{
					initial_offset = 0;
					initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - (pixelOffset/2)) - 1);
				}
			}

			if(experimental==1)
			{
				if (pixelOffset>0)
				{
					initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
					initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
				}

				if (pixelOffset<=0)
				{
					initial_offset = 0;
					initial_offset_MAX = (pixel_x_size * 4) * ((pointsX + (((pixelOffset/2))-1)));
				}
			}

			add(pixelDataWidget);
			pixelDataWidget.invalidate();
			offset = 0;
		}
		else
		{
			// noAnimationStorage.setVisible(true);
		}
	}

	valueX=0;
	valueY=0;
	pixelCounter=0;
	lineCounter=0;
	FFT_Min=0;
	FFT_Max=0;
	FFTpkpk=0;
	samples=0;
	recalculated=0;

	Unicode::snprintfFloat(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%.4f", valueX);
	INACoilCurrent.invalidate();

	Unicode::snprintf(TempDriBuffer, TEMPDRI_SIZE, "%d", samples);
	TempDri.invalidate();
	Unicode::snprintfFloat(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%.4f",valueY);
	INASensorCurrent.invalidate();
	Unicode::snprintfFloat(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%.2f", valueX);
	INACoilCurrent.invalidate();

	Unicode::snprintf(TempDriBuffer, TEMPDRI_SIZE, "%d", samples);
	TempDri.invalidate();
	Unicode::snprintfFloat(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%.2f",valueY);
	INASensorCurrent.invalidate();


	Unicode::snprintfFloat(FFTVal0Buffer, FFTVAL0_SIZE, "%.2f", FFT_Min); //This is used to reset the values to 0
	FFTVal0.invalidate();
	Unicode::snprintfFloat(FFTVal1Buffer, FFTVAL1_SIZE, "%.2f", FFT_Min);
	FFTVal1.invalidate();
	Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", FFT_Min);
	MinVal.invalidate();
	Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", FFT_Max);
	MaxVal.invalidate();
	Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", FFTpkpk);
	pkpkVal.invalidate();









}


void TwoDScanView::ADCPacketRecieved(float *ADCValues)
{

	//	if(ScanEnabled==1) // Added to prevent values being plotted should the ADC not stop when requested
	//	{
	FFTValueCounter=0;

	startIndex = samples+2 % 128; // Index of the oldest sample
	for (int block=0; block<10;block++)
	{
		samples++;

		if (Test==0) adc_VAL[block]=ADCValues[block];

		//			MagValue[block]=((adc_VAL[block]/(PGA_Gain_Value)*(biasValue/100)*0.0174));

		if (Test==1) ADCValues[block]=samples;

		normVal [block] = (uint8_t)(((ADCValues[block] - FFT_Min) / (FFT_Max - FFT_Min))*255);



		if (Test==0 && pixelCounter==(pointsX-1)) //updates FFT range at end of line to update plot
		{
			fftRange[0][completed_line_count]=FFT_Max;
			fftRange[1][completed_line_count]=FFT_Min;
		}

		if (Test==0 && (pixelCounter<pointsX-1))
		{
			actualLineData[pixelCounter]= (ADCValues[block]);
		}

		if (recalculating==0 && maxRange==0) Intensity_Plot(normVal[block]);

		if (Test==1)
		{
			FFT_Max=samples;
			FFT_Min=0;
			actualLineData[pixelCounter]= samples;
			fftRange[0][completed_line_count]=FFT_Max;
			fftRange[1][completed_line_count]=FFT_Min;



			//				if ((pixelCounter==pointsX))
			//				{
			//					recalculating=1;
			//					Recalculate_Intensity();
			//				}

		}

		if(maxRange==1)
		{
			pixelCounter++;
			if ((pixelCounter==pointsX))
			{
				pixelCounter=0;
				lineCounter++;
			}
		}


		if(Test==0)
		{
			if (ADCValues[block]>FFT_Max)
			{
				FFT_MaxPreviousState=FFT_Max;
				FFT_Max=ADCValues[block];

			}
			if(FFT_Min==0)
			{
				FFT_Min=ADCValues[block];

			}
			if (ADCValues[block]<FFT_Min)
			{
				FFT_MinPreviousState=FFT_Min;
				FFT_Min=ADCValues[block];
			}
		}

		valueX=pixelCounter*StepX;
		valueY=lineCounter*StepY;






		FFTpkpk=FFT_Max-FFT_Min;


		Unicode::snprintfFloat(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%.4f", valueX);
		INACoilCurrent.invalidate();

		Unicode::snprintf(TempDriBuffer, TEMPDRI_SIZE, "%d", samples);
		TempDri.invalidate();
		Unicode::snprintfFloat(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%.4f",valueY);
		INASensorCurrent.invalidate();


		Unicode::snprintfFloat(FFTVal0Buffer, FFTVAL0_SIZE, "%.2f", ADCValues[0]-FFT_Min);
		FFTVal0.invalidate();
		Unicode::snprintfFloat(FFTVal1Buffer, FFTVAL1_SIZE, "%.2f", ADCValues[1]-FFT_Min);
		FFTVal1.invalidate();
		Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", FFT_Min-FFT_Min);
		MinVal.invalidate();
		Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", FFT_Max-FFT_Min);
		MaxVal.invalidate();
		Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", FFTpkpk-FFT_Min);
		pkpkVal.invalidate();

		if(pixelCounter>0)
		{
			EMBfailureCounter=0;
			EMBerrorCounter=0;
			EMB.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
			Unicode::snprintf(EMBBuffer, EMB_SIZE, "%d", EMBerrorCounter);
			EMB.invalidate();
		}


		//							Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", pointsY);
		//							pkpkVal.invalidate();
		//			samples=samples+2;


		//	}



	}



	//		setup_Intensity_Plot(adc_VAL[1]);


}

void TwoDScanView::tearDownScreen()
{
	TwoDScanViewBase::tearDownScreen();
}


void TwoDScanView::sizeCalculation()
{
	rangeX=EndX-StartX;
	pointsX=rangeX/StepX;

	rangeY=EndY-StartY;
	pointsY=rangeY/StepY;

	XsizeCalculation=Xmax/pointsX;
	YsizeCalculation=Ymax/pointsY;
	stepRatio=StepX/StepY;
	if (stepRatio==1)
	{
		XfractionalPart = (XsizeCalculation - floor(XsizeCalculation));
		minPixelX=(XsizeCalculation-XfractionalPart);
		YfractionalPart = (YsizeCalculation - floor(YsizeCalculation));
		minPixelY=(YsizeCalculation-YfractionalPart);
		if (minPixelX<minPixelY) minPixelY=minPixelX;
		if (minPixelX>minPixelY) minPixelX=minPixelY;
		pixel_x_size=minPixelX;
		pixel_y_size=minPixelY;
		//	    if (size_x>Xmax || size_y>Ymax )
		//	    	{
		//	    	pixel_x_size=pixel_x_size-1;
		//	    	pixel_y_size=pixel_y_size-1;
		//	    	}
		size_x=pointsX*pixel_x_size;//540 max
		size_y=pointsY*pixel_y_size;//350 max

		if (size_y>375)
		{
			textArea3.setVisible(false);
		}
		else
		{
			textArea3.setVisible(true);
		}
		textArea3.invalidate();
	}

	if (stepRatio!=1)
	{
		if (stepRatio>1)
		{
			XfractionalPart = (XsizeCalculation - floor(XsizeCalculation));
			minPixelX=(XsizeCalculation-XfractionalPart);
			YfractionalPart = (YsizeCalculation - floor(YsizeCalculation));
			minPixelY=(YsizeCalculation-YfractionalPart);
			if (minPixelX<minPixelY) minPixelY=minPixelX;
			if (minPixelX>minPixelY) minPixelX=minPixelY;
			pixel_x_size=minPixelX;
			pixel_y_size=minPixelY;
			//		    if (size_x>Xmax || size_y>Ymax )
			//		    	{
			//		    	pixel_x_size=pixel_x_size-1;
			//		    	pixel_y_size=pixel_y_size-1;
			//		    	}

			size_x=pointsX*pixel_x_size; //540 max
			size_y=pointsY*pixel_y_size;//350 max

			if (size_y>375)
			{
				textArea3.setVisible(false);
			}
			else
			{
				textArea3.setVisible(true);
			}
			textArea3.invalidate();


		}
		if (stepRatio<1)
		{
			XfractionalPart = (XsizeCalculation - floor(XsizeCalculation));
			minPixelX=(XsizeCalculation-XfractionalPart);
			YfractionalPart = (YsizeCalculation - floor(YsizeCalculation));
			minPixelY=(YsizeCalculation-YfractionalPart);
			if (minPixelX<minPixelY) minPixelY=minPixelX;
			if (minPixelX>minPixelY) minPixelX=minPixelY;
			pixel_x_size=minPixelX;
			pixel_y_size=minPixelY*(1/stepRatio);
			//			    if (size_x>Xmax || size_y>Ymax )
			//			    	{
			//			    	pixel_x_size=pixel_x_size-1;
			//					pixel_y_size=pixel_y_size-1;
			//			    	}

			size_x=pointsX*pixel_x_size; //540 max
			size_y=pointsY*pixel_y_size;//350 max

			if (size_y>375)
			{
				textArea3.setVisible(false);
			}
			else
			{
				textArea3.setVisible(true);
			}
			textArea3.invalidate();
		}





	}
	//				Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", size_y);
	//				MinVal.invalidate();
	//				Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", size_x);
	//				MaxVal.invalidate();
	//				Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", minPixelY);
	//				pkpkVal.invalidate();

}

void TwoDScanView::Colour_Calculator(float Value)
{
	// Normalize input: expected input range is 0 to 255
	float norm = Value / 255.0f;

	// Define breakpoints
	float breaks[] = {0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 1.0f};

	// Define colour map (same as Python, but 0–255 scale)
	uint8_t colour_values[10][3] = {
			{0, 0, 0},
			{0, 0, 128},
			{0, 0, 255},
			{0, 128, 255},
			{0, 255, 255},
			{255, 255, 0},
			{255, 128, 0},
			{255, 0, 0},
			{128, 0, 0},
			{100, 0, 0}
	};

	// Clamp norm between 0 and 1
	if (norm < 0.0f) norm = 0.0f;
	if (norm > 1.0f) norm = 1.0f;

	// Find the two breakpoints between which norm lies
	int i = 0;
	for (i = 0; i < 9; i++) {
		if (norm >= breaks[i] && norm <= breaks[i + 1]) {
			break;
		}
	}

	// Linear interpolation
	float range = breaks[i + 1] - breaks[i];
	float t = (norm - breaks[i]) / range;

	Red   = (uint8_t)((1.0f - t) * colour_values[i][0] + t * colour_values[i + 1][0]);
	Green = (uint8_t)((1.0f - t) * colour_values[i][1] + t * colour_values[i + 1][1]);
	Blue  = (uint8_t)((1.0f - t) * colour_values[i][2] + t * colour_values[i + 1][2]);
}




//void TwoDScanView::Colour_Calculator(float Value)
//{
//
//	//	colourValue=Value;
//	//	Data_Conversion=int(float(((Value-FFT_Min)/(FFT_Max-FFT_Min)))*255);
//
//	Data_Conversion=uint8_t(Value);
//
//	//RED
//
//	if(Data_Conversion<108)
//	{
//		Red=0;
//	}
//
//	if(Data_Conversion>=108 && Data_Conversion<144)
//	{
//		Red=(255/(143-108)*(Data_Conversion-108));
//	}
//
//	if(Data_Conversion>=144 && Data_Conversion<216)
//	{
//		Red=255;
//	}
//
//	if(Data_Conversion>=216 && Data_Conversion<252)
//	{
//		Red=255-((255/(252-216)*(Data_Conversion-216)));
//	}
//
//	if(Data_Conversion>255)
//	{
//		Red=128;
//	}
//
//	//Green
//
//
//	if(Data_Conversion<36)
//	{
//		Green=0;
//	}
//
//	if(Data_Conversion>=36 && Data_Conversion<72)
//	{
//		Green=(128/(72-36)*(Data_Conversion-36));
//	}
//
//	if(Data_Conversion>=72 && Data_Conversion<108)
//	{
//		Green=128+(128/(108-72)*(Data_Conversion-72));
//	}
//
//	if(Data_Conversion>=108 && Data_Conversion<144)
//	{
//		Green=255;
//	}
//
//	if(Data_Conversion>=144 && Data_Conversion<180)
//	{
//		Green=255-(128/(180-144)*(Data_Conversion-144));
//	}
//
//	if(Data_Conversion>=180 && Data_Conversion<216)
//	{
//		Green=128-(128/(216-180)*(Data_Conversion-180));
//	}
//
//	if(Data_Conversion>255)
//	{
//		Green=0;
//	}
//
//	//Blue
//
//	if(Data_Conversion>=0 && Data_Conversion<36)
//	{
//		Blue=(128/(36-0)*(Data_Conversion-0));
//	}
//
//	if(Data_Conversion>=36 && Data_Conversion<72)
//	{
//		Blue=128+(128/(72-36)*(Data_Conversion-36));
//	}
//
//	if(Data_Conversion>=72 && Data_Conversion<108)
//	{
//		Blue=255;
//	}
//	if(Data_Conversion>=144 && Data_Conversion<180)
//	{
//		Blue=255-(255/(180-144)*(Data_Conversion-144));
//	}
//
//	if(Data_Conversion>=180 && Data_Conversion<255)
//	{
//		Blue=0;
//	}
//
//}


void TwoDScanView::Intensity_Plot(float Value) //single horizontal row
{

	if(experimental==0)
	{
		Unicode::snprintf(pkpkValBuffer, PKPKVAL_SIZE, "%d", recalculating);
		pkpkVal.invalidate();
		uint8_t* pixelBuffer = (uint8_t*)HAL::getInstance()->getAnimationStorage();
		Colour_Calculator(Value);

		if(direction==0 || resetDoneValue==2)  //forward direction
		{

			for (int y = 0; y < pixel_y_size; y++, offset += ((sizewOffset - pixel_x_size) * 4))
			{
				for (int x = 0; x < pixel_x_size; x++, offset += 4)
				{
					uint8_t alpha = 255;

					pixelBuffer[initial_offset + offset + line_offset + 0] = Blue;
					pixelBuffer[initial_offset + offset + line_offset + 1] = Green;
					pixelBuffer[initial_offset + offset + line_offset + 2] = Red;
					pixelBuffer[initial_offset + offset + line_offset + 3] = alpha;
				}
			}


			offset = 0;
			pixelCounter++;
			initial_offset += pixel_x_size * 4; //initial offset is determined by the x_size, not y_size as this determines the start position

		}

		if(direction==1 && resetDoneValue==3)
		{

			for (int y = 0; y < pixel_y_size; y++, offset+=((sizewOffset-pixel_x_size)*4)) //y interpolation
			{
				for (int x = 0; x < pixel_x_size; x++, offset += 4)					//x interpolation
				{
					uint8_t alpha = 255;


					// Due to endianness, ARGB8888 bytes are written backwards	//individual pixel value
					pixelBuffer[initial_offset_MAX + offset + line_offset + 0] = (uint8_t)(Blue);
					pixelBuffer[initial_offset_MAX + offset + line_offset + 1] = (uint8_t)(Green);
					pixelBuffer[initial_offset_MAX + offset + line_offset + 2] = (uint8_t)(Red);
					pixelBuffer[initial_offset_MAX + offset + line_offset + 3] = alpha;
					//			Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", offset);
					//			MaxVal.invalidate();
				}
			}


			offset=0;
			pixelCounter++;
			initial_offset_MAX-=(pixel_x_size*4); //initial offset is determined by the x_size, not y_size as this determines the start position
			pixelDataWidget.invalidate();
		}



		//	if (direction==1 && resetDoneValue==2) pixelCounter++;
		//	if (direction==1 && resetDoneValue==3) pixelCounter=int(pointsX)-1;
		//	if (recalculating==0)
		//	{




		if (pixelCounter==(size_x/pixel_x_size))
		{
			if(inverse==0) line_offset+=(((sizewOffset)*pixel_y_size)*4),pixelCounter=0,initial_offset=(pixelOffset/2)*(pixel_x_size*4),initial_offset_MAX=(pixel_x_size*4)*((pointsX-0)-1);
			if(inverse==1)
			{
				line_offset-=(((sizewOffset)*pixel_y_size)*4);
				pixelCounter=0;

				if(experimental==0)
				{
					if (pixelOffset>0)
					{
						initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
					}

					if (pixelOffset<=0)
					{
						initial_offset = 0;
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - (pixelOffset/2)) - 1);
					}
				}

				if(experimental==1)
				{
					if (pixelOffset>0)
					{
						initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
					}

					if (pixelOffset<=0)
					{
						initial_offset = 0;
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX + (((pixelOffset/2))-1)));
					}
				}

			}
			lineCounter++;
			Recalculate_Intensity();
			//
			//		if(offsetSelected==1) //right
			//		{
			//			pixelOffset++;
			//			Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
			//			pixelShiftValue.invalidate();
			//			remove(pixelDataWidget);
			//			pixelDataWidget.invalidate();
			//			setupScreen();
			//			pixelCounter=pointsX;
			//			lineCounter=pointsY;
			//			Recalculate_Intensity();
			//			offsetSelected=0;
			//
			//		}
			//
			//		if(offsetSelected==2)
			//		{
			//			pixelOffset--;
			//			Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
			//			pixelShiftValue.invalidate();
			//			remove(pixelDataWidget);
			//			pixelDataWidget.invalidate();
			//			setupScreen();
			//			pixelCounter=pointsX;
			//			lineCounter=pointsY;
			//			Recalculate_Intensity();
			//			offsetSelected=0;
			//
			//		}




		}
		if (lineCounter==pointsY && Test!=1)
		{
			if (inverse==0) line_offset=0, lineCounter=0;
			if (inverse==1) line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1),lineCounter=0,FFT_Max=0,FFT_Min=0,samples=0,Recalculate_Intensity();
		}
		//	}

		pixelDataWidget.invalidate();

	}

	else
	{


		Unicode::snprintf(pkpkValBuffer, PKPKVAL_SIZE, "%d", recalculating);
		pkpkVal.invalidate();
		uint8_t* pixelBuffer = (uint8_t*)HAL::getInstance()->getAnimationStorage();
		Colour_Calculator(Value);

		pixelCounter++;

		if(direction==0 || resetDoneValue==2)  //forward direction
		{

			//	if(pixelCounter<(pointsX))
			if(pixelCounter>(abs((pixelOffset/2))))
			{

				for (int y = 0; y < pixel_y_size; y++, offset += ((sizewOffset - pixel_x_size) * 4))
				{
					for (int x = 0; x < pixel_x_size; x++, offset += 4)
					{
						uint8_t alpha = 255;

						pixelBuffer[initial_offset + offset + line_offset + 0] = Blue;
						pixelBuffer[initial_offset + offset + line_offset + 1] = Green;
						pixelBuffer[initial_offset + offset + line_offset + 2] = Red;
						pixelBuffer[initial_offset + offset + line_offset + 3] = alpha;
					}
				}


				offset = 0;
				initial_offset += pixel_x_size * 4; //initial offset is determined by the x_size, not y_size as this determines the start position

			}
		}

		if(direction==1 && resetDoneValue==3)
		{
			if(pixelCounter>(abs((pixelOffset/2))))
			{

				for (int y = 0; y < pixel_y_size; y++, offset+=((sizewOffset-pixel_x_size)*4)) //y interpolation
				{
					for (int x = 0; x < pixel_x_size; x++, offset += 4)					//x interpolation
					{
						uint8_t alpha = 255;


						// Due to endianness, ARGB8888 bytes are written backwards	//individual pixel value
						pixelBuffer[initial_offset_MAX + offset + line_offset + 0] = (uint8_t)(Blue);
						pixelBuffer[initial_offset_MAX + offset + line_offset + 1] = (uint8_t)(Green);
						pixelBuffer[initial_offset_MAX + offset + line_offset + 2] = (uint8_t)(Red);
						pixelBuffer[initial_offset_MAX + offset + line_offset + 3] = alpha;
						//			Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", offset);
						//			MaxVal.invalidate();
					}
				}


				offset=0;
				initial_offset_MAX-=(pixel_x_size*4); //initial offset is determined by the x_size, not y_size as this determines the start position
				pixelDataWidget.invalidate();
			}
		}


		//	if (direction==1 && resetDoneValue==2) pixelCounter++;
		//	if (direction==1 && resetDoneValue==3) pixelCounter=int(pointsX)-1;
		//	if (recalculating==0)
		//	{




		if (pixelCounter==(size_x/pixel_x_size))
		{
			if(inverse==0) line_offset+=(((sizewOffset)*pixel_y_size)*4),pixelCounter=0,initial_offset=(pixelOffset/2)*(pixel_x_size*4),initial_offset_MAX=(pixel_x_size*4)*((pointsX-0)-1);
			if(inverse==1)
			{
				line_offset-=(((sizewOffset)*pixel_y_size)*4);
				pixelCounter=0;

				if(experimental==0)
				{
					if (pixelOffset>0)
					{
						initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
					}

					if (pixelOffset<=0)
					{
						initial_offset = 0;
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - (pixelOffset/2)) - 1);
					}
				}

				if(experimental==1)
				{
					if (pixelOffset>0)
					{
						initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
					}

					if (pixelOffset<=0)
					{
						initial_offset = 0;
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX + (((pixelOffset/2))-1)));
					}
				}

			}
			lineCounter++;
			Recalculate_Intensity_Experimental();
			//
			//		if(offsetSelected==1) //right
			//		{
			//			pixelOffset++;
			//			Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
			//			pixelShiftValue.invalidate();
			//			remove(pixelDataWidget);
			//			pixelDataWidget.invalidate();
			//			setupScreen();
			//			pixelCounter=pointsX;
			//			lineCounter=pointsY;
			//			Recalculate_Intensity();
			//			offsetSelected=0;
			//
			//		}
			//
			//		if(offsetSelected==2)
			//		{
			//			pixelOffset--;
			//			Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
			//			pixelShiftValue.invalidate();
			//			remove(pixelDataWidget);
			//			pixelDataWidget.invalidate();
			//			setupScreen();
			//			pixelCounter=pointsX;
			//			lineCounter=pointsY;
			//			Recalculate_Intensity();
			//			offsetSelected=0;
			//
			//		}




		}
		if (lineCounter==pointsY && Test!=1)
		{
			if (inverse==0) line_offset=0, lineCounter=0;
			if (inverse==1) line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1),lineCounter=0,FFT_Max=0,FFT_Min=0,samples=0,Recalculate_Intensity();
		}
		//	}

		pixelDataWidget.invalidate();

	}






	//		Unicode::snprintf(pkpkValBuffer, PKPKVAL_SIZE, "%d", recalculating);
	//		pkpkVal.invalidate();
	//		uint8_t* pixelBuffer = (uint8_t*)HAL::getInstance()->getAnimationStorage();
	//		Colour_Calculator(Value);
	//
	//
	//
	////		if(pixelCounter<(pointsX+(abs(pixelOffset))))
	////		{
	//			if(direction==0 || resetDoneValue==2)  //forward direction
	//			{
	//
	//				for (int y = 0; y < pixel_y_size; y++, offset += ((sizewOffset - pixel_x_size) * 4))
	//				{
	//					Unicode::snprintf(offsetValueBuffer, OFFSETVALUE_SIZE, "%d",initial_offset);
	//					offsetValue.invalidate();
	//					for (int x = 0; x < pixel_x_size; x++, offset += 4)
	//					{
	//						uint8_t alpha = 255;
	//
	//						pixelBuffer[initial_offset + offset + line_offset + 0] = Blue;
	//						pixelBuffer[initial_offset + offset + line_offset + 1] = Green;
	//						pixelBuffer[initial_offset + offset + line_offset + 2] = Red;
	//						pixelBuffer[initial_offset + offset + line_offset + 3] = alpha;
	//					}
	//				}
	//
	//
	//				offset = 0;
	//				initial_offset += pixel_x_size * 4; //initial offset is determined by the x_size, not y_size as this determines the start position
	//
	//
	//			}
	//	//	}
	//
	//		if(direction==1 && resetDoneValue==3)
	//
	////			if(pixelCounter<(pointsX))
	////			{
	//				{
	//
	//					for (int y = 0; y < pixel_y_size; y++, offset+=((sizewOffset-pixel_x_size)*4)) //y interpolation
	//					{
	//						Unicode::snprintf(offsetValueBuffer, OFFSETVALUE_SIZE, "%d",initial_offset_MAX);
	//						offsetValue.invalidate();
	//						for (int x = 0; x < pixel_x_size; x++, offset += 4)					//x interpolation
	//						{
	//							uint8_t alpha = 255;
	//
	//
	//							// Due to endianness, ARGB8888 bytes are written backwards	//individual pixel value
	//							pixelBuffer[initial_offset_MAX + offset + line_offset + 0] = (uint8_t)(Blue);
	//							pixelBuffer[initial_offset_MAX + offset + line_offset + 1] = (uint8_t)(Green);
	//							pixelBuffer[initial_offset_MAX + offset + line_offset + 2] = (uint8_t)(Red);
	//							pixelBuffer[initial_offset_MAX + offset + line_offset + 3] = alpha;
	//							//			Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", offset);
	//							//			MaxVal.invalidate();
	//						}
	//					}
	//
	//
	//					offset=0;
	//					initial_offset_MAX-=(pixel_x_size*4); //initial offset is determined by the x_size, not y_size as this determines the start position
	//					pixelDataWidget.invalidate();
	//
	//				}
	//
	//
	////			}
	//		pixelCounter++;
	//
	//		//	if (direction==1 && resetDoneValue==2) pixelCounter++;
	//		//	if (direction==1 && resetDoneValue==3) pixelCounter=int(pointsX)-1;
	//		//	if (recalculating==0)
	//		//	{
	//
	//
	//
	//
	//		if (pixelCounter==(size_x/pixel_x_size))
	//		{
	//			if(inverse==0) line_offset+=(((sizewOffset)*pixel_y_size)*4),pixelCounter=0,initial_offset=pixelOffset*(pixel_x_size*4),initial_offset_MAX=(pixel_x_size*4)*((pointsX-0)-1);
	//			if(inverse==1)
	//			{
	//				line_offset-=(((sizewOffset)*pixel_y_size)*4);
	//				pixelCounter=0;
	//				if(experimental==0)
	//				{
	//					if (pixelOffset>0)
	//					{
	//						initial_offset = pixelOffset * (pixel_x_size * 4);
	//						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
	//					}
	//
	//					if (pixelOffset<=0)
	//					{
	//						initial_offset = 0;
	//						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - pixelOffset) - 1);
	//					}
	//				}
	//
	//				if(experimental==1)
	//				{
	//					if (pixelOffset>0)
	//					{
	//						initial_offset = pixelOffset * (pixel_x_size * 4);
	//						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
	//					}
	//
	//					if (pixelOffset<=0)
	//					{
	//						initial_offset = 0;
	//						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX + ((pixelOffset)-1)));
	//					}
	//				}
	//			}
	//			lineCounter++;
	//	//		if(lineCounter==2) Recalculate_Intensity_Experimental();
	//			//
	//			//		if(offsetSelected==1) //right
	//			//		{
	//			//			pixelOffset++;
	//			//			Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
	//			//			pixelShiftValue.invalidate();
	//			//			remove(pixelDataWidget);
	//			//			pixelDataWidget.invalidate();
	//			//			setupScreen();
	//			//			pixelCounter=pointsX;
	//			//			lineCounter=pointsY;
	//			//			Recalculate_Intensity();
	//			//			offsetSelected=0;
	//			//
	//			//		}
	//			//
	//			//		if(offsetSelected==2)
	//			//		{
	//			//			pixelOffset--;
	//			//			Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
	//			//			pixelShiftValue.invalidate();
	//			//			remove(pixelDataWidget);
	//			//			pixelDataWidget.invalidate();
	//			//			setupScreen();
	//			//			pixelCounter=pointsX;
	//			//			lineCounter=pointsY;
	//			//			Recalculate_Intensity();
	//			//			offsetSelected=0;
	//			//
	//			//		}
	//
	//
	//
	//
	//		}
	//		if (lineCounter==pointsY && Test!=1)
	//		{
	//			if (inverse==0) line_offset=0, lineCounter=0;
	//			if (inverse==1) line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1),lineCounter=0,FFT_Max=0,FFT_Min=0,samples=0,Recalculate_Intensity();
	//		}
	//		//	}
	//
	//		pixelDataWidget.invalidate();
	//	}
}


void TwoDScanView::Recalculate_Intensity()
{

	recalculating=1;
	recalculatingCounter++;
	completed_x_count=pixelCounter;
	completed_line_count=lineCounter;
	line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1); //sets start to max y
	if (pixelOffset>0)
	{
		initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
		initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
	}

	if (pixelOffset<=0)
	{
		initial_offset = 0;
		initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - (pixelOffset/2)) - 1);
	}
	pixelCounter=0;
	lineCounter=0;

	for (int x_data=0; x_data<pointsX; x_data++) //Scales for the current line
	{
		normalData[x_data][completed_line_count-1]=(uint8_t)(((actualLineData[x_data]- fftRange[1][completed_line_count-1]) / (fftRange[0][completed_line_count-1] - fftRange[1][completed_line_count-1])) * 255);   //Scales each line with FFT data
	}

	for (int y_data=0; y_data<completed_line_count; y_data++) //re-calulates new colour based on the new limits with raw values stored
	{

		for (int x_data=0; x_data<pointsX; x_data++) //This will re-calculate the final line up to the x-point
		{

			uint8_t* pixelBuffer = (uint8_t*)HAL::getInstance()->getAnimationStorage();

			//reconstruct data here for Uint8_t

			recoveredVal=((normalData[x_data][y_data]*(fftRange[0][y_data]-fftRange[1][y_data])/255)+fftRange[1][y_data]);

			updatedVal=(uint8_t)(((recoveredVal - fftRange[1][completed_line_count-1]) / (fftRange[0][completed_line_count-1] - fftRange[1][completed_line_count-1])) * 255);  //This should be unscalled value

			Colour_Calculator(updatedVal);


			if(direction==0 || lineCounter%2==0)  //forward direction
			{
				for (int y = 0; y < pixel_y_size; y++, offset += ((sizewOffset - pixel_x_size) * 4))
				{
					for (int x = 0; x < pixel_x_size; x++, offset += 4)
					{
						uint8_t alpha = 255;

						pixelBuffer[initial_offset + offset + line_offset + 0] = Blue;
						pixelBuffer[initial_offset + offset + line_offset + 1] = Green;
						pixelBuffer[initial_offset + offset + line_offset + 2] = Red;
						pixelBuffer[initial_offset + offset + line_offset + 3] = alpha;
					}
				}


				offset = 0;
				pixelCounter++;
				initial_offset += pixel_x_size * 4;
			}

			if(direction==1 && lineCounter%2==1)   //reverse direction
			{
				for (int y = 0; y < pixel_y_size; y++, offset+=((sizewOffset-pixel_x_size)*4)) //y interpolation
				{
					for (int x = 0; x < pixel_x_size; x++, offset += 4)					//x interpolation
					{
						uint8_t alpha = 255;


						// Due to endianness, ARGB8888 bytes are written backwards	//individual pixel value
						pixelBuffer[initial_offset_MAX + offset + line_offset + 0] = (uint8_t)(Blue);
						pixelBuffer[initial_offset_MAX + offset + line_offset + 1] = (uint8_t)(Green);
						pixelBuffer[initial_offset_MAX + offset + line_offset + 2] = (uint8_t)(Red);
						pixelBuffer[initial_offset_MAX + offset + line_offset + 3] = alpha;
					}
				}


				offset=0;
				pixelCounter++;
				initial_offset_MAX-=(pixel_x_size*4); //initial offset is determined by the x_size, not y_size as this determines the start position
			}



			if (pixelCounter==(size_x/pixel_x_size))
			{
				if(inverse==0) line_offset+=(((sizewOffset)*pixel_y_size)*4),pixelCounter=0,initial_offset=(pixelOffset/2)*(pixel_x_size*4),initial_offset_MAX=(pixel_x_size*4)*((pointsX-0)-1);
				if(inverse==1)
				{
					line_offset-=(((sizewOffset)*pixel_y_size)*4);
					pixelCounter=0;
					if (pixelOffset>0)
					{
						initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
					}

					if (pixelOffset<=0)
					{
						initial_offset = 0;
						initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - (pixelOffset/2)) - 1);
					}
				}
				lineCounter++;

				if (ScanEnabled==1)
				{
				}
			}
			if (lineCounter==pointsY && Test!=1)
			{
				if (inverse==0) line_offset=0, lineCounter=0;
				timeRemainingSecs=0;
				Unicode::snprintf(TimeRemainSecsBuffer, TIMEREMAINSECS_SIZE, "%d", timeRemainingSecs);
				TimeRemainSecs.invalidate();
				if (inverse==1) line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1),lineCounter=0,FFT_Max=0,FFT_Min=0,samples=0,Recalculate_Intensity();
			}

			pixelDataWidget.invalidate();

		}
	}



	recalculating=0;


}

void TwoDScanView::Recalculate_Intensity_Experimental()
{

	recalculating=1;
	recalculatingCounter++;
	completed_x_count=pixelCounter;
	completed_line_count=lineCounter;
	line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1); //sets start to max y
	if(experimental==0)
	{
		if (pixelOffset>0)
		{
			initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
			initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
		}

		if (pixelOffset<=0)
		{
			initial_offset = 0;
			initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - (pixelOffset/2)) - 1);
		}
	}

	if(experimental==1)
	{
		if (pixelOffset>0)
		{
			initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
			initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
		}

		if (pixelOffset<=0)
		{
			initial_offset = 0;
			initial_offset_MAX = (pixel_x_size * 4) * ((pointsX + (((pixelOffset/2))-1)));
		}
	}
	pixelCounter=0;
	lineCounter=0;

	for (int x_data=0; x_data<pointsX; x_data++) //Scales for the current line
	{
		normalData[x_data][completed_line_count-1]=(uint8_t)(((actualLineData[x_data]- fftRange[1][completed_line_count-1]) / (fftRange[0][completed_line_count-1] - fftRange[1][completed_line_count-1])) * 255);   //Scales each line with FFT data
	}

	for (int y_data=0; y_data<completed_line_count; y_data++) //re-calulates new colour based on the new limits with raw values stored
	{

		for (int x_data=0; x_data<(pointsX); x_data++) //This will re-calculate the final line up to the x-point
		{

			uint8_t* pixelBuffer = (uint8_t*)HAL::getInstance()->getAnimationStorage();

			//reconstruct data here for Uint8_t

			recoveredVal=((normalData[x_data][y_data]*(fftRange[0][y_data]-fftRange[1][y_data])/255)+fftRange[1][y_data]);

			updatedVal=(uint8_t)(((recoveredVal - fftRange[1][completed_line_count-1]) / (fftRange[0][completed_line_count-1] - fftRange[1][completed_line_count-1])) * 255);  //This should be unscalled value

			Colour_Calculator(updatedVal);

			pixelCounter++;

			if(direction==0 || lineCounter%2==0)  //forward direction
			{
				if(x_data>abs((pixelOffset/2))-1)
				{

					for (int y = 0; y < pixel_y_size; y++, offset += ((sizewOffset - pixel_x_size) * 4))
					{
						for (int x = 0; x < pixel_x_size; x++, offset += 4)
						{
							uint8_t alpha = 255;

							pixelBuffer[initial_offset + offset + line_offset + 0] = Blue;
							pixelBuffer[initial_offset + offset + line_offset + 1] = Green;
							pixelBuffer[initial_offset + offset + line_offset + 2] = Red;
							pixelBuffer[initial_offset + offset + line_offset + 3] = alpha;
						}
					}


					offset = 0;
					initial_offset += pixel_x_size * 4;
				}
			}

			if(direction==1 && lineCounter%2==1)   //reverse direction
			{

				if(x_data>abs((pixelOffset/2))-1)

				{
					for (int y = 0; y < pixel_y_size; y++, offset+=((sizewOffset-pixel_x_size)*4)) //y interpolation
					{
						for (int x = 0; x < pixel_x_size; x++, offset += 4)					//x interpolation
						{
							uint8_t alpha = 255;


							// Due to endianness, ARGB8888 bytes are written backwards	//individual pixel value
							pixelBuffer[initial_offset_MAX + offset + line_offset + 0] = (uint8_t)(Blue);
							pixelBuffer[initial_offset_MAX + offset + line_offset + 1] = (uint8_t)(Green);
							pixelBuffer[initial_offset_MAX + offset + line_offset + 2] = (uint8_t)(Red);
							pixelBuffer[initial_offset_MAX + offset + line_offset + 3] = alpha;
						}
					}


					offset=0;
					initial_offset_MAX-=(pixel_x_size*4); //initial offset is determined by the x_size, not y_size as this determines the start position
				}
			}



			if (pixelCounter==(size_x/pixel_x_size))
			{
				if(inverse==0) line_offset+=(((sizewOffset)*pixel_y_size)*4),pixelCounter=0,initial_offset=(pixelOffset/2)*(pixel_x_size*4),initial_offset_MAX=(pixel_x_size*4)*((pointsX-0)-1);
				if(inverse==1)
				{
					line_offset-=(((sizewOffset)*pixel_y_size)*4);
					pixelCounter=0;
					if(experimental==0)
					{
						if (pixelOffset>0)
						{
							initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
							initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
						}

						if (pixelOffset<=0)
						{
							initial_offset = 0;
							initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - (pixelOffset/2)) - 1);
						}
					}

					if(experimental==1)
					{
						if (pixelOffset>0)
						{
							initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
							initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
						}

						if (pixelOffset<=0)
						{
							initial_offset = 0;
							initial_offset_MAX = (pixel_x_size * 4) * ((pointsX + (((pixelOffset/2))-1)));
						}
					}
				}
				lineCounter++;

				if (ScanEnabled==1)
				{
				}
			}
			if (lineCounter==pointsY && Test!=1)
			{
				if (inverse==0) line_offset=0, lineCounter=0;
				timeRemainingSecs=0;
				Unicode::snprintf(TimeRemainSecsBuffer, TIMEREMAINSECS_SIZE, "%d", timeRemainingSecs);
				TimeRemainSecs.invalidate();
				if (inverse==1) line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1),lineCounter=0,FFT_Max=0,FFT_Min=0,samples=0,Recalculate_Intensity();
			}

			pixelDataWidget.invalidate();

		}
	}



	recalculating=0;


}








void TwoDScanView::Reset()
{

	//	presenter->SendData(1, 0);
	valueX=0;
	valueY=0;
	pixelCounter=0;
	lineCounter=0;
	FFT_Min=0;
	FFT_Max=0;
	FFTpkpk=0;
	samples=0;
	recalculated=0;

	Unicode::snprintfFloat(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%.4f", valueX);
	INACoilCurrent.invalidate();

	Unicode::snprintf(TempDriBuffer, TEMPDRI_SIZE, "%d", samples);
	TempDri.invalidate();
	Unicode::snprintfFloat(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%.4f",valueY);
	INASensorCurrent.invalidate();

	if (inverse==0) line_offset=0;
	if (inverse==1) line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1);
	offset=0;

	if(experimental==0)
	{
		if (pixelOffset>0)
		{
			initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
			initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
		}

		if (pixelOffset<=0)
		{
			initial_offset = 0;
			initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - (pixelOffset/2)) - 1);
		}
	}

	if(experimental==1)
	{
		if (pixelOffset>0)
		{
			initial_offset = (pixelOffset/2) * (pixel_x_size * 4);
			initial_offset_MAX = (pixel_x_size * 4) * ((pointsX - 1));
		}

		if (pixelOffset<=0)
		{
			initial_offset = 0;
			initial_offset_MAX = (pixel_x_size * 4) * ((pointsX + (((pixelOffset/2))-1)));
		}
	}





	//	initial_offset_MAX=(pixel_x_size*4)*((pointsX-pixelOffset)-1);

	uint8_t* pixelBuffer = (uint8_t*)HAL::getInstance()->getAnimationStorage();

	for (int y = 0; y < size_y; y++)
	{
		for (int x = 0; x < size_x; x++, offset += 4)
		{
			uint8_t alpha = 255;

			// Due to endianness, ARGB8888 bytes are written backwards
			pixelBuffer[offset + 0] = (uint8_t)(255);
			pixelBuffer[offset + 1] = (uint8_t)(255);
			pixelBuffer[offset + 2] = (uint8_t)(255);
			pixelBuffer[offset + 3] = alpha;
		}
	}

	pixelDataWidget.invalidate();

	offset=0;

	Unicode::snprintfFloat(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%.2f", valueX);
	INACoilCurrent.invalidate();

	Unicode::snprintf(TempDriBuffer, TEMPDRI_SIZE, "%d", samples);
	TempDri.invalidate();
	Unicode::snprintfFloat(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%.2f",valueY);
	INASensorCurrent.invalidate();


	Unicode::snprintfFloat(FFTVal0Buffer, FFTVAL0_SIZE, "%.2f", FFT_Min); //This is used to reset the values to 0
	FFTVal0.invalidate();
	Unicode::snprintfFloat(FFTVal1Buffer, FFTVAL1_SIZE, "%.2f", FFT_Min);
	FFTVal1.invalidate();
	Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", FFT_Min);
	MinVal.invalidate();
	Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", FFT_Max);
	MaxVal.invalidate();
	Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", FFTpkpk);
	pkpkVal.invalidate();


}


void TwoDScanView::startScan()
{
	//Reset();

	remove(pixelDataWidget);
	pixelDataWidget.invalidate();
	setupScreen();
	ScanEnabled=1;
	commandSent=0;
	StopScanButton.setVisible(true);
	StopScanButton.invalidate();
	ScanButton.setVisible(false);
	ScanButton.invalidate();
	presenter->scanEndabled(ScanEnabled);

}

void TwoDScanView::stopScan()
{
	ScanEnabled=2;
	commandSent=0;
	StopScanButton.setVisible(false);
	StopScanButton.invalidate();
	PleaseWaitButton.setVisible(true);
	PleaseWaitButton.invalidate();
	presenter->scanEndabled(ScanEnabled);


	initial_offset=0;
	line_offset=(((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1);


	pixelCounter=0;
	samples=0;
	lineCounter=0;
	FFT_Min=0.00;
	FFT_Max=0.00;
	FFTpkpk=0.00;

	Unicode::snprintf(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%d", pixelCounter);
	INACoilCurrent.invalidate();

	Unicode::snprintf(TempDriBuffer, TEMPDRI_SIZE, "%d", samples);
	TempDri.invalidate();
	Unicode::snprintf(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%d",lineCounter);
	INASensorCurrent.invalidate();


	Unicode::snprintfFloat(FFTVal0Buffer, FFTVAL0_SIZE, "%.2f", 0);
	FFTVal0.invalidate();
	Unicode::snprintfFloat(FFTVal1Buffer, FFTVAL1_SIZE, "%.2f", 0);
	FFTVal1.invalidate();
	Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", FFT_Min);
	MinVal.invalidate();
	Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", FFT_Max);
	MaxVal.invalidate();
	Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", FFTpkpk);

	uint8_t* pixelBuffer = (uint8_t*)HAL::getInstance()->getAnimationStorage();

	for (int y = 0; y < size_y; y++)
	{
		for (int x = 0; x < size_x; x++, offset += 4)
		{
			uint8_t alpha = 255;


			// Due to endianness, ARGB8888 bytes are written backwards
			pixelBuffer[offset + 0] = (uint8_t)(255);
			pixelBuffer[offset + 1] = (uint8_t)(255);
			pixelBuffer[offset + 2] = (uint8_t)(255);
			pixelBuffer[offset + 3] = alpha;
		}
	}

	pixelDataWidget.invalidate();
}

void TwoDScanView::motorResetScanComplete(uint8_t resetDone)
{



	//	downButton.setVisible(true);
	//	downButton.invalidate();






	if(resetDone==1)
	{
		ScanButton.setVisible(true);
		ScanButton.invalidate();
		PleaseWaitButton.setVisible(false);
		PleaseWaitButton.invalidate();
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		resetDoneValue=1;
		Reset();
	}

	if(resetDone==2)  //right
	{
		rightButton.setVisible(true);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		resetDoneValue=2;

	}

	if(resetDone==3) //left
	{
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(true);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		resetDoneValue=3;
	}

	if(resetDone==4) //up
	{
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(true);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		resetDoneValue=4;
	}

	if(resetDone==5) //down
	{
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(true);
		downButton.invalidate();
		resetDoneValue=5;
	}
	if(resetDone==6) //EMB handshake
	{
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		EMB.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
		EMB.invalidate();
		EMBStatus=1;
		EMB_HandshakeCounter=0; //Resets handshake fail counter
		resetDoneValue=6;
	}
	if(resetDone==7) //MOT handshake
	{
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		MOT.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
		MOT.invalidate();
		MOTStatus=1;
		resetDoneValue=7;
	}
	if(resetDone==8) //EMB handshake
	{
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		EMB.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
		EMB.invalidate();
		EMBStatus=0;
		resetDoneValue=8;
		EMBfailureCounter++;
		if(ScanEnabled==1 && EMB_HandshakeCounter==0 && EMBfailureCounter%2==0)
		{
			lineCounter--;
			line_offset=((((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1)*lineCounter);
			EMB_HandshakeCounter=1;
			EMBerrorCounter++;
			Unicode::snprintf(EMBBuffer, EMB_SIZE, "%d", EMBerrorCounter);
			EMB.invalidate();
			pixelCounter=0;


		}
	}
	if(resetDone==9) //MOT handshake
	{
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		MOT.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
		MOT.invalidate();
		MOTStatus=0;
		MOTerrorCounter++;
		Unicode::snprintf(MOTBuffer, MOT_SIZE, "%d", MOTerrorCounter);
		MOT.invalidate();
		resetDoneValue=1;
	}

	if(resetDone==10)
	{
		ScanButton.setVisible(true);
		ScanButton.invalidate();
		PleaseWaitButton.setVisible(false);
		PleaseWaitButton.invalidate();
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		resetDoneValue=1;
		completedScan=1;
		ScanEnabled=0;
	}

	if(resetDone==11) //Retry Command
	{
		rightButton.setVisible(false);
		rightButton.invalidate();
		leftButton.setVisible(false);
		leftButton.invalidate();
		upButton.setVisible(false);
		upButton.invalidate();
		downButton.setVisible(false);
		downButton.invalidate();
		EMB.setColor(touchgfx::Color::getColorFromRGB(155, 165, 0));
		EMBStatus=0;
		resetDoneValue=11;
		EMBfailureCounter++;
		EMBerrorCounter++;
		Unicode::snprintf(EMBBuffer, EMB_SIZE, "%d", EMBerrorCounter);
		EMB.invalidate();
		//		if(ScanEnabled==1 && EMB_HandshakeCounter==0 && EMBfailureCounter%2==0)
		//		{
		//			lineCounter--;
		//			line_offset=((((sizewOffset)*pixel_y_size)*4)*((size_y/pixel_y_size)-1)*lineCounter);
		//			EMB_HandshakeCounter=1;
		//			EMBerrorCounter++;
		//			Unicode::snprintf(EMBBuffer, EMB_SIZE, "%d", EMBerrorCounter);
		//			EMB.invalidate();
		//			pixelCounter=0;
		//
		//
		//		}
	}

	//PleaseWaitButton.setvisible(true);
	//PleaseWaitButton.invalidate();
}

void TwoDScanView::scanTimeRemaining(float ScanTimeRemaining)
{
	timeRemainingMins=floor(ScanTimeRemaining/60);
	timeRemainingSecs=((ScanTimeRemaining/60)-timeRemainingMins)*60;

	if(timeRemainingMins>=2)
	{
		TimeRemainMins.setVisible(true);
		TimeRemainMins.invalidate();
		TimeRemainMin.setVisible(false);
		TimeRemainMin.invalidate();
		TimeRemainSecs.setVisible(false);
		TimeRemainSecs.invalidate();
		Unicode::snprintf(TimeRemainMinsBuffer, TIMEREMAINMINS_SIZE, "%d", timeRemainingMins+1);
		TimeRemainMins.invalidate();
	}

	if(timeRemainingMins<2)
	{
		TimeRemainMins.setVisible(false);
		TimeRemainMins.invalidate();
		TimeRemainMin.setVisible(true);
		TimeRemainMin.invalidate();
		TimeRemainSecs.setVisible(false);
		TimeRemainSecs.invalidate();
		Unicode::snprintf(TimeRemainMinBuffer, TIMEREMAINMIN_SIZE, "%d", timeRemainingMins+1);
		TimeRemainMin.invalidate();
	}

	if(timeRemainingMins==0)
	{
		TimeRemainMins.setVisible(false);
		TimeRemainMins.invalidate();
		TimeRemainMin.setVisible(false);
		TimeRemainMin.invalidate();
		TimeRemainSecs.setVisible(true);
		TimeRemainSecs.invalidate();
		Unicode::snprintf(TimeRemainSecsBuffer, TIMEREMAINSECS_SIZE, "%d", timeRemainingSecs);
		TimeRemainSecs.invalidate();
	}

}

void TwoDScanView::rightShiftClicked()
{
	offsetSelected=1;

	if(ScanEnabled!=1)
	{
		pixelOffset++;
		Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
		pixelShiftValue.invalidate();
		remove(pixelDataWidget);
		pixelDataWidget.invalidate();
		if(completedScan==0)
		{
			setupScreen();
			//			Recalculate_Intensity();
		}

		if(completedScan==1)
		{
			setupScreen();
			pixelCounter=pointsX;
			lineCounter=pointsY;
			if (experimental==0) Recalculate_Intensity();
			if (experimental==1) Recalculate_Intensity_Experimental();
		}

	}

	background.invalidate();

	box1.invalidate();


}



void TwoDScanView::leftShiftClicked()
{
	offsetSelected=2;

	if(ScanEnabled!=1)
	{
		pixelOffset--;
		Unicode::snprintf(pixelShiftValueBuffer, PIXELSHIFTVALUE_SIZE, "%d", pixelOffset);
		pixelShiftValue.invalidate();
		remove(pixelDataWidget);
		pixelDataWidget.invalidate();

		if(completedScan==0)
		{
			setupScreen();
			//		Recalculate_Intensity();
		}

		if(completedScan==1)
		{
			setupScreen();
			//			Recalculate_Intensity();
			pixelCounter=pointsX;
			lineCounter=pointsY;
			if (experimental==0) Recalculate_Intensity();
			if (experimental==1) Recalculate_Intensity_Experimental();
			//			ScanEnabled=0;
		}

	}

	box1.invalidate();
	background.invalidate();


}

void TwoDScanView::ExperimentalSetting()
{
	if(experimentalSetup.getState()==false)
	{
		experimental=0;
		remove(pixelDataWidget);
		pixelDataWidget.invalidate();
		setupScreen();
	}
	if(experimentalSetup.getState()==true)
	{
		experimental=1;
		remove(pixelDataWidget);
		pixelDataWidget.invalidate();
		setupScreen();
		//	presenter->SendData(6,2);

	}

	background.invalidate();
	box1.invalidate();
}

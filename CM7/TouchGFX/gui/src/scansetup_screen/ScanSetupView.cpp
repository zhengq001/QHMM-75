#include <gui/scansetup_screen/ScanSetupView.hpp>
#include <touchgfx/Color.hpp>
//#include <gui/common/CustomKeyboard.hpp>

int StartXbuf[8]={0};
int EndXbuf[8]={0};
int StepXbuf[8]={0};
int StartYbuf[8]={0};
int EndYbuf[8]={0};
int StepYbuf[8]={0};
int StartZbuf[8]={0};
int EndZbuf[8]={0};
int StepZXbuf[8]={0};

double StartXbufall[8];

double StartX=0.0;
double EndX=0.0;
double StepX=0.0;
double StartY=0;
double EndY=0.0;
double StepY=0.0;
double StartZ=0.0;
double EndZ=0.0;
double StepZ=0.0;

uint8_t stepXCounter=0;
uint8_t stepYCounter=0;

int StartXmod=0;
int EndXmod=0;
int StepXmod=0;
int StartYmod=0;
int EndYmod=0;
int StepYmod=0;
int StartZmod=0;
int EndZmod=0;
int StepZmod=0;

int kbVisible=0;
extern int decPoint;
extern int incDecPoint;

extern int motorSetting[5];

float gridVal[9];
extern int negFlag;
extern int tempbuf[8];
extern int len;
extern double tempValue;

extern int coilValue;
extern int biasValue;
extern int PGA_Gain_Value;
extern int Gain;
extern int coilMax;
extern int biasMax;
extern int coilValueTemp;
extern int average;

extern int settingsindx;

extern Unicode::UnicodeChar settingsBuf[18];

int direction=0; //0 for single, 1 for bidirectional

float MCUsettings[14];

extern int offSwitchcounter;  //used to prevent bouncing of soft switch

extern uint8_t EMBStatus;
extern uint8_t MOTStatus;

ScanSetupView::ScanSetupView()
{

}

void ScanSetupView::setupScreen()
{
//	do
//	{
//	presenter->SendData(10,0);
//	HAL_Delay(10);
//	}
//	while (Gain==0);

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


		keyboard.setPosition(403,0,640,480);
		add(keyboard);
		keyboard.setVisible (false);
		keyboard.invalidate();
		DoneButton.setVisible(false);
		DoneButton.invalidate();

		directionButton.setVisible(true);
		directionButton.invalidate();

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

	    direction=MCUsettings[13];

	    if(direction==0) directionButton.forceState(false);
	    if(direction==1) directionButton.forceState(true);

	    directionButton.invalidate();


	    if (gridVal[2]==0.0625)stepXCounter=0;
	    if (gridVal[2]==0.125)stepXCounter=1;
	    if (gridVal[2]==0.250)stepXCounter=2;
	    if (gridVal[2]==0.500)stepXCounter=3;

	    if (gridVal[5]==0.0625) stepYCounter=0;
	    if (gridVal[5]==0.125) stepYCounter=1;
	    if (gridVal[5]==0.25) stepYCounter=2;
	    if (gridVal[5]==0.5) stepYCounter=3;
	    if (gridVal[5]==1.0) stepYCounter=4;
	    if (gridVal[5]==2.0) stepYCounter=5;
	    if (gridVal[5]==4.0) stepYCounter=6;
	    if (gridVal[5]==5.0) stepYCounter=7;
	    if (gridVal[5]==10.0) stepYCounter=8;
	    if (gridVal[5]==20.0) stepYCounter=9;

		Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
		coilSet.invalidate();
		Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
		biasSet.invalidate();
		Unicode::snprintf(PGASetBuffer, PGASET_SIZE, "%d", PGA_Gain_Value);
		PGASet.invalidate();
		Unicode::snprintf(averageSetBuffer, AVERAGESET_SIZE, "%d", average);
		averageSet.invalidate();

		Unicode::snprintfFloat(textAreaStartXBuffer, TEXTAREASTARTX_SIZE, "%.2f", gridVal[0]);
		textAreaStartX.invalidate();
		Unicode::snprintfFloat(textAreaEndXBuffer, TEXTAREAENDX_SIZE, "%.4f", gridVal[1]);
		textAreaEndX.invalidate();
		Unicode::snprintfFloat(textAreaStepXBuffer, TEXTAREASTEPX_SIZE, "%.4f", gridVal[2]);
		textAreaStepX.invalidate();
		Unicode::snprintfFloat(textAreaStartYBuffer, TEXTAREASTARTX_SIZE, "%.2f", gridVal[3]);
		textAreaStartX.invalidate();
		Unicode::snprintfFloat(textAreaEndYBuffer, TEXTAREAENDX_SIZE, "%.2f", gridVal[4]);
		textAreaEndX.invalidate();
		Unicode::snprintfFloat(textAreaStepYBuffer, TEXTAREASTEPX_SIZE, "%.4f", gridVal[5]);
		textAreaStepX.invalidate();
		Unicode::snprintfFloat(textAreaStartZBuffer, TEXTAREASTARTX_SIZE, "%.2f", gridVal[6]);
		textAreaStartX.invalidate();
		Unicode::snprintfFloat(textAreaEndZBuffer, TEXTAREAENDX_SIZE, "%.2f", gridVal[7]);
		textAreaEndX.invalidate();
		Unicode::snprintfFloat(textAreaStepZBuffer, TEXTAREASTEPX_SIZE, "%.4f", gridVal[8]);
		textAreaStepX.invalidate();










		//    count=0;
		//    refreshCount=0;
		//    	rmsVal0.setPosition(20, 261, 303, 30);
		//    	rmsVal0.invalidate();
		//    	 MaxVal.setPosition(20, 291, 303, 30);
		//    	 MaxVal.invalidate();
		//    	 MinVal.setPosition(20, 321, 303, 30);
		//    	 MinVal.invalidate();
		//    	 pkpkVal.setPosition(20, 351, 303, 30);
		//    	 pkpkVal.invalidate();

}

void ScanSetupView::tearDownScreen()
{
	ScanSetupViewBase::tearDownScreen();
}

void ScanSetupView::StartXClicked()
{

	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();

	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();

	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 128));
	boxWithBorderStartX.invalidate();
	xClickedOpen();

	StartXmod=1;
	EndXmod=0;
	StepXmod=0;
	StartYmod=0;
	EndYmod=0;
	StepYmod=0;
	StartZmod=0;
	EndZmod=0;
	StepZmod=0;
	if(textAreaStartXBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStartXBuffer, TEXTAREASTARTX_SIZE);
		textAreaStartX.invalidate();
	}


}

void ScanSetupView::EndXClicked()
{


	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();

	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();


	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 128));
	boxWithBorderEndX.invalidate();

	xClickedOpen();

	StartXmod=0;
	EndXmod=1;
	StepXmod=0;
	StartYmod=0;
	EndYmod=0;
	StepYmod=0;
	StartZmod=0;
	EndZmod=0;
	StepZmod=0;
	if(textAreaEndXBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaEndXBuffer, TEXTAREAENDX_SIZE);
		textAreaEndX.invalidate();
	}

}

void ScanSetupView::StepXClicked()
{

	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();




	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(false);  //show keyboard
	keyboard.invalidate();

	upButton.setVisible(true);
	upButton.invalidate();
	downButton.setVisible(true);
	downButton.invalidate();

	upButton.setPosition(330,300,100, 100);
	upButton.invalidate();
	downButton.setPosition(434,300,100, 100);
	downButton.invalidate();

	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 128));
	boxWithBorderStepX.invalidate();

	xClickedOpen();

	StartXmod=0;
	EndXmod=0;
	StepXmod=1;
	StartYmod=0;
	EndYmod=0;
	StepYmod=0;
	StartZmod=0;
	EndZmod=0;
	StepZmod=0;
	if(textAreaStepXBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStepXBuffer, TEXTAREASTEPX_SIZE);
		textAreaStepX.invalidate();
	}
}



void ScanSetupView::StartYClicked()
{

	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();


	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();




	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
	boxWithBorderStartY.invalidate();

	yClickedOpen();

	StartXmod=0;
	EndXmod=0;
	StepXmod=0;
	StartYmod=1;
	EndYmod=0;
	StepYmod=0;
	StartZmod=0;
	EndZmod=0;
	StepZmod=0;
	if(textAreaStartYBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStartYBuffer, TEXTAREASTARTY_SIZE);
		textAreaStartY.invalidate();
	}

}

void ScanSetupView::EndYClicked()
{

	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();

	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();



	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
	boxWithBorderEndY.invalidate();

	yClickedOpen();

	StartXmod=0;
	EndXmod=0;
	StepXmod=0;
	StartYmod=0;
	EndYmod=1;
	StepYmod=0;
	StartZmod=0;
	EndZmod=0;
	StepZmod=0;
	if(textAreaEndYBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaEndYBuffer, TEXTAREAENDY_SIZE);
		textAreaEndY.invalidate();
	}
}

void ScanSetupView::StepYClicked()
{

	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();



	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(false);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
	boxWithBorderStepY.invalidate();

	upButton.setPosition(330,300,100, 100);
	upButton.invalidate();
	downButton.setPosition(434,300,100, 100);
	downButton.invalidate();

	upButton.setVisible(true);
	upButton.invalidate();
	downButton.setVisible(true);
	downButton.invalidate();

	yClickedOpen();

	StartXmod=0;
	EndXmod=0;
	StepXmod=0;
	StartYmod=0;
	EndYmod=0;
	StepYmod=1;
	StartZmod=0;
	EndZmod=0;
	StepZmod=0;
	if(textAreaStepYBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStepYBuffer, TEXTAREASTEPY_SIZE);
		textAreaStepY.invalidate();
	}
}

void ScanSetupView::StartZClicked()
{
	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();




	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	boxWithBorderStartZ.invalidate();

	zClickedOpen();

	StartXmod=0;
	EndXmod=0;
	StepXmod=0;
	StartYmod=0;
	EndYmod=0;
	StepYmod=0;
	StartZmod=1;
	EndZmod=0;
	StepZmod=0;
	if(textAreaStartZBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStartZBuffer, TEXTAREASTARTZ_SIZE);
		textAreaStartZ.invalidate();
	}
}

void ScanSetupView::EndZClicked()
{
	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();





	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	boxWithBorderEndZ.invalidate();
	zClickedOpen();

	StartXmod=0;
	EndXmod=0;
	StepXmod=0;
	StartYmod=0;
	EndYmod=0;
	StepYmod=0;
	StartZmod=0;
	EndZmod=1;
	StepZmod=0;
	if(textAreaStepZBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaEndZBuffer, TEXTAREAENDZ_SIZE);
		textAreaEndZ.invalidate();
	}
}

void ScanSetupView::StepZClicked()
{
	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();



	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(false);  //show keyboard
	keyboard.invalidate();


	upButton.setPosition(330,300,100, 100);
	upButton.invalidate();
	downButton.setPosition(434,300,100, 100);
	downButton.invalidate();

	upButton.setVisible(true);
	upButton.invalidate();
	downButton.setVisible(true);
	downButton.invalidate();



	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
	boxWithBorderStepZ.invalidate();
	zClickedOpen();

	StartXmod=0;
	EndXmod=0;
	StepXmod=0;
	StartYmod=0;
	EndYmod=0;
	StepYmod=0;
	StartZmod=0;
	EndZmod=0;
	StepZmod=1;
	if(textAreaStepZBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStepZBuffer, TEXTAREASTEPZ_SIZE);
		textAreaStepZ.invalidate();
	}
}

void ScanSetupView::setKeyboardEnt(uint8_t keyboardEnt)
{


	//   Send_Button.setVisible(true);   //hide Exit button
	//   Send_Button.invalidate();

	if (StartXmod==1)
	{
		Unicode::strncpy(textAreaStartXBuffer, keyboard.getBuffer(), TEXTAREASTARTX_SIZE);
		textAreaStartX.invalidate();
		boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStartX.invalidate();
		//    xClickedClosed();
	}
	if (EndXmod==1)
	{
		Unicode::strncpy(textAreaEndXBuffer, keyboard.getBuffer(), TEXTAREAENDX_SIZE);
		textAreaEndX.invalidate();
		boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderEndX.invalidate();

		//   xClickedClosed();
	}
	if (StepXmod==1)
	{
		Unicode::strncpy(textAreaStepXBuffer, keyboard.getBuffer(), TEXTAREASTEPX_SIZE);
		textAreaStepX.invalidate();
		boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStepX.invalidate();

		//    xClickedClosed();
	}

	if (StartYmod==1)
	{
		Unicode::strncpy(textAreaStartYBuffer, keyboard.getBuffer(), TEXTAREASTARTY_SIZE);
		textAreaStartY.invalidate();
		boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStartY.invalidate();

		//   yClickedClosed();
	}
	if (EndYmod==1)
	{
		Unicode::strncpy(textAreaEndYBuffer, keyboard.getBuffer(), TEXTAREAENDY_SIZE);
		textAreaEndY.invalidate();
		boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderEndY.invalidate();

		//    yClickedClosed();
	}
	if (StepYmod==1)
	{
		Unicode::strncpy(textAreaStepYBuffer, keyboard.getBuffer(), TEXTAREASTEPY_SIZE);
		textAreaStepY.invalidate();
		boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStepY.invalidate();

		//   yClickedClosed();
	}
	if (StartZmod==1)
	{
		Unicode::strncpy(textAreaStartZBuffer, keyboard.getBuffer(), TEXTAREASTARTZ_SIZE);
		textAreaStartZ.invalidate();
		boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStartZ.invalidate();

	}
	if (EndZmod==1)
	{
		Unicode::strncpy(textAreaEndZBuffer, keyboard.getBuffer(), TEXTAREAENDZ_SIZE);
		textAreaEndZ.invalidate();
		boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderEndZ.invalidate();
	}
	if (StepZmod==1)
	{
		Unicode::strncpy(textAreaStepZBuffer, keyboard.getBuffer(), TEXTAREASTEPZ_SIZE);
		textAreaStepZ.invalidate();
		boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStepZ.invalidate();
	}

	if(settingsindx==1)
	{
//		if(Unicode::strlen(settingsBuf) > 0)
//	    {
    		Unicode::strncpy(settingsTempBuffer, keyboard.getBuffer(), SETTINGSTEMP_SIZE); //This works
    		settingsTemp.invalidate();
    		GridvalueCalc(9);
//	    }
	}

	if(settingsindx==2)
	{
//		if(Unicode::strlen(settingsBuf) > 0)
//	    {
    		Unicode::strncpy(settingsTempBuffer, keyboard.getBuffer(), SETTINGSTEMP_SIZE); //This works
    		settingsTemp.invalidate();
    		GridvalueCalc(10);
//	    }
	}


	//Once data is copied into text buffers, clear keyboard buffer

	keyboard.clearBuffer();


}

void ScanSetupView::DoneSettings()
{
	keyboard.setVisible(false);  //hide keyboard
	keyboard.invalidate();
	DoneButton.setVisible(false);
	DoneButton.invalidate();
	directionButton.setVisible(true);
	directionButton.invalidate();

	if (StartXmod==1)
	{
		xClickedClosed();

	}
	if (EndXmod==1)
	{
		xClickedClosed();
	}
	if (StepXmod==1)
	{
		xClickedClosed();
	}

	if (StartYmod==1)
	{
		yClickedClosed();
	}
	if (EndYmod==1)
	{
		yClickedClosed();
	}
	if (StepYmod==1)
	{
		yClickedClosed();

	}
	if (StartZmod==1)
	{
		zClickedClosed();
	}
	if (EndZmod==1)
	{
		zClickedClosed();
	}
	if (StepZmod==1)
	{
		zClickedClosed();
	}

}




void ScanSetupView::xClickedOpen()
{
	directionButton.setVisible(false);
	directionButton.invalidate();


	flexButtonStartY.setVisible(false);
	flexButtonStartY.invalidate();
	textAreaStartY.setVisible(false);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setVisible(false);
	boxWithBorderStartY.invalidate();

	flexButtonEndY.setVisible(false);
	flexButtonEndY.invalidate();
	textAreaEndY.setVisible(false);
	textAreaEndY.invalidate();
	boxWithBorderEndY.setVisible(false);
	boxWithBorderEndY.invalidate();

	flexButtonStepY.setVisible(false);
	flexButtonStepY.invalidate();
	textAreaStepY.setVisible(false);
	textAreaStepY.invalidate();
	boxWithBorderStepY.setVisible(false);
	boxWithBorderStepY.invalidate();

	flexButtonStartZ.setVisible(false);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setVisible(false);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setVisible(false);
	boxWithBorderStartZ.invalidate();

	flexButtonEndZ.setVisible(false);
	flexButtonEndZ.invalidate();
	textAreaEndZ.setVisible(false);
	textAreaEndZ.invalidate();
	boxWithBorderEndZ.setVisible(false);
	boxWithBorderEndZ.invalidate();

	flexButtonStepZ.setVisible(false);
	flexButtonStepZ.invalidate();
	textAreaStepZ.setVisible(false);
	textAreaStepZ.invalidate();
	boxWithBorderStepZ.setVisible(false);
	boxWithBorderStepZ.invalidate();

	textAreaY_ID.setVisible(false);
	textAreaY_ID.invalidate();

	textAreaZ_ID.setVisible(false);
	textAreaZ_ID.invalidate();


	textArea3.setVisible(false);
	textArea3.invalidate();

	textArea5.setVisible(false);
	textArea5.invalidate();

	image1.setVisible(false);
	image1.invalidate();

	ConfirmButton.setVisible(false);
	ConfirmButton.invalidate();

}

void ScanSetupView::xClickedClosed()
{
	flexButtonStartY.setVisible(true);
	flexButtonStartY.invalidate();
	textAreaStartY.setVisible(true);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setVisible(true);
	boxWithBorderStartY.invalidate();

	flexButtonEndY.setVisible(true);
	flexButtonEndY.invalidate();
	textAreaEndY.setVisible(true);
	textAreaEndY.invalidate();
	boxWithBorderEndY.setVisible(true);
	boxWithBorderEndY.invalidate();

	flexButtonStepY.setVisible(true);
	flexButtonStepY.invalidate();
	textAreaStepY.setVisible(true);
	textAreaStepY.invalidate();
	boxWithBorderStepY.setVisible(true);
	boxWithBorderStepY.invalidate();

	flexButtonStartZ.setVisible(true);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setVisible(true);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setVisible(true);
	boxWithBorderStartZ.invalidate();

	flexButtonEndZ.setVisible(true);
	flexButtonEndZ.invalidate();
	textAreaEndZ.setVisible(true);
	textAreaEndZ.invalidate();
	boxWithBorderEndZ.setVisible(true);
	boxWithBorderEndZ.invalidate();

	flexButtonStepZ.setVisible(true);
	flexButtonStepZ.invalidate();
	textAreaStepZ.setVisible(true);
	textAreaStepZ.invalidate();
	boxWithBorderStepZ.setVisible(true);
	boxWithBorderStepZ.invalidate();

	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();

	upButton.setPosition(0,104,100,100);
	upButton.invalidate();
	downButton.setPosition(110,104,100,100);
	downButton.invalidate();


	textAreaY_ID.setVisible(true);
	textAreaY_ID.invalidate();

	textAreaZ_ID.setVisible(true);
	textAreaZ_ID.invalidate();

	textArea3.setVisible(true);
	textArea3.invalidate();

	textArea5.setVisible(true);
	textArea5.invalidate();

	image1.setVisible(true);
	image1.invalidate();

	ConfirmButton.setVisible(true);
	ConfirmButton.invalidate();


	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderEndX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndX.invalidate();
	boxWithBorderStepX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepX.invalidate();



}

void ScanSetupView::yClickedOpen()
{

	directionButton.setVisible(false);
	directionButton.invalidate();


	flexButtonStartX.setVisible(false);
	flexButtonStartX.invalidate();
	textAreaStartX.setVisible(false);
	textAreaStartX.invalidate();
	boxWithBorderStartX.setVisible(false);
	boxWithBorderStartX.invalidate();

	flexButtonEndX.setVisible(false);
	flexButtonEndX.invalidate();
	textAreaEndX.setVisible(false);
	textAreaEndX.invalidate();
	boxWithBorderEndX.setVisible(false);
	boxWithBorderEndX.invalidate();

	flexButtonStepX.setVisible(false);
	flexButtonStepX.invalidate();
	textAreaStepX.setVisible(false);
	textAreaStepX.invalidate();
	boxWithBorderStepX.setVisible(false);
	boxWithBorderStepX.invalidate();

	flexButtonStartZ.setVisible(false);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setVisible(false);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setVisible(false);
	boxWithBorderStartZ.invalidate();

	flexButtonEndZ.setVisible(false);
	flexButtonEndZ.invalidate();
	textAreaEndZ.setVisible(false);
	textAreaEndZ.invalidate();
	boxWithBorderEndZ.setVisible(false);
	boxWithBorderEndZ.invalidate();

	flexButtonStepZ.setVisible(false);
	flexButtonStepZ.invalidate();
	textAreaStepZ.setVisible(false);
	textAreaStepZ.invalidate();
	boxWithBorderStepZ.setVisible(false);
	boxWithBorderStepZ.invalidate();

	textAreaY_ID.setVisible(false);
	textAreaY_ID.invalidate();

	textAreaZ_ID.setVisible(false);
	textAreaZ_ID.invalidate();

	textAreaX_ID.setVisible(false);
	textAreaX_ID.invalidate();

	textArea3.setVisible(false);
	textArea3.invalidate();

	textArea5.setVisible(false);
	textArea5.invalidate();

	image1.setVisible(false);
	image1.invalidate();

	flexButtonStartY.setPosition(152, 194, 150, 50);
	flexButtonStartY.invalidate();
	textAreaStartY.setPosition(158, 194, 144, 48);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setPosition(152, 194, 150, 50);
	boxWithBorderStartY.invalidate();

	flexButtonEndY.setPosition(152, 264, 150, 50);
	flexButtonEndY.invalidate();
	textAreaEndY.setPosition(158, 264, 144, 48);
	textAreaEndY.invalidate();
	boxWithBorderEndY.setPosition(152, 264, 150, 50);
	boxWithBorderEndY.invalidate();

	flexButtonStepY.setPosition(152, 334, 150, 50);
	flexButtonStepY.invalidate();
	textAreaStepY.setPosition(158, 334, 144, 48);
	textAreaStepY.invalidate();
	boxWithBorderStepY.setPosition(152, 334, 150, 50);
	boxWithBorderStepY.invalidate();

	textAreaY_ID.setPosition(174, 142, 118, 36);
	textAreaY_ID.invalidate();

	box1.invalidate();

	ConfirmButton.setVisible(false);
	ConfirmButton.invalidate();
}

void ScanSetupView::yClickedClosed()
{
	flexButtonStartX.setVisible(true);
	flexButtonStartX.invalidate();
	textAreaStartX.setVisible(true);
	textAreaStartX.invalidate();
	boxWithBorderStartX.setVisible(true);
	boxWithBorderStartX.invalidate();

	flexButtonEndX.setVisible(true);
	flexButtonEndX.invalidate();
	textAreaEndX.setVisible(true);
	textAreaEndX.invalidate();
	boxWithBorderEndX.setVisible(true);
	boxWithBorderEndX.invalidate();

	flexButtonStepX.setVisible(true);
	flexButtonStepX.invalidate();
	textAreaStepX.setVisible(true);
	textAreaStepX.invalidate();
	boxWithBorderStepX.setVisible(true);
	boxWithBorderStepX.invalidate();

	flexButtonStartZ.setVisible(true);
		flexButtonStartZ.invalidate();
		textAreaStartZ.setVisible(true);
		textAreaStartZ.invalidate();
		boxWithBorderStartZ.setVisible(true);
		boxWithBorderStartZ.invalidate();

		flexButtonEndZ.setVisible(true);
		flexButtonEndZ.invalidate();
		textAreaEndZ.setVisible(true);
		textAreaEndZ.invalidate();
		boxWithBorderEndZ.setVisible(true);
		boxWithBorderEndZ.invalidate();

		flexButtonStepZ.setVisible(true);
		flexButtonStepZ.invalidate();
		textAreaStepZ.setVisible(true);
		textAreaStepZ.invalidate();
		boxWithBorderStepZ.setVisible(true);
		boxWithBorderStepZ.invalidate();


	upButton.setPosition(0,104,100,100);
	upButton.invalidate();
	downButton.setPosition(110,104,100,100);
	downButton.invalidate();

	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();

	textAreaX_ID.setVisible(true);
	textAreaX_ID.invalidate();

	textArea3.setVisible(true);
	textArea3.invalidate();

	textArea5.setVisible(true);
	textArea5.invalidate();

	image1.setVisible(true);
	image1.invalidate();

	flexButtonStartY.setPosition(331, 194, 150, 50);
	flexButtonStartY.invalidate();
	textAreaStartY.setPosition(337, 194, 144, 48);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setPosition(331, 194, 150, 50);
	boxWithBorderStartY.invalidate();

	flexButtonEndY.setPosition(331, 264, 150, 50);
	flexButtonEndY.invalidate();
	textAreaEndY.setPosition(337, 264, 144, 48);
	textAreaEndY.invalidate();
	boxWithBorderEndY.setPosition(331, 264, 150, 50);
	boxWithBorderEndY.invalidate();

	flexButtonStepY.setPosition(331, 334, 150, 50);
	flexButtonStepY.invalidate();
	textAreaStepY.setPosition(337, 334, 144, 48);
	textAreaStepY.invalidate();
	boxWithBorderStepY.setPosition(331, 334, 150, 50);
	boxWithBorderStepY.invalidate();

	textAreaY_ID.setPosition(354, 142, 118, 36);
	textAreaY_ID.invalidate();

	box1.invalidate();

	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderEndY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndY.invalidate();
	boxWithBorderStepY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepY.invalidate();

	ConfirmButton.setVisible(true);
	ConfirmButton.invalidate();

	textAreaY_ID.setVisible(true);
		textAreaY_ID.invalidate();

		textAreaZ_ID.setVisible(true);
		textAreaZ_ID.invalidate();

}

void ScanSetupView::zClickedOpen()
{

	ConfirmButton.setVisible(false);
	ConfirmButton.invalidate();

	directionButton.setVisible(false);
	directionButton.invalidate();


	flexButtonStartX.setVisible(false);
	flexButtonStartX.invalidate();
	textAreaStartX.setVisible(false);
	textAreaStartX.invalidate();
	boxWithBorderStartX.setVisible(false);
	boxWithBorderStartX.invalidate();

	flexButtonEndX.setVisible(false);
	flexButtonEndX.invalidate();
	textAreaEndX.setVisible(false);
	textAreaEndX.invalidate();
	boxWithBorderEndX.setVisible(false);
	boxWithBorderEndX.invalidate();

	flexButtonStepX.setVisible(false);
	flexButtonStepX.invalidate();
	textAreaStepX.setVisible(false);
	textAreaStepX.invalidate();
	boxWithBorderStepX.setVisible(false);
	boxWithBorderStepX.invalidate();

	flexButtonStartY.setVisible(false);
	flexButtonStartY.invalidate();
	textAreaStartY.setVisible(false);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setVisible(false);
	boxWithBorderStartY.invalidate();

	flexButtonEndY.setVisible(false);
	flexButtonEndY.invalidate();
	textAreaEndY.setVisible(false);
	textAreaEndY.invalidate();
	boxWithBorderEndY.setVisible(false);
	boxWithBorderEndY.invalidate();

	flexButtonStepY.setVisible(false);
	flexButtonStepY.invalidate();
	textAreaStepY.setVisible(false);
	textAreaStepY.invalidate();
	boxWithBorderStepY.setVisible(false);
	boxWithBorderStepY.invalidate();



	textAreaX_ID.setVisible(false);
	textAreaX_ID.invalidate();

	textAreaY_ID.setVisible(false);
	textAreaY_ID.invalidate();

	textArea3.setVisible(false);
	textArea3.invalidate();

	textArea5.setVisible(false);
	textArea5.invalidate();

	image1.setVisible(false);
	image1.invalidate();

	flexButtonStartZ.setPosition(152, 194, 150, 50);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setPosition(158, 194, 144, 48);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setPosition(152, 194, 150, 50);
	boxWithBorderStartZ.invalidate();

	flexButtonEndZ.setPosition(152, 264, 150, 50);
	flexButtonEndZ.invalidate();
	textAreaEndZ.setPosition(158, 264, 144, 48);
	textAreaEndZ.invalidate();
	boxWithBorderEndZ.setPosition(152, 264, 150, 50);
	boxWithBorderEndZ.invalidate();

	flexButtonStepZ.setPosition(152, 334, 150, 50);
	flexButtonStepZ.invalidate();
	textAreaStepZ.setPosition(158, 334, 144, 48);
	textAreaStepZ.invalidate();
	boxWithBorderStepZ.setPosition(152, 334, 150, 50);
	boxWithBorderStepZ.invalidate();

	textAreaZ_ID.setPosition(174, 143, 118, 36);
	textAreaZ_ID.invalidate();

	box1.invalidate();
}

void ScanSetupView::zClickedClosed()
{

	ConfirmButton.setVisible(true);
	ConfirmButton.invalidate();

	flexButtonStartX.setVisible(true);
	flexButtonStartX.invalidate();
	textAreaStartX.setVisible(true);
	textAreaStartX.invalidate();
	boxWithBorderStartX.setVisible(true);
	boxWithBorderStartX.invalidate();

	flexButtonEndX.setVisible(true);
	flexButtonEndX.invalidate();
	textAreaEndX.setVisible(true);
	textAreaEndX.invalidate();
	boxWithBorderEndX.setVisible(true);
	boxWithBorderEndX.invalidate();

	flexButtonStepX.setVisible(true);
	flexButtonStepX.invalidate();
	textAreaStepX.setVisible(true);
	textAreaStepX.invalidate();
	boxWithBorderStepX.setVisible(true);
	boxWithBorderStepX.invalidate();

	flexButtonStartY.setVisible(true);
	flexButtonStartY.invalidate();
	textAreaStartY.setVisible(true);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setVisible(true);
	boxWithBorderStartY.invalidate();

	flexButtonEndY.setVisible(true);
	flexButtonEndY.invalidate();
	textAreaEndY.setVisible(true);
	textAreaEndY.invalidate();
	boxWithBorderEndY.setVisible(true);
	boxWithBorderEndY.invalidate();

	flexButtonStepY.setVisible(true);
	flexButtonStepY.invalidate();
	textAreaStepY.setVisible(true);
	textAreaStepY.invalidate();
	boxWithBorderStepY.setVisible(true);
	boxWithBorderStepY.invalidate();

	upButton.setPosition(0,104,100,100);
	upButton.invalidate();
	downButton.setPosition(110,104,100,100);
	downButton.invalidate();

	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();

	textAreaX_ID.setVisible(true);
	textAreaX_ID.invalidate();

	textAreaY_ID.setVisible(true);
	textAreaY_ID.invalidate();

	textArea3.setVisible(true);
	textArea3.invalidate();

	textArea5.setVisible(true);
	textArea5.invalidate();

	image1.setVisible(true);
	image1.invalidate();

	flexButtonStartZ.setPosition(517, 194, 150, 50);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setPosition(523, 194, 144, 48);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setPosition(517, 194, 150, 50);
	boxWithBorderStartZ.invalidate();

	flexButtonEndZ.setPosition(517, 264, 150, 50);
	flexButtonEndZ.invalidate();
	textAreaEndZ.setPosition(523, 264, 144, 48);
	textAreaEndZ.invalidate();
	boxWithBorderEndZ.setPosition(517, 264, 150, 50);
	boxWithBorderEndZ.invalidate();

	flexButtonStepZ.setPosition(517, 334, 150, 50);
	flexButtonStepZ.invalidate();
	textAreaStepZ.setPosition(523, 334, 144, 48);
	textAreaStepZ.invalidate();
	boxWithBorderStepZ.setPosition(517, 334, 150, 50);
	boxWithBorderStepZ.invalidate();

	textAreaZ_ID.setPosition(537, 143, 118, 36);
	textAreaZ_ID.invalidate();

	box1.invalidate();

	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();
}


void ScanSetupView::confirmClicked()
{



	for(int x=0; x<9; x++)
	{
		GridvalueCalc(x);
		if(x==8)
		{
			presenter->SendGridValues(gridVal);
			StartX=gridVal[0];
			EndX=gridVal[1];
			StepX=gridVal[2];
			StartY=gridVal[3];
			EndY=gridVal[4];
			StepY=gridVal[5];
			StartZ=gridVal[6];
			EndZ=gridVal[7];
			StepZ=gridVal[8];
		}

	}

    application().gotoTwoDScanScreenNoTransition(); // Call your screen transition
}

void ScanSetupView::GridvalueCalc(int Index)
{
	int i=0;
	decPoint=0;
	incDecPoint=0;
	negFlag=0;
	len=0;
	tempValue=0;
	tempbuf[7]={0};

	switch(Index)
	{

	case(0): //Start X
								do
								{
									tempbuf[i]=(int) textAreaStartXBuffer[i]; //copies Buffer and converts to int
									i++;
								}
								while (textAreaStartXBuffer[i]!=0);


	break;

	case(1): //End x
									do
									{
										tempbuf[i]=(int) textAreaEndXBuffer[i];
										i++;
									}
									while (textAreaEndXBuffer[i]!=0);


	break;

	case(2): //Step x

									do
									{
										tempbuf[i]=(int) textAreaStepXBuffer[i];
										i++;
									}
									while (textAreaStepXBuffer[i]!=0);



	break;
	case(3): //Start y
									do
									{
										tempbuf[i]=(int) textAreaStartYBuffer[i];
										i++;
									}
									while (textAreaStartYBuffer[i]!=0);


	break;

	case(4): //End y
									do
									{
										tempbuf[i]=(int) textAreaEndYBuffer[i];
										i++;
									}
									while (textAreaEndYBuffer[i]!=0);


	break;

	case(5): //Step y

									do
									{
										tempbuf[i]=(int) textAreaStepYBuffer[i];
										i++;
									}
									while (textAreaStepYBuffer[i]!=0);
	break;

	case(6): //Start z
										do
										{
											tempbuf[i]=(int) textAreaStartZBuffer[i];
											i++;
										}
										while (textAreaStartZBuffer[i]!=0);


	break;

	case(7): //End z
										do
										{
											tempbuf[i]=(int) textAreaEndZBuffer[i];
											i++;
										}
										while (textAreaEndZBuffer[i]!=0);


	break;

	case(8): //Step z

										do
										{
											tempbuf[i]=(int) textAreaStepZBuffer[i];
											i++;
										}
										while (textAreaStepZBuffer[i]!=0);
	break;

	case(9): //Coil

										do
										{
											tempbuf[i]=(int) settingsTempBuffer[i];
											i++;
										}
										while (settingsTempBuffer[i]!=0);
	break;

	case(10): //Bias

										do
										{
											tempbuf[i]=(int) settingsTempBuffer[i];
											i++;
										}
										while (settingsTempBuffer[i]!=0);
	break;





	}


	for(int x=0; x<i; x++)
	{
		if(tempbuf[x]!=46)// Determines it there is a decimal point
		{
			if(tempbuf[x]==0)
			{
				tempbuf[x-incDecPoint]=0; //sets first point to 0 if left blank
			}
			else
			{
				tempbuf[x-incDecPoint]=(tempbuf[x]-48);
			}
		}
		else
		{
			decPoint=x;
			incDecPoint=1;
		}
	}
	negFlag=0;
	if(tempbuf[0]==-3)
	{
		negFlag=1;
	}

	for(int x=negFlag; x<i-incDecPoint; x++) //flattens array to an int
	{
		tempValue=tempValue*10 + tempbuf[x];
		len=x;
	}

	if (incDecPoint==1)
	{

		if (negFlag==1)tempValue=-tempValue/(pow(10,(len-(decPoint-1)))); // determine negative value to send
		if (negFlag==0)tempValue=tempValue/(pow(10,len-decPoint+1));		// determine negative value to send
	}
	else
	{
		if (negFlag==1)tempValue=-tempValue; // determine negative value to send
		if (negFlag==0)tempValue=tempValue;		// determine negative value to send
	}


	if (Index<9) gridVal[Index]=tempValue;

	if (Index>8) switch(settingsindx)

											{
											case 1:
													{
														if (tempValue<=coilMax && tempValue>=0)
																//		    {
																//		    Unicode::strncpy(k)
														{
															coilValue=(int)tempValue;
															presenter->SendData(4,coilValue);
															Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
															coilSet.invalidate();
															settingsindx=0;
														}
											break;
													}

											case 2:
													{
														if (tempValue<=biasMax && tempValue>=0 && keyboard.getBuffer()[0]>0)
														{
															biasValue=(int)tempValue;
															presenter->SendData(5,biasValue);
															Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
															biasSet.invalidate();
															settingsindx=0;
														}

											break;
													}
											}


	//	presenter->SendGridValues(gridVal);

}

void ScanSetupView::updateSettings()
{

	Status.setPosition(248, 94, 46, 18);
	Status.invalidate();
	EMB.setPosition(301, 94, 33, 18);
	EMB.invalidate();
	Slash.setPosition(334, 94, 33, 18);
	Slash.invalidate();
	MOT.setPosition(340, 94, 34, 18);
	MOT.invalidate();




	directionButton.setVisible(false);
	directionButton.invalidate();

	settingsImage.setVisible(false);
	settingsImage.invalidate();
	settingsClicked.setVisible(false);
	settingsClicked.invalidate();
	box1.setVisible(false);
	box1.invalidate();


	coilSet.setVisible(true);
	coilSet.invalidate();
	biasSet.setVisible(true);
	biasSet.invalidate();
	PGASet.setVisible(true);
	PGASet.invalidate();
	coilSetup.setVisible(true);
	coilSetup.invalidate();
	biasSetup.setVisible(true);
	biasSetup.invalidate();
	PGASetup.setVisible(true);
	PGASetup.invalidate();
	averageSetup.setVisible(true);
	averageSetup.invalidate();
	doneSetup.setVisible(true);
	doneSetup.invalidate();


	coilSet.setPosition(108, 9, 303, 30);
	coilSet.setVisible(true);
	coilSet.invalidate();
	biasSet.setPosition(108, 87, 303, 30);
	biasSet.setVisible(true);
	biasSet.invalidate();
	PGASet.setPosition(108, 165, 303, 30);
	biasSet.setVisible(true);
	PGASet.invalidate();
	averageSet.setVisible(true);
	averageSet.invalidate();
	averageSet.setPosition(150, 248, 303, 30);
	averageSet.invalidate();


	flexButtonStartX.setVisible(false);
	flexButtonStartX.invalidate();
	textAreaStartX.setVisible(false);
	textAreaStartX.invalidate();
	boxWithBorderStartX.setVisible(false);
	boxWithBorderStartX.invalidate();

	flexButtonEndX.setVisible(false);
	flexButtonEndX.invalidate();
	textAreaEndX.setVisible(false);
	textAreaEndX.invalidate();
	boxWithBorderEndX.setVisible(false);
	boxWithBorderEndX.invalidate();

	flexButtonStepX.setVisible(false);
	flexButtonStepX.invalidate();
	textAreaStepX.setVisible(false);
	textAreaStepX.invalidate();
	boxWithBorderStepX.setVisible(false);
	boxWithBorderStepX.invalidate();

	flexButtonStartY.setVisible(false);
	flexButtonStartY.invalidate();
	textAreaStartY.setVisible(false);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setVisible(false);
	boxWithBorderStartY.invalidate();

	flexButtonEndY.setVisible(false);
	flexButtonEndY.invalidate();
	textAreaEndY.setVisible(false);
	textAreaEndY.invalidate();
	boxWithBorderEndY.setVisible(false);
	boxWithBorderEndY.invalidate();

	flexButtonStepY.setVisible(false);
	flexButtonStepY.invalidate();
	textAreaStepY.setVisible(false);
	textAreaStepY.invalidate();
	boxWithBorderStepY.setVisible(false);
	boxWithBorderStepY.invalidate();

	flexButtonStartZ.setVisible(false);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setVisible(false);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setVisible(false);
	boxWithBorderStartZ.invalidate();

	flexButtonEndZ.setVisible(false);
	flexButtonEndZ.invalidate();
	textAreaEndZ.setVisible(false);
	textAreaEndZ.invalidate();
	boxWithBorderEndZ.setVisible(false);
	boxWithBorderEndZ.invalidate();

	flexButtonStepZ.setVisible(false);
	flexButtonStepZ.invalidate();
	textAreaStepZ.setVisible(false);
	textAreaStepZ.invalidate();
	boxWithBorderStepZ.setVisible(false);
	boxWithBorderStepZ.invalidate();

	textAreaX_ID.setVisible(false);
	textAreaX_ID.invalidate();

	textAreaY_ID.setVisible(false);
	textAreaY_ID.invalidate();

	textAreaZ_ID.setVisible(false);
	textAreaZ_ID.invalidate();

	textAreaStartTitle.setVisible(false);
	textAreaStartTitle.invalidate();

	textAreaEndTitle.setVisible(false);
	textAreaStartTitle.invalidate();

	textAreaStepTitle.setVisible(false);
	textAreaStartTitle.invalidate();

	textArea3.setVisible(false);
	textArea3.invalidate();

	textArea5.setVisible(true);
	textArea5.invalidate();

	image1.setVisible(true);
	image1.invalidate();

	box1.invalidate();

	AdditonalSettings.setVisible(true);
	AdditonalSettings.invalidate();

	ConfirmButton.setVisible(false);
	ConfirmButton.invalidate();

	dynamicGraph1.setVisible(true);
	dynamicGraph1.invalidate();

}

void ScanSetupView::doneConfigSettings()
{

	Status.setPosition(8, 110, 46, 18);
	Status.invalidate();
	EMB.setPosition(61, 110, 33, 18);
	EMB.invalidate();
	Slash.setPosition(94, 110, 33, 18);
	Slash.invalidate();
	MOT.setPosition(100, 110, 34, 18);
	MOT.invalidate();



	directionButton.setVisible(true);
	directionButton.invalidate();
	dynamicGraph1.setVisible(false);
	dynamicGraph1.invalidate();

	coilSetup.setVisible(true);
	coilSetup.invalidate();
	biasSetup.setVisible(true);
	biasSetup.invalidate();
	PGASetup.setVisible(true);
	PGASetup.invalidate();
	coilSetup.setXY(0, 0);
	coilSetup.invalidate();
	biasSetup.setXY(0, 80);
	biasSetup.invalidate();
	PGASetup.setXY(0, 160);
	PGASetup.invalidate();
	off.setVisible(false);
	off.invalidate();

	coilSetup.setVisible(false);
	coilSetup.invalidate();
	biasSetup.setVisible(false);
	biasSetup.invalidate();
	PGASetup.setVisible(false);
	PGASetup.invalidate();
	averageSetup.setVisible(false);
	averageSetup.invalidate();
	doneSetup.setVisible(false);
	doneSetup.invalidate();



	keyboard.setVisible(false);  //show keyboard
	keyboard.invalidate();
	textArea5.setVisible(true);
	textArea5.invalidate();
	image1.setVisible(true);
	image1.invalidate();

	settingsImage.setVisible(true);
	settingsImage.invalidate();
	settingsClicked.setVisible(true);
	settingsClicked.invalidate();
	upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();
	coilSet.setVisible(true);
	coilSet.invalidate();
	coilSet.setPosition(108, 6, 303, 30);
	coilSet.invalidate();
	biasSet.setVisible(true);
	biasSet.invalidate();
	biasSet.setPosition(108, 36, 303, 30);
	biasSet.invalidate();
	PGASet.setVisible(true);
	PGASet.invalidate();
	PGASet.setPosition(108, 66, 303, 30);
	PGASet.invalidate();

	averageSet.setVisible(false);
	averageSet.invalidate();




	flexButtonStartX.setVisible(true);
	flexButtonStartX.invalidate();
	textAreaStartX.setVisible(true);
	textAreaStartX.invalidate();
	boxWithBorderStartX.setVisible(true);
	boxWithBorderStartX.invalidate();

	flexButtonEndX.setVisible(true);
	flexButtonEndX.invalidate();
	textAreaEndX.setVisible(true);
	textAreaEndX.invalidate();
	boxWithBorderEndX.setVisible(true);
	boxWithBorderEndX.invalidate();

	flexButtonStepX.setVisible(true);
	flexButtonStepX.invalidate();
	textAreaStepX.setVisible(true);
	textAreaStepX.invalidate();
	boxWithBorderStepX.setVisible(true);
	boxWithBorderStepX.invalidate();

	flexButtonStartY.setVisible(true);
	flexButtonStartY.invalidate();
	textAreaStartY.setVisible(true);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setVisible(true);
	boxWithBorderStartY.invalidate();

	flexButtonEndY.setVisible(true);
	flexButtonEndY.invalidate();
	textAreaEndY.setVisible(true);
	textAreaEndY.invalidate();
	boxWithBorderEndY.setVisible(true);
	boxWithBorderEndY.invalidate();

	flexButtonStepY.setVisible(true);
	flexButtonStepY.invalidate();
	textAreaStepY.setVisible(true);
	textAreaStepY.invalidate();
	boxWithBorderStepY.setVisible(true);
	boxWithBorderStepY.invalidate();

	flexButtonStartZ.setVisible(true);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setVisible(true);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setVisible(true);
	boxWithBorderStartZ.invalidate();

	flexButtonEndZ.setVisible(true);
	flexButtonEndZ.invalidate();
	textAreaEndZ.setVisible(true);
	textAreaEndZ.invalidate();
	boxWithBorderEndZ.setVisible(true);
	boxWithBorderEndZ.invalidate();

	flexButtonStepZ.setVisible(true);
	flexButtonStepZ.invalidate();
	textAreaStepZ.setVisible(true);
	textAreaStepZ.invalidate();
	boxWithBorderStepZ.setVisible(true);
	boxWithBorderStepZ.invalidate();

	textAreaX_ID.setVisible(true);
	textAreaX_ID.invalidate();

	textAreaY_ID.setVisible(true);
	textAreaY_ID.invalidate();

	textAreaZ_ID.setVisible(true);
	textAreaZ_ID.invalidate();

	textArea3.setVisible(true);
	textArea3.invalidate();

	textArea5.setVisible(true);
	textArea5.invalidate();

	image1.setVisible(true);
	image1.invalidate();

	flexButtonStartZ.setPosition(517, 194, 150, 50);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setPosition(523, 194, 144, 48);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setPosition(517, 194, 150, 50);
	boxWithBorderStartZ.invalidate();

	flexButtonEndZ.setPosition(517, 264, 150, 50);
	flexButtonEndZ.invalidate();
	textAreaEndZ.setPosition(523, 264, 144, 48);
	textAreaEndZ.invalidate();
	boxWithBorderEndZ.setPosition(517, 264, 150, 50);
	boxWithBorderEndZ.invalidate();

	flexButtonStepZ.setPosition(517, 334, 150, 50);
	flexButtonStepZ.invalidate();
	textAreaStepZ.setPosition(523, 334, 144, 48);
	textAreaStepZ.invalidate();
	boxWithBorderStepZ.setPosition(517, 334, 150, 50);
	boxWithBorderStepZ.invalidate();

	textAreaZ_ID.setPosition(537, 143, 118, 36);
	textAreaZ_ID.invalidate();

	box1.setVisible(true);
	box1.invalidate();

	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();
	boxWithBorderEndZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderEndZ.invalidate();
	boxWithBorderStepZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStepZ.invalidate();

	textAreaStartTitle.setVisible(true);
	textAreaStartTitle.invalidate();

	textAreaEndTitle.setVisible(true);
	textAreaStartTitle.invalidate();

	textAreaStepTitle.setVisible(true);
	textAreaStartTitle.invalidate();


		coilSetup.setVisible(true);
		coilSetup.invalidate();
		biasSetup.setVisible(true);
		biasSetup.invalidate();
		PGASetup.setVisible(true);
		PGASetup.invalidate();
		coilSetup.setXY(0, 0);
		coilSetup.invalidate();
		biasSetup.setXY(0, 80);
		biasSetup.invalidate();
		PGASetup.setXY(0, 160);
		PGASetup.invalidate();
		averageSetup.setXY(0, 240);
		averageSetup.invalidate();
		off.setVisible(false);
		off.invalidate();

		coilSetup.setVisible(false);
		coilSetup.invalidate();
		biasSetup.setVisible(false);
		biasSetup.invalidate();
		PGASetup.setVisible(false);
		PGASetup.invalidate();
		doneSetup.setVisible(false);
		doneSetup.invalidate();

		AdditonalSettings.setVisible(false);
		AdditonalSettings.invalidate();

		ConfirmButton.setVisible(true);
		ConfirmButton.invalidate();


//		//				getBuffer();
//
//
//
//
//						if(Unicode::strlen(settingsBuf) > 0)
//					    {
//				    		Unicode::strncpy(settingsTempBuffer, settingsBuf, SETTINGSTEMP_SIZE); //This works
//				    		settingsTemp.invalidate();
//				    		do
//							{
//								tempbuf[i]=(int) settingsTempBuffer[i]; //copies Buffer and converts to int
//								i++;
//							}
//							while (settingsTempBuffer[i]!=0);
//
//					    }
//
//
//						for(int x=0; x<i; x++)
//						{
//							if(tempbuf[x]!=46)// Determines it there is a decimal point
//							{
//								if(tempbuf[x]==0)
//								{
//									tempbuf[x-incDecPoint]=0; //sets first point to 0 if left blank
//								}
//									else
//									{
//										tempbuf[x-incDecPoint]=(tempbuf[x]-48);
//									}
//								}
//								else
//								{
//								decPoint=x;
//								incDecPoint=1;
//							}
//						}
//
//						negFlag=0;
//
//						if(tempbuf[0]==-3)
//						{
//							negFlag=1;
//						}
//
//
//						for(int x=negFlag; x<i-incDecPoint; x++) //flattens array to an int
//						{
//							tempValue=tempValue*10 + tempbuf[x];
//							len=x;
//						}
//
//						if (incDecPoint==1)
//						{
//							if (negFlag==1)tempValue=-tempValue/(pow(10,(len-(decPoint-1)))); // determine negative value to send
//							if (negFlag==0)tempValue=tempValue/(pow(10,len-decPoint+1));		// determine negative value to send
//						}
//						else
//						{
//							if (negFlag==1)tempValue=-tempValue; // determine negative value to send
//							if (negFlag==0)tempValue=tempValue;		// determine negative value to send
//						}
//
//
//						switch(settingsindx)
//											{
//											case 0:
//													{
//														if (tempValue<=coilMax && tempValue>=0 && keyboard.getBuffer()[0]>0)
//																//		    {
//																//		    Unicode::strncpy(k)
//														{
//															coilValue=(int)tempValue;
//													//		presenter->SendData(4,coilValue);
//															Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
//															coilSet.invalidate();
//														}
//											break;
//													}
//
//											case 1:
//													{
//														if (tempValue<=biasMax && tempValue>=0 && keyboard.getBuffer()[0]>0)
//														{
//															biasValue=(int)tempValue;
//												//			presenter->SendData(5,biasValue);
//															Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
//															biasSet.invalidate();
//														}
//
//											break;
//													}
//
//
//	//										case 2:
//	//												{
//	//													Gain=(int)tempValue;
//	//													if (Gain!=7) Gain++,presenter->SendData(2,Gain);
//	//													if(Gain==0) PGA_Gain_Value=1;
//	//													if(Gain==1) PGA_Gain_Value=2;
//	//													if(Gain==2) PGA_Gain_Value=5;
//	//													if(Gain==3) PGA_Gain_Value=10;
//	//													if(Gain==4) PGA_Gain_Value=20;
//	//													if(Gain==5) PGA_Gain_Value=50;
//	//													if(Gain==6) PGA_Gain_Value=100;
//	//													if(Gain==7) PGA_Gain_Value=200;
//	//													Unicode::snprintf(PGASetBuffer, PGASET_SIZE, "%d", PGA_Gain_Value);
//	//													PGASet.invalidate();
//	//												}
//	//										break;
//			//			}
//	}
//
//
//
//
//
//
//
//


}

void ScanSetupView::coilSettings()
{

	Status.setPosition(248, 16, 46, 18);
	Status.invalidate();
	EMB.setPosition(301, 16, 33, 18);
	EMB.invalidate();
	Slash.setPosition(334, 16, 33, 18);
	Slash.invalidate();
	MOT.setPosition(340, 16, 34, 18);
	MOT.invalidate();

	box1.setVisible(true);
	box1.invalidate();
	box1.setVisible(false);
	box1.invalidate();
	averageSet.setVisible(false);
	averageSet.invalidate();
	AdditonalSettings.setVisible(false);
	AdditonalSettings.invalidate();

	averageSetup.setVisible(false);
	averageSetup.invalidate();

	coilSetup.setVisible(true);
	coilSetup.invalidate();
	off.setVisible(true);
	off.invalidate();
	biasSetup.setVisible(false);
	biasSetup.invalidate();
	PGASetup.setVisible(false);
	PGASetup.invalidate();
	doneSetup.setXY(0, 430);
	AdditonalSettings.setVisible(false);
	AdditonalSettings.invalidate();
	dynamicGraph1.setVisible(false);
	dynamicGraph1.invalidate();

	settingsindx=1;
			keyboard.setVisible(true);  //show keyboard
		    keyboard.invalidate();
		    textArea5.setVisible(false);
		    textArea5.invalidate();
		    image1.setVisible(false);
		    image1.invalidate();

			upButton.setVisible(false);
			upButton.invalidate();
			downButton.setVisible(false);
			downButton.invalidate();
			coilSet.setPosition(108, 6, 303, 30);
			coilSet.invalidate();
			coilSet.setVisible(true);
			coilSet.invalidate();
			biasSet.setVisible(false);
			biasSet.invalidate();
			PGASet.setVisible(false);
			PGASet.invalidate();

			keyboard.clearBuffer();


			if(coilSetBuffer[0]>=0)
			{
				Unicode::strncpy(keyboard.getBuffer(), coilSetBuffer, COILSET_SIZE);
				coilSet.invalidate();
			}

}

void ScanSetupView::biasSettings()
{

	EMB.setPosition(301, 16, 33, 18);
	EMB.invalidate();
	Slash.setPosition(334, 16, 33, 18);
	Slash.invalidate();
	MOT.setPosition(340, 16, 34, 18);
	MOT.invalidate();
	Status.setPosition(248, 46, 46, 18);
	Status.invalidate();
	Status.setPosition(248, 16, 46, 18);
	Status.invalidate();

	averageSet.setVisible(false);
	averageSet.invalidate();
	AdditonalSettings.setVisible(false);
	AdditonalSettings.invalidate();

	averageSetup.setVisible(false);
	averageSetup.invalidate();


	coilSetup.setVisible(false);
	coilSetup.invalidate();
	biasSetup.setVisible(true);
	biasSetup.invalidate();
	PGASetup.setVisible(false);
	PGASetup.invalidate();
	biasSetup.setXY(0, 0);
	biasSetup.invalidate();
	off.setVisible(false);
	off.invalidate();
	AdditonalSettings.setVisible(false);
	AdditonalSettings.invalidate();
	dynamicGraph1.setVisible(false);
	dynamicGraph1.invalidate();

	settingsindx=2;
	keyboard.setVisible(true);  //show keyboard
    keyboard.invalidate();
    textArea5.setVisible(false);
    textArea5.invalidate();

    upButton.setVisible(false);
	upButton.invalidate();
	downButton.setVisible(false);
	downButton.invalidate();
	coilSet.setVisible(false);
	coilSet.invalidate();
	biasSet.setPosition(108, 6, 303, 30);
	biasSet.invalidate();
	biasSet.setVisible(true);
	biasSet.invalidate();
	PGASet.setVisible(false);
	PGASet.invalidate();

	keyboard.clearBuffer();


	if(biasSetBuffer[0]>=0)
	{
		Unicode::strncpy(keyboard.getBuffer(), biasSetBuffer, BIASSET_SIZE);
		biasSet.invalidate();
	}

	box1.setVisible(true);
	box1.invalidate();
	box1.setVisible(false);
	box1.invalidate();

}

void ScanSetupView::PGASettings()
{

	Status.setPosition(248, 16, 46, 18);
	Status.invalidate();
	EMB.setPosition(301, 16, 33, 18);
	EMB.invalidate();
	Slash.setPosition(334, 16, 33, 18);
	Slash.invalidate();
	MOT.setPosition(340, 16, 34, 18);
	MOT.invalidate();

	box1.setVisible(true);
	box1.invalidate();
	box1.setVisible(false);
	box1.invalidate();
	averageSet.setVisible(false);
	averageSet.invalidate();

	averageSetup.setVisible(false);
	averageSetup.invalidate();

	AdditonalSettings.setVisible(false);
	AdditonalSettings.invalidate();


	coilSetup.setVisible(false);
	coilSetup.invalidate();
	biasSetup.setVisible(false);
	biasSetup.invalidate();
	PGASetup.setVisible(true);
	PGASetup.invalidate();
	PGASetup.setXY(0, 0);
	PGASetup.invalidate();
	off.setVisible(false);
	off.invalidate();


	settingsindx=3;
				keyboard.setVisible(false);  //show keyboard
			    keyboard.invalidate();
			    textArea5.setVisible(false);
			    textArea5.invalidate();
			    image1.setVisible(false);
			    image1.invalidate();

			    upButton.setVisible(true);
				upButton.invalidate();
				downButton.setVisible(true);
				downButton.invalidate();
				coilSet.setVisible(false);
				coilSet.invalidate();
				biasSet.setVisible(false);
				biasSet.invalidate();
				PGASet.setPosition(108, 6, 303, 30);
				PGASet.invalidate();
				PGASet.setVisible(true);
				PGASet.invalidate();

}

void ScanSetupView::upButtonClicked()
{
	if(settingsindx==3)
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
		Unicode::snprintf(PGASetBuffer, PGASET_SIZE, "%d", PGA_Gain_Value);
		PGASet.invalidate();
	}
	if(settingsindx==4)

	{
		if(average!=10) average++,presenter->SendData(6,average);
		Unicode::snprintf(averageSetBuffer, AVERAGESET_SIZE, "%d", average);
		averageSet.invalidate();
	}

	if(StepXmod==1)
			{
				if (stepXCounter!=3) stepXCounter++;
				if(stepXCounter==0) StepX=0.0625;
				if(stepXCounter==1) StepX=0.125;
				if(stepXCounter==2) StepX=0.25;
				if(stepXCounter==3) StepX=0.50;

				Unicode::snprintfFloat(textAreaStepXBuffer, TEXTAREASTEPX_SIZE, "%.4f", StepX);
				textAreaStepX.invalidate();

			}

	if(StepYmod==1)
			{
				if (stepYCounter!=8) stepYCounter++;
				if (stepYCounter==0)StepY=0.0625;
			    if (stepYCounter==1)StepY=0.125;
			    if (stepYCounter==2)StepY=0.25;
			    if (stepYCounter==3)StepY=0.5;
			    if (stepYCounter==4)StepY=1.0;
			    if (stepYCounter==5)StepY=2.0;
			    if (stepYCounter==6)StepY=4.0;
			    if (stepYCounter==7)StepY=5.0;
			    if (stepYCounter==8)StepY=10.0;
			    if (stepYCounter==9)StepY=20.0;

				Unicode::snprintfFloat(textAreaStepYBuffer, TEXTAREASTEPY_SIZE, "%.4f", StepY);
				textAreaStepY.invalidate();

			}

}

void ScanSetupView::downButtonClicked()
{
	if(settingsindx==3)
	{
					if(Gain!=0) Gain--,presenter->SendData(2,Gain);;
					if(Gain==0) PGA_Gain_Value=1;
					if(Gain==1) PGA_Gain_Value=2;
					if(Gain==2) PGA_Gain_Value=5;
					if(Gain==3) PGA_Gain_Value=10;
					if(Gain==4) PGA_Gain_Value=20;
					if(Gain==5) PGA_Gain_Value=50;
					if(Gain==6) PGA_Gain_Value=100;
					if(Gain==7) PGA_Gain_Value=200;
					Unicode::snprintf(PGASetBuffer, PGASET_SIZE, "%d", PGA_Gain_Value);
					PGASet.invalidate();
	}

	if(settingsindx==4)

	{
		if(average!=2) average--,presenter->SendData(6,average);
		Unicode::snprintf(averageSetBuffer, AVERAGESET_SIZE, "%d", average);
		averageSet.invalidate();
	}

	if(StepXmod==1)
			{
				if (stepXCounter!=0) stepXCounter--;
				if(stepXCounter==0) StepX=0.0625;
				if(stepXCounter==1) StepX=0.125;
				if(stepXCounter==2) StepX=0.25;
				if(stepXCounter==3) StepX=0.50;


				Unicode::snprintfFloat(textAreaStepXBuffer, TEXTAREASTEPX_SIZE, "%.4f", StepX);
				textAreaStepX.invalidate();

			}


	if(StepYmod==1)
			{
				if (stepYCounter!=0) stepYCounter--;
				if (stepYCounter==0)StepY=0.0625;
			    if (stepYCounter==1)StepY=0.125;
			    if (stepYCounter==2)StepY=0.25;
			    if (stepYCounter==3)StepY=0.5;
			    if (stepYCounter==4)StepY=1.0;
			    if (stepYCounter==5)StepY=2.0;
			    if (stepYCounter==6)StepY=4.0;
			    if (stepYCounter==7)StepY=5.0;
			    if (stepYCounter==8)StepY=10.0;
			    if (stepYCounter==9)StepY=20.0;

				Unicode::snprintfFloat(textAreaStepYBuffer, TEXTAREASTEPY_SIZE, "%.4f", StepY);
				textAreaStepY.invalidate();

			}

}

void ScanSetupView::directionClicked()
{
	  if(directionButton.getState()==false)
	  {
		  direction=0;
		  presenter->Bidirectional(0);
	  }
	  if(directionButton.getState()==true)
	  {
		  direction=1;
		  presenter->Bidirectional(1);

	  }
}

void ScanSetupView::coilOff()
{

	if (off.getState()==true)
	{
		if (offSwitchcounter==0)
			{
			coilValueTemp=coilValue;
			coilValue=0;
			presenter->SendData(4,coilValue);
			Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
			coilSet.invalidate();
			}
	}

	if (off.getState()==false)
	{
		if (offSwitchcounter==0)
		{
			coilValue=coilValueTemp;
			presenter->SendData(4,coilValue);
			Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
			coilSet.invalidate();
		}

	}

	offSwitchcounter++;

	if(offSwitchcounter==2) offSwitchcounter=0;



}

void ScanSetupView::averageSettings()
{
		Status.setPosition(248, 16, 46, 18);
		Status.invalidate();
		EMB.setPosition(301, 16, 33, 18);
		EMB.invalidate();
		Slash.setPosition(334, 16, 33, 18);
		Slash.invalidate();
		MOT.setPosition(340, 16, 34, 18);
		MOT.invalidate();

		AdditonalSettings.setVisible(false);
		AdditonalSettings.invalidate();

		coilSetup.setVisible(false);
		coilSetup.invalidate();
		biasSetup.setVisible(false);
		biasSetup.invalidate();
		PGASetup.setVisible(false);
		PGASetup.invalidate();

		averageSetup.setVisible(true);
		averageSetup.invalidate();


		averageSetup.setXY(0, 0);
		averageSetup.invalidate();

		off.setVisible(false);
		off.invalidate();


		settingsindx=4;
		keyboard.setVisible(false);  //show keyboard
		keyboard.invalidate();
		textArea5.setVisible(false);
		textArea5.invalidate();
		image1.setVisible(false);
		image1.invalidate();

		upButton.setVisible(true);
		upButton.invalidate();
		downButton.setVisible(true);
		downButton.invalidate();
		coilSet.setVisible(false);
		coilSet.invalidate();
		biasSet.setVisible(false);
		biasSet.invalidate();
		PGASet.setVisible(false);
		PGASet.invalidate();

		averageSet.setVisible(true);
		averageSet.setPosition(150, 6, 303, 30);
		averageSet.invalidate();

		box1.setVisible(true);
		box1.invalidate();
		box1.setVisible(false);
		box1.invalidate();





}




void ScanSetupView::motorResetScanComplete(uint8_t resetDone)
{
	if(resetDone==6) //EMB handshake
		{
		EMB.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
		EMB.invalidate();
		EMBStatus=1;
		}
	if(resetDone==7) //MOT handshake
		{
		MOT.setColor(touchgfx::Color::getColorFromRGB(0, 255, 0));
		MOT.invalidate();
		MOTStatus=1;
		}
	if(resetDone==8) //EMB handshake
		{
		EMB.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
		EMB.invalidate();
		EMBStatus=0;
		}
	if(resetDone==9) //MOT handshake
		{
		MOT.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
		MOT.invalidate();
		MOTStatus=0;
		}
}

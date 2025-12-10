#include <gui/motorsetup_screen/MotorSetupView.hpp>
#include <touchgfx/Color.hpp>
//#include <stdio.h>

extern int StartXbuf[8];
extern int StartYbuf[8];
extern int StartZbuf[8];

extern double StartXbufall[8];

extern double StartX;
extern double StartY;
extern double StartZ;

extern int StartXmod;
extern int StartYmod;
extern int StartZmod;

extern int kbVisible;
extern int decPoint;
extern int incDecPoint;

extern int motorSetting[5];

extern float gridVal[9];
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

extern int freqMax;
extern int freqValue;
extern int roundedFreq;

int average=10;

extern int settingsindx;

extern Unicode::UnicodeChar settingsBuf[18];

uint8_t commandSentX=0;
uint8_t commandSentY=0;
uint8_t commandSentZ=0;

int setIndx=0;

double positionX=0.0;
double positionY=0.0;
double positionZ=0.0;

double tempValueX=0.0;
double tempValueY=0.0;
double tempValueZ=0.0;

double sendX=0.0;
double previousX=0.0;
double sendY=0.0;
double previousY=0.0;
double sendZ=0.0;
double previousZ=0.0;

extern float MCUsettings[14];

int offSwitchcounter=0;  //used to prevent bouncing of soft switch

uint8_t EMBStatus=0;
uint8_t MOTStatus=0;


MotorSetupView::MotorSetupView()
{

}

void MotorSetupView::setupScreen()
{
	MotorSetupViewBase::setupScreen();

//	do
//	{
//	presenter->SendData(10,0);
//	HAL_Delay(10);
//	}
//	while (Gain!=0);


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

			Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
			coilSet.invalidate();
			Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
			biasSet.invalidate();
			Unicode::snprintf(PGASetBuffer, PGASET_SIZE, "%d", PGA_Gain_Value);
			PGASet.invalidate();
			Unicode::snprintf(averageSetBuffer, AVERAGESET_SIZE, "%d", average);
			averageSet.invalidate();














	keyboard.setPosition(0,0,640,480);
	add(keyboard);
	keyboard.setVisible (false);
	keyboard.invalidate();
	DoneButton.setVisible(false);
	DoneButton.invalidate();
    ResetButton.setLabelColor(touchgfx::Color::getColorFromRGB(0, 0, 0));
    ResetButton.invalidate();
    ConfirmMotSetButton.setLabelColor(touchgfx::Color::getColorFromRGB(0, 0, 0));
    ConfirmMotSetButton.invalidate();
    ConfirmButton.setLabelColor(touchgfx::Color::getColorFromRGB(0, 0, 0));
    ConfirmButton.invalidate();
}

void MotorSetupView::tearDownScreen()
{
	MotorSetupViewBase::tearDownScreen();
}

void MotorSetupView::ADCDataPacketReceived(float* data, uint16_t count)
{
    // you may want to clear previous points here, depending on your graph impl
    for (uint16_t i = 0; i < 128; i++)
    {
        dynamicGraph1.addDataPoint(data[i]);
    }
    dynamicGraph1.invalidate();
}






void MotorSetupView::StartXClicked()
{
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();

	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 128));
	boxWithBorderStartX.invalidate();
	ClickedOpen();

	setIndx=0;

	if(textAreaStartXBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStartXBuffer, TEXTAREASTARTX_SIZE);
		textAreaStartX.invalidate();
	}
}

void MotorSetupView::updateCoilDriverData(CoilDriverdata* packet)
	{

	coilValue=(int)((packet->CoilDriverValues[0]));
	biasValue=(int)((packet->CoilDriverValues[1]));
	Gain=(int)((packet->CoilDriverValues[2]));
	average=(int)((packet->CoilDriverValues[3]));

	if(Gain==0) PGA_Gain_Value=1;
	if(Gain==1) PGA_Gain_Value=2;
	if(Gain==2) PGA_Gain_Value=5;
	if(Gain==3) PGA_Gain_Value=10;
	if(Gain==4) PGA_Gain_Value=20;
	if(Gain==5) PGA_Gain_Value=50;
	if(Gain==6) PGA_Gain_Value=100;
	if(Gain==7) PGA_Gain_Value=200;

	Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue );
	coilSet.invalidate();
	Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d",biasValue);
	biasSet.invalidate();
	Unicode::snprintf(PGASetBuffer, PGASET_SIZE, "%d", PGA_Gain_Value);
	PGASet.invalidate();
	Unicode::snprintf(averageSetBuffer, AVERAGESET_SIZE, "%d", average);
	PGASet.invalidate();
//		Unicode::snprintfFloat(INACoilDriverCurrentBuffer, INACOILDRIVERCURRENT_SIZE, "%.2f", packet->CoilDriverValues[0]);
//		INACoilDriverCurrent.invalidate();
//
//		if(refreshCount==100)
//
//		{
//
//			Unicode::snprintfFloat(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%.2f", packet->CoilDriverValues[1]);
//			INACoilCurrent.invalidate();
//			Unicode::snprintfFloat(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%.2f", packet->CoilDriverValues[2]);
//			INASensorCurrent.invalidate();
//			refreshCount=0;
//		}
//		refreshCount++;
//	}



}

void MotorSetupView::StartYClicked()
{
	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();

	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 128));
	boxWithBorderStartY.invalidate();
	ClickedOpen();

	setIndx=1;

	if(textAreaStartYBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStartYBuffer, TEXTAREASTARTY_SIZE);
		textAreaStartY.invalidate();
	}


}

void MotorSetupView::StartZClicked()
{

	boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartX.invalidate();
	boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartY.invalidate();

	keyboard.setPosition(403,0,640, 480);
	keyboard.setVisible(true);  //show keyboard
	keyboard.invalidate();
	DoneButton.setVisible(true);
	DoneButton.invalidate();
	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 128));
	boxWithBorderStartZ.invalidate();
	ClickedOpen();

	setIndx=2;

	if(textAreaStartZBuffer[0]>0)
	{
		Unicode::strncpy(keyboard.getBuffer(), textAreaStartZBuffer, TEXTAREASTARTZ_SIZE);
		textAreaStartZ.invalidate();
	}


}

void MotorSetupView::ClickedOpen()
{
	textAreaCurrentTitle.setVisible(false);
	textAreaCurrentTitle.invalidate();

	flexButtonCurrentX.setVisible(false);
	flexButtonCurrentX.invalidate();
	textAreaCurrentX.setVisible(false);
	textAreaCurrentX.invalidate();
	boxWithBorderCurrentX.setVisible(false);
	boxWithBorderCurrentX.invalidate();

	flexButtonCurrentY.setVisible(false);
	flexButtonCurrentY.invalidate();
	textAreaCurrentY.setVisible(false);
	textAreaCurrentY.invalidate();
	boxWithBorderCurrentY.setVisible(false);
	boxWithBorderCurrentY.invalidate();

	flexButtonCurrentZ.setVisible(false);
	flexButtonCurrentZ.invalidate();
	textAreaCurrentZ.setVisible(false);
	textAreaCurrentZ.invalidate();
	boxWithBorderCurrentZ.setVisible(false);
	boxWithBorderCurrentZ.invalidate();

//	flexButtonStartX.setPosition(152, 194, 150, 50);
//	flexButtonStartX.invalidate();
//	textAreaStartX.setPosition(158, 194, 144, 48);
//	textAreaStartX.invalidate();
//	boxWithBorderStartX.setPosition(152, 194, 150, 50);
//	boxWithBorderStartX.invalidate();
//
//	flexButtonStartY.setPosition(152, 264, 150, 50);
//	flexButtonStartY.invalidate();
//	textAreaStartY.setPosition(158, 264, 144, 48);
//	textAreaStartY.invalidate();
//	boxWithBorderStartY.setPosition(152, 264, 150, 50);
//	boxWithBorderStartY.invalidate();
//
//	flexButtonStartZ.setPosition(152, 334, 150, 50);
//	flexButtonStartZ.invalidate();
//	textAreaStartZ.setPosition(158, 334, 144, 48);
//	textAreaStartZ.invalidate();
//	boxWithBorderStartZ.setPosition(152, 334, 150, 50);
//	boxWithBorderStartZ.invalidate();
//
//	textAreaX_ID.setPosition(30, 197, 118, 36);
//	textAreaX_ID.invalidate();
//
//	textAreaY_ID.setPosition(30, 263, 118, 36);
//	textAreaY_ID.invalidate();
//
//	textAreaZ_ID.setPosition(30, 338, 118, 36);
//	textAreaZ_ID.invalidate();
//
//	textAreaStartTitle.setPosition(186, 138, 76, 36);
//	textAreaStartTitle.invalidate();
//	box1.invalidate();
}



void MotorSetupView::ClickedClosed()
{
	keyboard.setVisible (false);
	keyboard.invalidate();

	textAreaCurrentTitle.setVisible(true);
	textAreaCurrentTitle.invalidate();

	flexButtonCurrentX.setVisible(true);
	flexButtonCurrentX.invalidate();
	textAreaCurrentX.setVisible(true);
	textAreaCurrentX.invalidate();
	boxWithBorderCurrentX.setVisible(true);
	boxWithBorderCurrentX.invalidate();

	flexButtonCurrentY.setVisible(true);
	flexButtonCurrentY.invalidate();
	textAreaCurrentY.setVisible(true);
	textAreaCurrentY.invalidate();
	boxWithBorderCurrentY.setVisible(true);
	boxWithBorderCurrentY.invalidate();

	flexButtonCurrentZ.setVisible(true);
	flexButtonCurrentZ.invalidate();
	textAreaCurrentZ.setVisible(true);
	textAreaCurrentZ.invalidate();
	boxWithBorderCurrentZ.setVisible(true);
	boxWithBorderCurrentZ.invalidate();


//	flexButtonStartX.setPosition(169, 190, 150, 50);
//	flexButtonStartX.invalidate();
//	textAreaStartX.setPosition(175, 190, 144, 48);
//	textAreaStartX.invalidate();
//	boxWithBorderStartX.setPosition(169, 190, 150, 50);
//	boxWithBorderStartX.invalidate();
//
//	flexButtonStartY.setPosition(169, 260, 150, 50);
//	flexButtonStartY.invalidate();
//	textAreaStartY.setPosition(175, 260, 144, 48);
//	textAreaStartY.invalidate();
//	boxWithBorderStartY.setPosition(169, 260, 150, 50);
//	boxWithBorderStartY.invalidate();
//
//	flexButtonStartZ.setPosition(169, 330, 150, 50);
//	flexButtonStartZ.invalidate();
//	textAreaStartZ.setPosition(175, 330, 144, 48);
//	textAreaStartZ.invalidate();
//	boxWithBorderStartZ.setPosition(169, 330, 150, 50);
//	boxWithBorderStartZ.invalidate();
//
//	textAreaX_ID.setPosition(43, 197, 118, 36);
//	textAreaX_ID.invalidate();
//
//	textAreaY_ID.setPosition(43, 263, 118, 36);
//	textAreaY_ID.invalidate();
//
//	textAreaZ_ID.setPosition(43, 338, 118, 36);
//	textAreaZ_ID.invalidate();
//
//	textAreaStartTitle.setPosition(189, 138, 76, 36);
//	textAreaStartTitle.invalidate();
//	box1.invalidate();

}

void MotorSetupView::setKeyboardEnt(uint8_t keyboardEnt)
{

	int i=0;
	tempbuf[7]={0};

	switch(setIndx)
	{
	case(0): //Start X
		Unicode::strncpy(settingsTempBuffer, keyboard.getBuffer(), SETTINGSTEMP_SIZE);
		settingsTemp.invalidate();
		boxWithBorderStartX.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStartX.invalidate();
		ClickedClosed();
		do
		{
			tempbuf[i]=(int) settingsTempBuffer[i]; //copies Buffer and converts to int
			i++;
		}
		while (settingsTempBuffer[i]!=0);
	break;

		case(1): //Start Y
		Unicode::strncpy(settingsTempBuffer, keyboard.getBuffer(), SETTINGSTEMP_SIZE);
		settingsTemp.invalidate();
		boxWithBorderStartY.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStartY.invalidate();
		ClickedClosed();
		do
		{
			tempbuf[i]=(int) settingsTempBuffer[i];
			i++;
		}
		while (settingsTempBuffer[i]!=0);
	break;

	case(2): //Start Z
		Unicode::strncpy(settingsTempBuffer, keyboard.getBuffer(), SETTINGSTEMP_SIZE);
		settingsTemp.invalidate();
		boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
		boxWithBorderStartZ.invalidate();
		ClickedClosed();
		do
		{
			tempbuf[i]=(int) settingsTempBuffer[i];
			i++;
		}
		while (settingsTempBuffer[i]!=0);
	break;

	case(3): //Coil
					Unicode::strncpy(settingsTempBuffer, keyboard.getBuffer(), SETTINGSTEMP_SIZE);
		settingsTemp.invalidate();
		do
		{
			tempbuf[i]=(int) settingsTempBuffer[i];
			i++;
		}
		while (settingsTempBuffer[i]!=0);
	break;


	case(4):  //Bias
						Unicode::strncpy(settingsTempBuffer, keyboard.getBuffer(), SETTINGSTEMP_SIZE); //This works
			settingsTemp.invalidate();
			do
			{
				tempbuf[i]=(int) settingsTempBuffer[i];
				i++;
			}
			while (settingsTempBuffer[i]!=0);
		break;


	case(7):  //Freq
					Unicode::strncpy(settingsTempBuffer, keyboard.getBuffer(), SETTINGSTEMP_SIZE); //This works
		settingsTemp.invalidate();
		do
		{
			tempbuf[i]=(int) settingsTempBuffer[i];
			i++;
		}
		while (settingsTempBuffer[i]!=0);
	break;
	}






	//Once data is copied into text buffers, clear keyboard buffer

	keyboard.clearBuffer();
	SettingsCalc(setIndx, i);

}

void MotorSetupView::SettingsCalc(int setIndx, int i)
{
	decPoint=0;
	incDecPoint=0;
	negFlag=0;
	len=0;
	tempValue=0;
	tempbuf[7]={0};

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


		switch (setIndx)
		{

		case(0):
				if(tempValue!=0 || positionX!=0)
				{
				tempValueX=tempValue;
			//	presenter->MotorCommand(setIndx,-tempValue,15);
				Unicode::snprintfFloat(textAreaStartXBuffer, TEXTAREASTARTX_SIZE, "%.2f", tempValue);
				textAreaStartX.invalidate();
				commandSentX=1;
				}
			break;
		case(1):
				if(tempValue!=0 || positionY!=0)
				{
		//		positionY=positionY+tempValue;
				tempValueY=tempValue;
		//		presenter->MotorCommand(setIndx,-tempValue,15);
				Unicode::snprintfFloat(textAreaStartYBuffer, TEXTAREASTARTY_SIZE, "%.2f", tempValueY);
				textAreaStartY.invalidate();
				commandSentY=1;

				}
			break;
		case(2):
				if(tempValue!=0 || positionZ!=0)
				{
		//		positionZ=positionZ+tempValue;
				tempValueZ=tempValue;
		//		presenter->MotorCommand(setIndx,-tempValue,15);
				Unicode::snprintfFloat(textAreaStartZBuffer, TEXTAREASTARTZ_SIZE, "%.2f", tempValueZ);
				textAreaStartZ.invalidate();
				commandSentZ=1;
				}
			break;


		case(3):
						if (tempValue<=coilMax && tempValue>=0)
						{
							coilValue=(int)tempValue;
							presenter->SendData(4,coilValue);
							Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
							coilSet.invalidate();
						}
		break;

		case(4):

  							if (tempValue<=biasMax && tempValue>=0)
  							{
  								biasValue=(int)tempValue;
  								presenter->SendData(5,biasValue);
  								Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
  								biasSet.invalidate();
  							}
		break;

		case(7):

  							if (tempValue<=freqMax && tempValue>=0)
  							{
  							  freqValue=(int)tempValue;

  								// Check if exactly divisible by 125
  								if (freqValue % 125 == 0)
  								{

  								}
  								else {
  								    // Round to nearest multiple of 125
  									freqValue = floor(freqValue / 125.0) * 125.0;

  								}
  								if (freqValue!=0)
  								{
									presenter->SendData(20,freqValue);
									Unicode::snprintf(freqSetBuffer, FREQSET_SIZE, "%d", freqValue);
									freqSet.invalidate();
  								}
  								}
		break;
		}

}


void MotorSetupView::MotSetButtonClicked()
{
	if((tempValueX!=0 || positionX!=0) && commandSentX==1)
	{

		HAL_Delay(10);
		previousX=positionX;
		positionX=tempValueX;
		sendX=positionX-previousX;
		presenter->MotorCommandModel(0,-sendX,50);
		Unicode::snprintfFloat(textAreaCurrentXBuffer, TEXTAREACURRENTX_SIZE, "%.2f", positionX);
		textAreaCurrentX.invalidate();
		tempValueX=0.0;
		commandSentX=0;
	}


	if((tempValueY!=0 || positionY!=0) && commandSentY==1)
	{
		HAL_Delay(10);
		previousY=positionY;
		positionY=tempValueY;
		sendY=positionY-previousY;
		presenter->MotorCommandModel(1,-sendY,50);
		Unicode::snprintfFloat(textAreaCurrentYBuffer, TEXTAREACURRENTY_SIZE, "%.2f", positionY);
		textAreaCurrentY.invalidate();
		tempValueY=0.0;
		commandSentY=0;
	}


	if((tempValueZ!=0 || positionZ!=0) && commandSentZ==1)
	{

		HAL_Delay(10);
		previousZ=positionZ;
		positionZ=tempValueZ;
		sendZ=positionZ-previousZ;
		presenter->MotorCommandModel(2,-sendZ,50);
		Unicode::snprintfFloat(textAreaCurrentZBuffer, TEXTAREACURRENTZ_SIZE, "%.2f", positionZ);
		textAreaCurrentZ.invalidate();
		tempValueZ=0.0;
		commandSentZ=0;
	}
}

void MotorSetupView::updateSettings()
{


	presenter->SendData(0,0);


	Status.setPosition(8, 391, 46, 18);
	Status.invalidate();
	EMB.setPosition(61, 391, 33, 18);
	EMB.invalidate();
	Slash.setPosition(94, 391, 33, 18);
	Slash.invalidate();
	MOT.setPosition(100, 391, 34, 18);
	MOT.invalidate();





	textAreaCurrentTitle.setVisible(false);
	textAreaCurrentTitle.invalidate();

	flexButtonCurrentX.setVisible(false);
	flexButtonCurrentX.invalidate();
	textAreaCurrentX.setVisible(false);
	textAreaCurrentX.invalidate();
	boxWithBorderCurrentX.setVisible(false);
	boxWithBorderCurrentX.invalidate();

	flexButtonCurrentY.setVisible(false);
	flexButtonCurrentY.invalidate();
	textAreaCurrentY.setVisible(false);
	textAreaCurrentY.invalidate();
	boxWithBorderCurrentY.setVisible(false);
	boxWithBorderCurrentY.invalidate();

	flexButtonCurrentZ.setVisible(false);
	flexButtonCurrentZ.invalidate();
	textAreaCurrentZ.setVisible(false);
	textAreaCurrentZ.invalidate();
	boxWithBorderCurrentZ.setVisible(false);
	boxWithBorderCurrentZ.invalidate();

	ZeroButton.setVisible(false);
	ZeroButton.invalidate();

	ResetButton.setVisible(false);
	ResetButton.invalidate();

	ConfirmMotSetButton.setVisible(false);
	ConfirmMotSetButton.invalidate();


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
	freqSetup.setVisible(true);
	freqSetup.invalidate();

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

	freqSet.setVisible(true);
	freqSet.invalidate();

	flexButtonStartX.setVisible(false);
	flexButtonStartX.invalidate();
	textAreaStartX.setVisible(false);
	textAreaStartX.invalidate();
	boxWithBorderStartX.setVisible(false);
	boxWithBorderStartX.invalidate();

	flexButtonStartY.setVisible(false);
	flexButtonStartY.invalidate();
	textAreaStartY.setVisible(false);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setVisible(false);
	boxWithBorderStartY.invalidate();

	flexButtonStartZ.setVisible(false);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setVisible(false);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setVisible(false);
	boxWithBorderStartZ.invalidate();

	textAreaX_ID.setVisible(false);
	textAreaX_ID.invalidate();

	textAreaY_ID.setVisible(false);
	textAreaY_ID.invalidate();

	textAreaZ_ID.setVisible(false);
	textAreaZ_ID.invalidate();

	textAreaStartTitle.setVisible(false);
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
	dynamicGraph1.setPosition(302,100,442,311);
	dynamicGraph1.invalidate();

}

void MotorSetupView::doneConfigSettings()
{

	presenter->SendData(0,1);

	Status.setPosition(8, 110, 46, 18);
	Status.invalidate();
	EMB.setPosition(61, 110, 33, 18);
	EMB.invalidate();
	Slash.setPosition(94, 110, 33, 18);
	Slash.invalidate();
	MOT.setPosition(100, 110, 34, 18);
	MOT.invalidate();



	keyboard.setVisible (false);
	keyboard.invalidate();

	textAreaCurrentTitle.setVisible(true);
	textAreaCurrentTitle.invalidate();

	flexButtonCurrentX.setVisible(true);
	flexButtonCurrentX.invalidate();
	textAreaCurrentX.setVisible(true);
	textAreaCurrentX.invalidate();
	boxWithBorderCurrentX.setVisible(true);
	boxWithBorderCurrentX.invalidate();

	flexButtonCurrentY.setVisible(true);
	flexButtonCurrentY.invalidate();
	textAreaCurrentY.setVisible(true);
	textAreaCurrentY.invalidate();
	boxWithBorderCurrentY.setVisible(true);
	boxWithBorderCurrentY.invalidate();

	flexButtonCurrentZ.setVisible(true);
	flexButtonCurrentZ.invalidate();
	textAreaCurrentZ.setVisible(true);
	textAreaCurrentZ.invalidate();
	boxWithBorderCurrentZ.setVisible(true);
	boxWithBorderCurrentZ.invalidate();


	ZeroButton.setVisible(true);
	ZeroButton.invalidate();
	ResetButton.setVisible(true);
	ResetButton.invalidate();
	ConfirmMotSetButton.setVisible(true);
	ConfirmMotSetButton.invalidate();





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
	doneSetup.setVisible(false);
	doneSetup.invalidate();

	averageSetup.setVisible(false);
	averageSetup.invalidate();

	freqSetup.setVisible(false);
	freqSetup.invalidate();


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

	freqSet.setVisible(false);
	freqSet.invalidate();



	flexButtonStartX.setVisible(true);
	flexButtonStartX.invalidate();
	textAreaStartX.setVisible(true);
	textAreaStartX.invalidate();
	boxWithBorderStartX.setVisible(true);
	boxWithBorderStartX.invalidate();


	flexButtonStartY.setVisible(true);
	flexButtonStartY.invalidate();
	textAreaStartY.setVisible(true);
	textAreaStartY.invalidate();
	boxWithBorderStartY.setVisible(true);
	boxWithBorderStartY.invalidate();

	flexButtonStartZ.setVisible(true);
	flexButtonStartZ.invalidate();
	textAreaStartZ.setVisible(true);
	textAreaStartZ.invalidate();
	boxWithBorderStartZ.setVisible(true);
	boxWithBorderStartZ.invalidate();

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

	box1.setVisible(true);
	box1.invalidate();

	boxWithBorderStartZ.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	boxWithBorderStartZ.invalidate();

	textAreaStartTitle.setVisible(true);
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

	freqSetup.setXY(0, 320);
	freqSetup.invalidate();

	freqSet.setXY(108, 328);
	freqSet.invalidate();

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
}

void MotorSetupView::coilSettings()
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

	coilSetup.setVisible(true);
	coilSetup.setPosition(480, 0, 240, 50);

	coilSetup.invalidate();

	off.setVisible(true);
	off.setPosition(520,70,170,60);
	off.invalidate();
	biasSetup.setVisible(false);
	biasSetup.invalidate();
	PGASetup.setVisible(false);
	PGASetup.invalidate();
	averageSetup.setVisible(false);
	averageSetup.invalidate();

	freqSetup.setVisible(false);
	freqSetup.invalidate();

	doneSetup.setXY(560, 430);

	AdditonalSettings.setVisible(false);
	AdditonalSettings.invalidate();

	dynamicGraph1.setVisible(true);
	dynamicGraph1.setPosition(400,110,400,310);
	dynamicGraph1.invalidate();



	setIndx=3;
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

	coilSet.setPosition(608, 6, 303, 30);
	coilSet.invalidate();

	coilSet.setVisible(true);
	coilSet.invalidate();
	biasSet.setVisible(false);
	biasSet.invalidate();
	PGASet.setVisible(false);
	PGASet.invalidate();
	freqSet.setVisible(false);
	freqSet.invalidate();


	keyboard.clearBuffer();


	if(coilSetBuffer[0]>=0)
	{
		Unicode::strncpy(keyboard.getBuffer(), coilSetBuffer, COILSET_SIZE);
		coilSet.invalidate();
	}

}

void MotorSetupView::biasSettings()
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

	box1.setVisible(true);
	box1.invalidate();
	box1.setVisible(false);
	box1.invalidate();
	averageSet.setVisible(false);
	averageSet.invalidate();

	coilSetup.setVisible(false);
	coilSetup.invalidate();
	biasSetup.setVisible(true);
	biasSetup.invalidate();
	PGASetup.setVisible(false);
	PGASetup.invalidate();

	coilSetup.setVisible(true);

	biasSetup.setXY(480, 0);
	biasSetup.invalidate();

	averageSetup.setVisible(false);
	averageSetup.invalidate();

	freqSetup.setVisible(false);
	freqSetup.invalidate();

	off.setVisible(false);
	off.invalidate();
	AdditonalSettings.setVisible(false);
	AdditonalSettings.invalidate();

	dynamicGraph1.setVisible(true);
	dynamicGraph1.setPosition(400,110,400,310);
	dynamicGraph1.invalidate();

	image1.setVisible(false);
	image1.invalidate();

	biasSet.setPosition(608, 6, 303, 30);
	biasSet.invalidate();

	doneSetup.setXY(560, 430);

	setIndx=4;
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



	biasSet.setVisible(true);
	biasSet.invalidate();
	PGASet.setVisible(false);
	PGASet.invalidate();

	freqSet.setVisible(false);
	freqSet.invalidate();

	keyboard.clearBuffer();



	if(biasSetBuffer[0]>=0)
	{
		Unicode::strncpy(keyboard.getBuffer(), biasSetBuffer, BIASSET_SIZE);
		biasSet.invalidate();
	}

}

void MotorSetupView::PGASettings()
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


	coilSetup.setVisible(false);
	coilSetup.invalidate();
	coilSetup.setPosition(430, 0, 240, 50);


	biasSetup.setVisible(false);
	biasSetup.invalidate();
	PGASetup.setVisible(true);
	PGASetup.invalidate();
	PGASetup.setXY(0, 0);
	PGASetup.invalidate();
	averageSetup.setVisible(false);
	averageSetup.invalidate();
	freqSetup.setVisible(false);
	freqSetup.invalidate();
	off.setVisible(false);
	off.invalidate();


	setIndx=5;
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
	freqSet.setVisible(false);
	freqSet.invalidate();

}

void MotorSetupView::upButtonClicked()
{

	if(setIndx==5)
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

	if(setIndx==6)
	{
		if(average!=1000) average++,presenter->SendData(6,average);
		Unicode::snprintf(averageSetBuffer, AVERAGESET_SIZE, "%d", average);
		averageSet.invalidate();
	}

}

void MotorSetupView::downButtonClicked()
{

	if(setIndx==5)
	{
		if(Gain!=0) Gain--,presenter->SendData(2,Gain);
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
	if(setIndx==6)
	{
		if(average!=2) average--,presenter->SendData(6,average);
		Unicode::snprintf(averageSetBuffer, AVERAGESET_SIZE, "%d", average);
		averageSet.invalidate();
	}
}

void MotorSetupView::averageSettings()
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

		AdditonalSettings.setVisible(false);
		AdditonalSettings.invalidate();

		coilSetup.setVisible(false);
		coilSetup.invalidate();
		biasSetup.setVisible(false);
		biasSetup.invalidate();
		PGASetup.setVisible(false);
		PGASetup.invalidate();

		freqSetup.setVisible(false);
		freqSetup.invalidate();


		averageSetup.setVisible(true);
		averageSetup.invalidate();


		averageSetup.setXY(0, 0);
		averageSetup.invalidate();

		off.setVisible(false);
		off.invalidate();


		setIndx=6;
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
		freqSet.setVisible(false);
		freqSet.invalidate();
		averageSet.setVisible(true);
		averageSet.setPosition(150, 6, 303, 30);
		averageSet.invalidate();

		box1.setVisible(true);
		box1.invalidate();
		box1.setVisible(false);
		box1.invalidate();

}


void MotorSetupView::freqSettings()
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

	freqSetup.setVisible(true);
	freqSetup.setPosition(480, 0, 240, 50);

	freqSetup.invalidate();

	off.setVisible(false);
	off.setPosition(520,70,170,60);
	off.invalidate();
	biasSetup.setVisible(false);
	biasSetup.invalidate();
	PGASetup.setVisible(false);
	PGASetup.invalidate();
	averageSetup.setVisible(false);
	averageSetup.invalidate();

	doneSetup.setXY(560, 430);

	AdditonalSettings.setVisible(false);
	AdditonalSettings.invalidate();

	dynamicGraph1.setVisible(true);
	dynamicGraph1.setPosition(400,110,400,310);
	dynamicGraph1.invalidate();



	setIndx=7;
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

	freqSet.setPosition(608, 6, 303, 30);
	freqSet.invalidate();

	freqSet.setVisible(true);
	freqSet.invalidate();
	biasSet.setVisible(false);
	biasSet.invalidate();
	PGASet.setVisible(false);
	PGASet.invalidate();

	keyboard.clearBuffer();


	if(freqSetBuffer[0]>=0)
	{
		Unicode::strncpy(keyboard.getBuffer(), freqSetBuffer, FREQSET_SIZE);
		freqSet.invalidate();
	}

}




void MotorSetupView::resetClicked()
{
	positionX=0.00;
	positionY=0.00;
	positionZ=0.00;
	Unicode::snprintfFloat(textAreaStartXBuffer, TEXTAREASTARTX_SIZE, "%.2f", positionX);
	textAreaStartX.invalidate();
	Unicode::snprintfFloat(textAreaStartYBuffer, TEXTAREASTARTY_SIZE, "%.2f", positionY);
	textAreaStartY.invalidate();
	Unicode::snprintfFloat(textAreaStartZBuffer, TEXTAREASTARTZ_SIZE, "%.2f", positionZ);
	textAreaStartZ.invalidate();
	Unicode::snprintfFloat(textAreaCurrentXBuffer, TEXTAREACURRENTX_SIZE, "%.2f", positionX);
	textAreaCurrentX.invalidate();
	Unicode::snprintfFloat(textAreaCurrentYBuffer, TEXTAREACURRENTY_SIZE, "%.2f", positionY);
	textAreaCurrentY.invalidate();
	Unicode::snprintfFloat(textAreaCurrentZBuffer, TEXTAREACURRENTZ_SIZE, "%.2f", positionZ);
	textAreaCurrentZ.invalidate();
}

void MotorSetupView::zeroClicked()
{


	if(positionX!=0)
	{

		HAL_Delay(10);
		presenter->MotorCommandModel(0,positionX,50);
		positionX=0.00;
		previousX=0.00;
		sendX=0.00;
		Unicode::snprintfFloat(textAreaStartXBuffer, TEXTAREASTARTX_SIZE, "%.2f", positionX);
		textAreaStartX.invalidate();
		Unicode::snprintfFloat(textAreaCurrentXBuffer, TEXTAREACURRENTX_SIZE, "%.2f", positionX);
		textAreaCurrentX.invalidate();
	}


	if(positionY!=0)
	{
		HAL_Delay(10);
		presenter->MotorCommandModel(1,positionY,50);
		positionY=0.00;
		previousY=0.00;
		sendY=0.00;
		Unicode::snprintfFloat(textAreaStartYBuffer, TEXTAREASTARTY_SIZE, "%.2f", positionY);
		textAreaStartY.invalidate();
		Unicode::snprintfFloat(textAreaCurrentYBuffer, TEXTAREACURRENTY_SIZE, "%.2f", positionY);
		textAreaCurrentY.invalidate();
	}


	if(positionZ!=0)
	{

		HAL_Delay(10);
		presenter->MotorCommandModel(2,positionZ,50);
		positionZ=0.00;
		previousZ=0.00;
		sendZ=0.00;
		Unicode::snprintfFloat(textAreaStartZBuffer, TEXTAREASTARTZ_SIZE, "%.2f", positionZ);
		textAreaStartZ.invalidate();
		Unicode::snprintfFloat(textAreaCurrentZBuffer, TEXTAREACURRENTZ_SIZE, "%.2f", positionZ);
		textAreaCurrentZ.invalidate();
	}
}

void MotorSetupView::coilOff()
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

void  MotorSetupView::motorResetScanComplete(uint8_t resetDone)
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

	if(resetDone==10)
	{

		textAreaCurrentTitle.setVisible(false);
			textAreaCurrentTitle.invalidate();

			flexButtonStartX.setVisible(false);
				flexButtonStartX.invalidate();
				textAreaStartX.setVisible(false);
				textAreaStartX.invalidate();
				boxWithBorderStartX.setVisible(false);
				boxWithBorderStartX.invalidate();

				flexButtonStartY.setVisible(false);
				flexButtonStartY.invalidate();
				textAreaStartY.setVisible(false);
				textAreaStartY.invalidate();
				boxWithBorderStartY.setVisible(false);
				boxWithBorderStartY.invalidate();

				flexButtonStartZ.setVisible(false);
				flexButtonStartZ.invalidate();
				textAreaStartZ.setVisible(false);
				textAreaStartZ.invalidate();
				boxWithBorderStartZ.setVisible(false);
				boxWithBorderStartZ.invalidate();

				textAreaX_ID.setVisible(false);
				textAreaX_ID.invalidate();

				textAreaY_ID.setVisible(false);
				textAreaY_ID.invalidate();

				textAreaZ_ID.setVisible(false);
				textAreaZ_ID.invalidate();

				textAreaStartTitle.setVisible(false);
				textAreaStartTitle.invalidate();

				textArea3.setVisible(true);
				textArea3.invalidate();

			flexButtonCurrentX.setVisible(false);
			flexButtonCurrentX.invalidate();
			textAreaCurrentX.setVisible(false);
			textAreaCurrentX.invalidate();
			boxWithBorderCurrentX.setVisible(false);
			boxWithBorderCurrentX.invalidate();

			flexButtonCurrentY.setVisible(false);
			flexButtonCurrentY.invalidate();
			textAreaCurrentY.setVisible(false);
			textAreaCurrentY.invalidate();
			boxWithBorderCurrentY.setVisible(false);
			boxWithBorderCurrentY.invalidate();

			flexButtonCurrentZ.setVisible(false);
			flexButtonCurrentZ.invalidate();
			textAreaCurrentZ.setVisible(false);
			textAreaCurrentZ.invalidate();
			boxWithBorderCurrentZ.setVisible(false);
			boxWithBorderCurrentZ.invalidate();

			ZeroButton.setVisible(false);
			ZeroButton.invalidate();

			ResetButton.setVisible(false);
			ResetButton.invalidate();

			ConfirmMotSetButton.setVisible(false);
			ConfirmMotSetButton.invalidate();

			ConfirmButton.setVisible(false);
			ConfirmButton.invalidate();





		boxWait.setVisible(true);
		boxWait.invalidate();
		warningMsg.setVisible(true);
		warningMsg.invalidate();
		confirmOK.setVisible(true);
		confirmOK.invalidate();
	}

}

void  MotorSetupView::ConfirmSafeSet()
{
	textAreaCurrentTitle.setVisible(true);
				textAreaCurrentTitle.invalidate();

				flexButtonStartX.setVisible(true);
					flexButtonStartX.invalidate();
					textAreaStartX.setVisible(true);
					textAreaStartX.invalidate();
					boxWithBorderStartX.setVisible(true);
					boxWithBorderStartX.invalidate();

					flexButtonStartY.setVisible(true);
					flexButtonStartY.invalidate();
					textAreaStartY.setVisible(true);
					textAreaStartY.invalidate();
					boxWithBorderStartY.setVisible(true);
					boxWithBorderStartY.invalidate();

					flexButtonStartZ.setVisible(true);
					flexButtonStartZ.invalidate();
					textAreaStartZ.setVisible(true);
					textAreaStartZ.invalidate();
					boxWithBorderStartZ.setVisible(true);
					boxWithBorderStartZ.invalidate();

					textAreaX_ID.setVisible(true);
					textAreaX_ID.invalidate();

					textAreaY_ID.setVisible(true);
					textAreaY_ID.invalidate();

					textAreaZ_ID.setVisible(true);
					textAreaZ_ID.invalidate();

					textAreaStartTitle.setVisible(true);
					textAreaStartTitle.invalidate();

					textArea3.setVisible(true);
					textArea3.invalidate();

				flexButtonCurrentX.setVisible(true);
				flexButtonCurrentX.invalidate();
				textAreaCurrentX.setVisible(true);
				textAreaCurrentX.invalidate();
				boxWithBorderCurrentX.setVisible(true);
				boxWithBorderCurrentX.invalidate();

				flexButtonCurrentY.setVisible(true);
				flexButtonCurrentY.invalidate();
				textAreaCurrentY.setVisible(true);
				textAreaCurrentY.invalidate();
				boxWithBorderCurrentY.setVisible(true);
				boxWithBorderCurrentY.invalidate();

				flexButtonCurrentZ.setVisible(true);
				flexButtonCurrentZ.invalidate();
				textAreaCurrentZ.setVisible(true);
				textAreaCurrentZ.invalidate();
				boxWithBorderCurrentZ.setVisible(true);
				boxWithBorderCurrentZ.invalidate();

				ZeroButton.setVisible(true);
				ZeroButton.invalidate();

				ResetButton.setVisible(true);
				ResetButton.invalidate();

				ConfirmMotSetButton.setVisible(true);
				ConfirmMotSetButton.invalidate();

				ConfirmButton.setVisible(true);
				ConfirmButton.invalidate();





			boxWait.setVisible(false);
			boxWait.invalidate();
			warningMsg.setVisible(false);
			warningMsg.invalidate();
			confirmOK.setVisible(false);
			confirmOK.invalidate();
}

void MotorSetupView::GotoScanSetup()
{
	if(EMBStatus==0)  // Reset board manually
		{
		textAreaCurrentTitle.setVisible(false);
					textAreaCurrentTitle.invalidate();

					flexButtonStartX.setVisible(false);
						flexButtonStartX.invalidate();
						textAreaStartX.setVisible(false);
						textAreaStartX.invalidate();
						boxWithBorderStartX.setVisible(false);
						boxWithBorderStartX.invalidate();

						flexButtonStartY.setVisible(false);
						flexButtonStartY.invalidate();
						textAreaStartY.setVisible(false);
						textAreaStartY.invalidate();
						boxWithBorderStartY.setVisible(false);
						boxWithBorderStartY.invalidate();

						flexButtonStartZ.setVisible(false);
						flexButtonStartZ.invalidate();
						textAreaStartZ.setVisible(false);
						textAreaStartZ.invalidate();
						boxWithBorderStartZ.setVisible(false);
						boxWithBorderStartZ.invalidate();

						textAreaX_ID.setVisible(false);
						textAreaX_ID.invalidate();

						textAreaY_ID.setVisible(false);
						textAreaY_ID.invalidate();

						textAreaZ_ID.setVisible(false);
						textAreaZ_ID.invalidate();

						textAreaStartTitle.setVisible(false);
						textAreaStartTitle.invalidate();

						textArea3.setVisible(true);
						textArea3.invalidate();

					flexButtonCurrentX.setVisible(false);
					flexButtonCurrentX.invalidate();
					textAreaCurrentX.setVisible(false);
					textAreaCurrentX.invalidate();
					boxWithBorderCurrentX.setVisible(false);
					boxWithBorderCurrentX.invalidate();

					flexButtonCurrentY.setVisible(false);
					flexButtonCurrentY.invalidate();
					textAreaCurrentY.setVisible(false);
					textAreaCurrentY.invalidate();
					boxWithBorderCurrentY.setVisible(false);
					boxWithBorderCurrentY.invalidate();

					flexButtonCurrentZ.setVisible(false);
					flexButtonCurrentZ.invalidate();
					textAreaCurrentZ.setVisible(false);
					textAreaCurrentZ.invalidate();
					boxWithBorderCurrentZ.setVisible(false);
					boxWithBorderCurrentZ.invalidate();

					ZeroButton.setVisible(false);
					ZeroButton.invalidate();

					ResetButton.setVisible(false);
					ResetButton.invalidate();

					ConfirmMotSetButton.setVisible(false);
					ConfirmMotSetButton.invalidate();

					ConfirmButton.setVisible(false);
					ConfirmButton.invalidate();






		boxWait.setVisible(true);
		boxWait.invalidate();
		warningMsg2.setVisible(true);
		warningMsg2.invalidate();

		}

	if(EMBStatus==1)
		{
		application().gotoScanSetupScreenNoTransition(); // Goto ScanSetup if comms ok
		}
	}

//void  MotorSetupView::confirmClicked()
//{
//
//	application().gotoScanSetupScreenNoTransition(); // Call your screen transition
//
//}

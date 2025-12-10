#include <gui/raw_screen/RawView.hpp>
#include <touchgfx/Utils.hpp>


int count=0;
int8_t selection;
extern int samples;
extern int sample_countSent;
extern uint16_t sample_count;
extern uint8_t spiRxBuf[6];
int Gain=0;
int PGA_Gain_Value=0;
int coilValue=0;
int biasValue=0;
int coilMax=100;
int biasMax=100;

int freqMax=50000;
int freqValue=0;
int roundedFreq=0;

float ADCVal[128];
extern float adc_values[128];
int refreshCount=0;
extern int numpad;

int tempbuf[8]={0};
int decPoint=0;
int incDecPoint=0;

int negFlag=0;
int len=0;
double tempValue=0.0;
int settingsindx=0;
uint8_t keyboardEnt=0;
int coilValueTemp=0;

Unicode::UnicodeChar settingsBuf[18];  //copied contents of keyboard into nameBuf to use in this screenview

RawView::RawView()
{

}

void RawView::setupScreen()
{


	RawViewBase::setupScreen();
    presenter->SendData(0,0);
    numpad=1;
	keyboard.setPosition(270,0,640,480);
	add(keyboard);
	keyboard.setVisible (false);
	keyboard.invalidate();



    Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
    coilSet.invalidate();
    Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
	biasSet.invalidate();
	Unicode::snprintf(PGASetBuffer, PGASET_SIZE, "%d", PGA_Gain_Value);
	PGASet.invalidate();
    count=0;
    refreshCount=0;
    	rmsVal0.setPosition(20, 261, 303, 30);
    	rmsVal0.invalidate();
    	 MaxVal.setPosition(20, 291, 303, 30);
    	 MaxVal.invalidate();
    	 MinVal.setPosition(20, 321, 303, 30);
    	 MinVal.invalidate();
    	 pkpkVal.setPosition(20, 351, 303, 30);
    	 pkpkVal.invalidate();
}

void RawView::tearDownScreen()
{
    RawViewBase::tearDownScreen();
}

void RawView::updateSettings()
{
	settingsImage.setVisible(false);
	settingsImage.invalidate();
//	settingsRawContainer.setVisible(true);
//	settingsRawContainer.invalidate();
	settingsClicked.setVisible(false);
	settingsClicked.invalidate();

	INACoilDriverCurrent.setVisible(false);
			    INACoilDriverCurrent.invalidate();
			    INACoilCurrent.setVisible(false);
			    INACoilCurrent.invalidate();
			    INASensorCurrent.setVisible(false);
				INASensorCurrent.invalidate();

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
	doneSetup.setVisible(true);
	doneSetup.invalidate();
    rmsVal0.setVisible(false);
    rmsVal0.invalidate();
	 MaxVal.setVisible(false);
	 MaxVal.invalidate();
	 MinVal.setVisible(false);
	 MinVal.invalidate();
	pkpkVal.setVisible(false);
	pkpkVal.invalidate();

		coilSet.setPosition(108, 9, 303, 30);
		coilSet.setVisible(true);
		coilSet.invalidate();
		biasSet.setPosition(108, 87, 303, 30);
		biasSet.setVisible(true);
		biasSet.invalidate();
		PGASet.setPosition(108, 168, 303, 30);
		biasSet.setVisible(true);
		PGASet.invalidate();
}


void RawView::coilSettings()
{

	coilSetup.setVisible(true);
	coilSetup.invalidate();
	off.setVisible(true);
	off.invalidate();
	biasSetup.setVisible(false);
	biasSetup.invalidate();
	PGASetup.setVisible(false);
	PGASetup.invalidate();
	doneSetup.setXY(0, 430);

	settingsindx=0;
			keyboard.setVisible(true);  //show keyboard
		    keyboard.invalidate();
		    INACoilDriverCurrent.setVisible(false);
		    INACoilDriverCurrent.invalidate();
		    INACoilCurrent.setVisible(false);
		    INACoilCurrent.invalidate();
		    INASensorCurrent.setVisible(false);
			INASensorCurrent.invalidate();
		    dynamicGraph1.setVisible(false);
		    dynamicGraph1.invalidate();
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
			rmsVal0.setPosition(20, 261, 303, 30);
			rmsVal0.invalidate();
			PGASet.setVisible(false);
			PGASet.invalidate();

			keyboard.clearBuffer();

//			if(coilSetBuffer[0]>0)
//		    {
//		    Unicode::strncpy(keyboard.getBuffer(), coilSetBuffer, COILSET_SIZE);
//		    coilSet.invalidate();
//		    }


}

void RawView::biasSettings()
{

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

	settingsindx=1;
	keyboard.setVisible(true);  //show keyboard
    keyboard.invalidate();
    INACoilDriverCurrent.setVisible(false);
    INACoilDriverCurrent.invalidate();
    INACoilCurrent.setVisible(false);
    INACoilCurrent.invalidate();
    INASensorCurrent.setVisible(false);
	INASensorCurrent.invalidate();
    dynamicGraph1.setVisible(false);
    dynamicGraph1.invalidate();
    textArea5.setVisible(false);
    textArea5.invalidate();
    image1.setVisible(false);
    image1.invalidate();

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
	rmsVal0.setPosition(20, 261, 303, 30);
	rmsVal0.invalidate();
	PGASet.setVisible(false);
	PGASet.invalidate();

	keyboard.clearBuffer();
}

void RawView::PGASettings()
{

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


	settingsindx=2;
				keyboard.setVisible(false);  //show keyboard
			    keyboard.invalidate();
			    INACoilDriverCurrent.setVisible(false);
			    INACoilDriverCurrent.invalidate();
			    INACoilCurrent.setVisible(false);
			    INACoilCurrent.invalidate();
			    INASensorCurrent.setVisible(false);
				INASensorCurrent.invalidate();
			    dynamicGraph1.setVisible(false);
			    dynamicGraph1.invalidate();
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
				rmsVal0.setPosition(20, 261, 303, 30);
				rmsVal0.invalidate();
				PGASet.setPosition(108, 6, 303, 30);
				PGASet.invalidate();
				PGASet.setVisible(true);
				PGASet.invalidate();

}

void RawView::doneSettings()
{

	int i=0;
	decPoint=0;
	incDecPoint=0;
	negFlag=0;
	len=0;
	tempbuf[7]={0};
	tempValue=0.0;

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


	keyboard.setVisible(false);  //show keyboard
				keyboard.invalidate();
			    INACoilDriverCurrent.setVisible(true);
			    INACoilDriverCurrent.invalidate();
			    INACoilCurrent.setVisible(true);
			    INACoilCurrent.invalidate();
			    INASensorCurrent.setVisible(true);
				INASensorCurrent.invalidate();
			    dynamicGraph1.setVisible(true);
			    dynamicGraph1.invalidate();
			    textArea5.setVisible(true);
			    textArea5.invalidate();
			    image1.setVisible(true);
			    image1.invalidate();

				settingsImage.setVisible(true);
				settingsImage.invalidate();
				settingsRawContainer.setVisible(false);
				settingsRawContainer.invalidate();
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


				 rmsVal0.setVisible(true);
			     rmsVal0.invalidate();
				 MaxVal.setVisible(true);
				 MaxVal.invalidate();
			     MinVal.setVisible(true);
			     MinVal.invalidate();
			     pkpkVal.setVisible(true);
			     pkpkVal.invalidate();


					getBuffer();




					if(Unicode::strlen(settingsBuf) > 0)
				    {
			    		Unicode::strncpy(settingsTempBuffer, settingsBuf, SETTINGSTEMP_SIZE); //This works
			    		settingsTemp.invalidate();
			    		do
						{
							tempbuf[i]=(int) settingsTempBuffer[i]; //copies Buffer and converts to int
							i++;
						}
						while (settingsTempBuffer[i]!=0);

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


					switch(settingsindx)
										{
										case 0:
												{
													if (tempValue<=coilMax && tempValue>=0 && keyboard.getBuffer()[0]>0)
															//		    {
															//		    Unicode::strncpy(k)
													{
														coilValue=(int)tempValue;
														presenter->SendData(4,coilValue);
														Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
														coilSet.invalidate();
													}
										break;
												}

										case 1:
												{
													if (tempValue<=biasMax && tempValue>=0 && keyboard.getBuffer()[0]>0)
													{
														biasValue=(int)tempValue;
														presenter->SendData(5,biasValue);
														Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
														biasSet.invalidate();
													}

										break;
												}


//										case 2:
//												{
//													Gain=(int)tempValue;
//													if (Gain!=7) Gain++,presenter->SendData(2,Gain);
//													if(Gain==0) PGA_Gain_Value=1;
//													if(Gain==1) PGA_Gain_Value=2;
//													if(Gain==2) PGA_Gain_Value=5;
//													if(Gain==3) PGA_Gain_Value=10;
//													if(Gain==4) PGA_Gain_Value=20;
//													if(Gain==5) PGA_Gain_Value=50;
//													if(Gain==6) PGA_Gain_Value=100;
//													if(Gain==7) PGA_Gain_Value=200;
//													Unicode::snprintf(PGASetBuffer, PGASET_SIZE, "%d", PGA_Gain_Value);
//													PGASet.invalidate();
//												}
//										break;
					}
}


void RawView::coilOff()
{

	if (off.getState()==true)
	{
		Unicode::strncpy(coilSettingsTempBuffer, coilSetBuffer, COILSETTINGSTEMP_SIZE);
		coilSettingsTemp.invalidate();
		coilValueTemp=coilValue;
		coilValue=0;
		presenter->SendData(4,coilValue);
		Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
		coilSet.invalidate();
	}

	if (off.getState()==false)
	{
		Unicode::strncpy(coilSetBuffer, coilSettingsTempBuffer, COILSET_SIZE);
		coilSet.invalidate();
		coilValue=coilValueTemp;
		presenter->SendData(4,coilValue);
		Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
		coilSet.invalidate();
	}
	//	off.setTypedText(TypedText(T_TEXT2));
}


void RawView::container1Clicked(int8_t value)
{
	selection=value;
	int i=0;
	decPoint=0;
	incDecPoint=0;
	negFlag=0;
	len=0;
	tempbuf[7]={0};
	tempValue=0.0;

	switch(value)
	{





	case 0:
		{
			settingsindx=0;
			keyboard.setVisible(true);  //show keyboard
		    keyboard.invalidate();
		    INACoilDriverCurrent.setVisible(false);
		    INACoilDriverCurrent.invalidate();
		    INACoilCurrent.setVisible(false);
		    INACoilCurrent.invalidate();
		    INASensorCurrent.setVisible(false);
			INASensorCurrent.invalidate();
		    dynamicGraph1.setVisible(false);
		    dynamicGraph1.invalidate();
		    textArea5.setVisible(false);
		    textArea5.invalidate();
		    image1.setVisible(false);
		    image1.invalidate();

			upButton.setVisible(true);
			upButton.invalidate();
			downButton.setVisible(true);
			downButton.invalidate();
			coilSet.setPosition(108, 6, 303, 30);
			coilSet.invalidate();
			coilSet.setVisible(true);
			coilSet.invalidate();
			biasSet.setVisible(false);
			biasSet.invalidate();
			rmsVal0.setPosition(20, 261, 303, 30);
			rmsVal0.invalidate();
			PGASet.setVisible(false);
			PGASet.invalidate();




			break;
		}
		case 1:
		{
			settingsindx=1;
			keyboard.setVisible(true);  //show keyboard
		    keyboard.invalidate();
		    INACoilDriverCurrent.setVisible(false);
		    INACoilDriverCurrent.invalidate();
		    INACoilCurrent.setVisible(false);
		    INACoilCurrent.invalidate();
		    INASensorCurrent.setVisible(false);
			INASensorCurrent.invalidate();
		    dynamicGraph1.setVisible(false);
		    dynamicGraph1.invalidate();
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
			biasSet.setPosition(108, 6, 303, 30);
			biasSet.invalidate();
			biasSet.setVisible(true);
			biasSet.invalidate();
			rmsVal0.setPosition(20, 261, 303, 30);
			rmsVal0.invalidate();
			PGASet.setVisible(false);
			PGASet.invalidate();





			break;
		}
		case 2:
		{
			settingsindx=2;
			keyboard.setVisible(true);  //show keyboard
		    keyboard.invalidate();
		    INACoilDriverCurrent.setVisible(false);
		    INACoilDriverCurrent.invalidate();
		    INACoilCurrent.setVisible(false);
		    INACoilCurrent.invalidate();
		    INASensorCurrent.setVisible(false);
			INASensorCurrent.invalidate();
		    dynamicGraph1.setVisible(false);
		    dynamicGraph1.invalidate();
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
			rmsVal0.setPosition(20, 261, 303, 30);
			rmsVal0.invalidate();
			PGASet.setPosition(108, 6, 303, 30);
			PGASet.invalidate();
			PGASet.setVisible(true);
			PGASet.invalidate();
			break;
		}
		case 3:
		{

			settingsindx=3;
			coilValue=0;
			presenter->SendData(4,coilValue);
			Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
			coilSet.invalidate();
			break;
		}

		case 4:
		{
			keyboard.setVisible(false);  //show keyboard
			keyboard.invalidate();
		    INACoilDriverCurrent.setVisible(true);
		    INACoilDriverCurrent.invalidate();
		    INACoilCurrent.setVisible(true);
		    INACoilCurrent.invalidate();
		    INASensorCurrent.setVisible(true);
			INASensorCurrent.invalidate();
		    dynamicGraph1.setVisible(true);
		    dynamicGraph1.invalidate();
		    textArea5.setVisible(true);
		    textArea5.invalidate();
		    image1.setVisible(true);
		    image1.invalidate();

			settingsImage.setVisible(true);
			settingsImage.invalidate();
			settingsRawContainer.setVisible(false);
			settingsRawContainer.invalidate();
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


			 rmsVal0.setVisible(true);
		     rmsVal0.invalidate();
			 MaxVal.setVisible(true);
			 MaxVal.invalidate();
				 MinVal.setVisible(true);
				 MinVal.invalidate();
				 pkpkVal.setVisible(true);
				 pkpkVal.invalidate();

					getBuffer();

					if(Unicode::strlen(settingsBuf) > 0)
				    {
			    		Unicode::strncpy(settingsTempBuffer, settingsBuf, SETTINGSTEMP_SIZE); //This works
			    		settingsTemp.invalidate();
			    		do
						{
							tempbuf[i]=(int) settingsTempBuffer[i]; //copies Buffer and converts to int
							i++;
						}
						while (settingsTempBuffer[i]!=0);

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

					switch(settingsindx)
						{
						case 0:
								{
									if (tempValue<=coilMax && tempValue>=0)
									{
										coilValue=(int)tempValue;
										presenter->SendData(4,coilValue);
										Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
										coilSet.invalidate();
									}
						break;
								}

						case 1:
								{
									if (tempValue<=biasMax && tempValue>=0)
									{
										biasValue=(int)tempValue;
										presenter->SendData(5,biasValue);
										Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
										biasSet.invalidate();
									}

						break;
								}
						}

			break;
		}

	    keyboard.clearBuffer();
	}

}


void RawView::updateEncData(uint8_t)
{
		settingsImage.setVisible(false);
		settingsImage.invalidate();
		settingsRawContainer.setVisible(true);
		settingsRawContainer.invalidate();
		settingsClicked.setVisible(false);
		settingsClicked.invalidate();
}

void RawView::upButtonClicked()
{
//	switch(selection)
//		{
//			case 0:
//			{
//				if (coilValue<coilMax) coilValue++,presenter->SendData(4,coilValue);
//				Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
//				coilSet.invalidate();
//				break;
//			}
//			case 1:
//			{
//				if (biasValue<biasMax) biasValue++,presenter->SendData(5,biasValue);
//				Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
//				biasSet.invalidate();
//				break;
//			}
//			case 2:
//			{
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

//				break;
//			}
//			case 3:
//			{
//				break;
//			}
	//	}
}

void RawView::downButtonClicked()
{
//	switch(selection)
//			{
//				case 0:
//				{
//					if (coilValue>0) coilValue--,presenter->SendData(4,coilValue);
//					Unicode::snprintf(coilSetBuffer, COILSET_SIZE, "%d", coilValue);
//					coilSet.invalidate();
//					break;
//				}
//				case 1:
//				{
//					if (biasValue>0) biasValue--,presenter->SendData(5,biasValue);
//					Unicode::snprintf(biasSetBuffer, BIASSET_SIZE, "%d", biasValue);
//					biasSet.invalidate();
//					break;
//				}
//				case 2:
//				{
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

//					break;
//				}
//				case 3:
//				{
//					break;
//				}
//			}

}


//void RawView::container2Clicked(int8_t value)
//{
//
//}
//void RawView::container3Clicked(int8_t value)  //Done
//{
//
//}





void RawView::ChangeScreen()
{
	application().gotoLineScanScreenNoTransition();
//	presenter->SendData(0,1);
}

void RawView::SendData()
{
	presenter->SendData(0,0);
}




void RawView::BytesDataRecieved(uint8_t *Value)
{
//		Unicode::snprintf(byte0Buffer, BYTE0_SIZE, "%u", (Value[4]));
//		byte0.invalidate();
//		Unicode::snprintf(byte1Buffer, BYTE1_SIZE, "%u", (Value[5]));
//		byte1.invalidate();
//		Unicode::snprintf(byte2Buffer, BYTE2_SIZE, "%u", (Value[6]));
//		byte2.invalidate();
//		Unicode::snprintf(byte3Buffer, BYTE3_SIZE, "%u", (Value[7]));
//		byte3.invalidate();

		//(uint8_t) int(RxBuf[3]));

//		sample_countSent = (Value[4] << 8) | Value[5];
		sample_countSent = (spiRxBuf[4] << 8) | spiRxBuf[5];

		Unicode::snprintf(sampleSentBuffer, SAMPLESENT_SIZE, "%i",	sample_countSent);
		sampleSent.invalidate();

}

void RawView::ADCPacketRecieved(float *ADCValues)
{
	for (int block=0; block<2;block++)
			{
//	dynamicGraph1.addDataPoint(ADCValues[block]);
						//	dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);

//							if (Auto_Int.getState()==true)
//							{
//								dynamicGraph1.setGraphRangeY(FFT_Min, FFT_Max);
//							}
//							if (Auto_Int.getState()==false)
//							{
//								dynamicGraph1.setGraphRangeY(0, 1000);
//							}
			}



	Unicode::snprintf(sampleRecBuffer, SAMPLEREC_SIZE, "%i", samples);
	sampleRec.invalidate();
	samples=samples+2;



}


void RawView::DataRecieved(float *rawADCValues)
{

//	for (int block=0; block<128;block++)
//			{
//	dynamicGraph1.addDataPoint(rawADCValues[block]);
//			}
//	Unicode::snprintfFloat(byte0Buffer, BYTE0_SIZE, "%.2f", (rawADCValues[0]));
//	byte0.invalidate();
//	Unicode::snprintfFloat(byte1Buffer, BYTE1_SIZE, "%.2f", (rawADCValues[1]));
//	byte1.invalidate();
//	Unicode::snprintfFloat(byte2Buffer, BYTE2_SIZE, "%.2f", (rawADCValues[2]));
//	byte2.invalidate();
//	Unicode::snprintfFloat(byte3Buffer, BYTE0_SIZE, "%.2f", (rawADCValues[3]));
//	byte3.invalidate();
}

void RawView::PGAup()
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
	//	Unicode::snprintf(gainSettingBuffer, GAINSETTING_SIZE, "%d", PGA_Gain_Value);
//	gainSetting.invalidate();
	//if(screenValue==1)__HAL_TIM_SET_AUTORELOAD(&htim1,200-1); // 200 for 500Khz clock

}

void RawView::PGAdown()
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
	//	Unicode::snprintf(gainSettingBuffer, GAINSETTING_SIZE, "%d", PGA_Gain_Value);
//	gainSetting.invalidate();
}

void RawView::updateADCData(ADCfloatdata* packet)
{
    // Display ADC values

	for (int block=0; block<128;block++)
				{
		dynamicGraph1.addDataPoint(packet->adcValues[block]);
			//	ADCVal[block]=(packet->adcValues[block]);
			//	dynamicGraph1.addDataPoint(ADCVal[block]);
	//	dynamicGraph1.addDataPoint(adc_values[block]);
	//	dynamicGraph1.invalidate();
				}

	dynamicGraph1.invalidate();
	Unicode::snprintfFloat(rmsVal0Buffer, RMSVAL0_SIZE, "%.2f", packet->adcValues[0]);
	rmsVal0.invalidate();
	Unicode::snprintfFloat(MinValBuffer, MINVAL_SIZE, "%.2f", packet->min);
	MinVal.invalidate();
	Unicode::snprintfFloat(MaxValBuffer, MAXVAL_SIZE, "%.2f", packet->max);
	MaxVal.invalidate();
	Unicode::snprintfFloat(pkpkValBuffer, PKPKVAL_SIZE, "%.2f", packet->pkpk);
	pkpkVal.invalidate();
//	Unicode::snprintfFloat(byte0Buffer, BYTE0_SIZE, "%.2f", packet->adcValues[0]);
//	byte0.invalidate();
//	Unicode::snprintfFloat(byte1Buffer, BYTE1_SIZE, "%.2f", packet->adcValues[1]);
//	byte1.invalidate();
	Unicode::snprintf(sampleSentBuffer, SAMPLESENT_SIZE, "%i",	packet->count);
	sampleSent.invalidate();
	Unicode::snprintf(sampleRecBuffer, SAMPLEREC_SIZE, "%i",	count);
	sampleRec.invalidate();
	count++;
}

void RawView::updateCoilDriverData(CoilDriverdata* packet)
{

	Unicode::snprintfFloat(INACoilDriverCurrentBuffer, INACOILDRIVERCURRENT_SIZE, "%.2f", packet->CoilDriverValues[0]);
	INACoilDriverCurrent.invalidate();

	if(refreshCount==100)

	{

		Unicode::snprintfFloat(INACoilCurrentBuffer, INACOILCURRENT_SIZE, "%.2f", packet->CoilDriverValues[1]);
		INACoilCurrent.invalidate();
		Unicode::snprintfFloat(INASensorCurrentBuffer, INASENSORCURRENT_SIZE, "%.2f", packet->CoilDriverValues[2]);
		INASensorCurrent.invalidate();
		refreshCount=0;
	}
	refreshCount++;
}

void RawView::getBuffer()  //new keyboard function added
{
	Unicode::UnicodeChar* buff = keyboard.getBuffer();
	Unicode::strncpy(settingsBuf, buff, Unicode::strlen(buff) + 1);
}

void RawView::setKeyboardEnt(uint8_t keyboardEnt)
{

	doneSettings();

}



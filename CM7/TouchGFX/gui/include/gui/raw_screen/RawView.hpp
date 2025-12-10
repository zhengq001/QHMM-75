#ifndef RAWVIEW_HPP
#define RAWVIEW_HPP

#include <gui_generated/raw_screen/RawViewBase.hpp>
#include <gui/raw_screen/RawPresenter.hpp>
#include <gui/common/CustomKeyboard.hpp> //Keyboard Header file

class RawView : public RawViewBase
{
public:
    RawView();
    virtual ~RawView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void container1Clicked(int8_t value);
//    virtual void container2Clicked(int8_t value);
//    virtual void container3Clicked(int8_t value);
    virtual void upButtonClicked();
    virtual void downButtonClicked();
    virtual void coilSettings();
    virtual void biasSettings();
    virtual void PGASettings();
    virtual void doneSettings();
    virtual void coilOff();

    //Data from MCI
    virtual void ADCPacketRecieved(float *ADCValues);
    virtual void DataRecieved(float *rawADCValues);
	virtual void BytesDataRecieved(uint8_t *Value);
	virtual void updateADCData(ADCfloatdata* packet);
	virtual void updateSettings();
	virtual void updateEncData(uint8_t);
	virtual void updateCoilDriverData(CoilDriverdata* packet);

    /*Data sent to MCU*/
    virtual void SendData();
	virtual void ChangeScreen();
	virtual void PGAup();
	virtual void PGAdown();

	//GUI to GUI
    virtual void setKeyboardEnt(uint8_t keyboardEnt);

	/*Data from kb*/
	 virtual void getBuffer();
protected:
	 CustomKeyboard keyboard;  //adds keyboard
};


#endif // RAWVIEW_HPP

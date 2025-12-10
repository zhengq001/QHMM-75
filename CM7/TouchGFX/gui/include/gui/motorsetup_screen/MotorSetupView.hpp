#ifndef MOTORSETUPVIEW_HPP
#define MOTORSETUPVIEW_HPP

#include <gui_generated/motorsetup_screen/MotorSetupViewBase.hpp>
#include <gui/motorsetup_screen/MotorSetupPresenter.hpp>
#include <gui/common/CustomKeyboard.hpp> //Keyboard Header file

class MotorSetupView : public MotorSetupViewBase
{
public:
    MotorSetupView();
    virtual ~MotorSetupView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
	virtual void updateCoilDriverData(CoilDriverdata* packet);
    virtual void StartXClicked();
    virtual void StartYClicked();
    virtual void StartZClicked();
    virtual void ClickedOpen();
    virtual void ClickedClosed();
 //   virtual void confirmClicked();
    virtual void setKeyboardEnt(uint8_t keyboardEnt);
    virtual void SettingsCalc(int setIndx, int i);
    virtual void MotSetButtonClicked();
    virtual void updateSettings();
    virtual void doneConfigSettings();
    virtual void coilSettings();
    virtual void biasSettings();
    virtual void PGASettings();
    virtual void upButtonClicked();
    virtual void downButtonClicked();
    virtual void resetClicked();
    virtual void zeroClicked();
    virtual void coilOff();
    virtual void motorResetScanComplete(uint8_t resetDone);
    virtual void averageSettings();
    virtual void freqSettings();
    virtual void ConfirmSafeSet();
    virtual void GotoScanSetup();

	//From MCU
    virtual void ADCDataPacketReceived(float* data, uint16_t count);

protected:
    CustomKeyboard keyboard;  //adds keyboard
};

#endif // MOTORSETUPVIEW_HPP

#ifndef SCANSETUPVIEW_HPP
#define SCANSETUPVIEW_HPP

#include <gui_generated/scansetup_screen/ScanSetupViewBase.hpp>
#include <gui/scansetup_screen/ScanSetupPresenter.hpp>
#include <gui/common/CustomKeyboard.hpp> //Keyboard Header file

class ScanSetupView : public ScanSetupViewBase
{
public:
    ScanSetupView();
    virtual ~ScanSetupView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void StartXClicked();
    virtual void EndXClicked();
    virtual void StepXClicked();
    virtual void StartYClicked();
    virtual void EndYClicked();
    virtual void StepYClicked();
    virtual void StartZClicked();
    virtual void EndZClicked();
    virtual void StepZClicked();
    virtual void xClickedOpen();
    virtual void xClickedClosed();
    virtual void yClickedOpen();
    virtual void yClickedClosed();
    virtual void zClickedOpen();
    virtual void zClickedClosed();
    virtual void setKeyboardEnt(uint8_t keyboardEnt);
    virtual void DoneSettings();
    virtual void confirmClicked();
    virtual void GridvalueCalc(int Index);
    virtual void updateSettings();
    virtual void doneConfigSettings();
    virtual void coilSettings();
    virtual void biasSettings();
    virtual void PGASettings();
    virtual void upButtonClicked();
    virtual void downButtonClicked();
    virtual void directionClicked();
    virtual void coilOff();
    virtual void motorResetScanComplete(uint8_t resetDone);
    virtual void averageSettings();

protected:
	 CustomKeyboard keyboard;  //adds keyboard
};

#endif // SCANSETUPVIEW_HPP

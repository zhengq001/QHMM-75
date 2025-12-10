#ifndef SCANSETUPPRESENTER_HPP
#define SCANSETUPPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class ScanSetupView;

class ScanSetupPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    ScanSetupPresenter(ScanSetupView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~ScanSetupPresenter() {}

    //GUI to GUI

    virtual void setKeyboardEnt(uint8_t keyboardEnt);

    //GUI to MCU

    virtual void SendGridValues(float *gridVal);
    virtual void SendData(uint8_t ID, float Value);
    virtual void Bidirectional(uint8_t biDirectionalValue);

    //From MCU
    virtual void restoreSettings(float* values);
    virtual void motorResetScanComplete(uint8_t resetDone);

private:
    ScanSetupPresenter();

    ScanSetupView& view;
};

#endif // SCANSETUPPRESENTER_HPP

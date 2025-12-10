#ifndef TWODSCANPRESENTER_HPP
#define TWODSCANPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <cstring>

using namespace touchgfx;

class TwoDScanView;

class TwoDScanPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    TwoDScanPresenter(TwoDScanView& v);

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

    virtual ~TwoDScanPresenter() {}

    //From MCU To GUI

	virtual void ADCPacketRecieved(float *ADCValues);

	virtual void motorResetScanComplete(uint8_t resetDone);

	virtual void scanTimeRemaining(float remainingScanTime);

	//From GUI to MCU

	 virtual void SendData(uint8_t ID, float Value);

	 virtual void MotorCommand(float motorID, float value, float steptime);

	 virtual void scanEndabled(uint8_t enable);

	 //GUI to GUI

	 virtual void restoreSettings(float* values);

private:
    TwoDScanPresenter();

    TwoDScanView& view;
};

#endif // TWODSCANPRESENTER_HPP

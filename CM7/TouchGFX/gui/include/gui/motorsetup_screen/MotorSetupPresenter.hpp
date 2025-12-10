#ifndef MOTORSETUPPRESENTER_HPP
#define MOTORSETUPPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class MotorSetupView;

class MotorSetupPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    MotorSetupPresenter(MotorSetupView& v);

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

    virtual ~MotorSetupPresenter() {}

    //GUI to GUI

    virtual void setKeyboardEnt(uint8_t keyboardEnt);

    //GUI to MCU

    virtual void SendData(uint8_t ID, float Value);

    virtual void MotorCommandModel(float motorID, float value, float steptime);

    //MCU to GUI

    virtual void ADCDataPacketReceived(ADCfloatdata* packet) override;
    virtual void CoilDataPacketReceived(CoilDriverdata* packet);
    virtual void restoreSettings(float* values);
    virtual void motorResetScanComplete(uint8_t resetDone);


private:
    MotorSetupPresenter();

    MotorSetupView& view;
};

#endif // MOTORSETUPPRESENTER_HPP

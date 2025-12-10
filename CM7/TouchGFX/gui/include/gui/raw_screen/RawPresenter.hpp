#ifndef RAWPRESENTER_HPP
#define RAWPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class RawView;

class RawPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    RawPresenter(RawView& v);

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

    virtual ~RawPresenter() {}

	//To GUI

    virtual void ADCPacketRecieved(float *ADCValues);

	virtual void DataRecieved(float *rawADCValues);

    virtual void BytesDataRecieved(uint8_t *Value);

    virtual void ADCDataPacketReceived(ADCfloatdata* packet);

    virtual void CoilDataPacketReceived(CoilDriverdata* packet);

    virtual void endoderDataReceived(uint8_t encVal);

    //GUI to GUI

    virtual void setKeyboardEnt(uint8_t keyboardEnt);



    //From GUI

    virtual void SendData(uint8_t ID, uint8_t Value);

private:
    RawPresenter();

    RawView& view;
};

#endif // RAWPRESENTER_HPP

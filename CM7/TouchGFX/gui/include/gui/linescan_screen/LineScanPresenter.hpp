#ifndef LINESCANPRESENTER_HPP
#define LINESCANPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class LineScanView;

class LineScanPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    LineScanPresenter(LineScanView& v);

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

    virtual ~LineScanPresenter() {}

    //To GUI

	virtual void ADCPacketRecieved(float *ADCValues);

	virtual void DataRecieved(float *rawADCValues);

    virtual void BytesDataRecieved(uint8_t *Value);

    virtual void ADCDataPacketReceived(ADCfloatdata* packet);

    virtual void FFTDataPacketReceived(FFTfloatdata* packet);

    virtual void CoilDataPacketReceived(CoilDriverdata* packet);

    //From GUI

    virtual void SendScreenNumber(uint8_t ScreenNumber);
    virtual void SendData(uint8_t ID, uint8_t Value);
    //   virtual void SendData(uint8_t *Data);

    //GUI to GUI

    void receiveDataFromView(const float* values, int size);
    void restoreLineScanData(const float* values);

private:
    LineScanPresenter();

    LineScanView& view;
};

#endif // LINESCANPRESENTER_HPP

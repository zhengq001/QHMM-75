#include <gui/raw_screen/RawView.hpp>
#include <gui/raw_screen/RawPresenter.hpp>

RawPresenter::RawPresenter(RawView& v)
    : view(v)
{

}

void RawPresenter::activate()
{

}

void RawPresenter::deactivate()
{

}

//To GUI

void RawPresenter::ADCPacketRecieved(float *ADCValues)
{
	view.ADCPacketRecieved(ADCValues);
}

void RawPresenter::DataRecieved(float *rawADCValues)
{
	view.DataRecieved(rawADCValues);
}

void RawPresenter::BytesDataRecieved(uint8_t *Value)
{
	view.BytesDataRecieved(Value);
}

void RawPresenter::ADCDataPacketReceived(ADCfloatdata* packet)
{
    view.updateADCData(packet);
}

void RawPresenter::CoilDataPacketReceived(CoilDriverdata* packet)
{
	view.updateCoilDriverData(packet);
}

void RawPresenter::endoderDataReceived(uint8_t encVal)
{
	view.updateEncData(encVal);
}

//From GUI to GUI

void RawPresenter::setKeyboardEnt(uint8_t keyboardEnt)
{
	view.setKeyboardEnt(keyboardEnt);
}

//From GUI

void RawPresenter::SendData(uint8_t ID, uint8_t Value) //Sends Screen Number to MCU
{
	model->SendData(ID,Value);
}



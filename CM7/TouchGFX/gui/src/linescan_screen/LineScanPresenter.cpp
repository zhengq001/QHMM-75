#include <gui/linescan_screen/LineScanView.hpp>
#include <gui/linescan_screen/LineScanPresenter.hpp>

LineScanPresenter::LineScanPresenter(LineScanView& v)
    : view(v)
{

}

void LineScanPresenter::activate()
{

}

void LineScanPresenter::deactivate()
{

}

//From MCU


void LineScanPresenter::ADCPacketRecieved(float *ADCValues)
{
	view.ADCPacketRecieved(ADCValues);
}

void LineScanPresenter::DataRecieved(float *rawADCValues)
{
	view.DataRecieved(rawADCValues);
}

void LineScanPresenter::BytesDataRecieved(uint8_t *Value)
{
	view.BytesDataRecieved(Value);
}

void LineScanPresenter::ADCDataPacketReceived(ADCfloatdata* packet)
{
    view.updateADCData(packet);
}

void LineScanPresenter::FFTDataPacketReceived(FFTfloatdata* packet)
{
    view.updateFFTData(packet);
}

void LineScanPresenter::CoilDataPacketReceived(CoilDriverdata* packet)
{
	view.updateCoilDriverData(packet);
}

//To MCU

void LineScanPresenter::SendScreenNumber(uint8_t ScreenNumber) //Sends Screen Number to MCU
{
	model->SendScreenNumber(ScreenNumber);
}

void LineScanPresenter::SendData(uint8_t ID, uint8_t Value) //Sends Screen Number to MCU
{
	model->SendData(ID,Value);
}


//GUI to GUI

void LineScanPresenter::receiveDataFromView(const float* values, int size)
{
    model->storeLineScanData(values, size);
}

void LineScanPresenter::restoreLineScanData(const float* values)
{
	model->getLineScanData();
}


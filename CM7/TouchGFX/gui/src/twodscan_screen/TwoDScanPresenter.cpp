#include <gui/twodscan_screen/TwoDScanView.hpp>
#include <gui/twodscan_screen/TwoDScanPresenter.hpp>

TwoDScanPresenter::TwoDScanPresenter(TwoDScanView& v)
    : view(v)
{

}

void TwoDScanPresenter::activate()
{

}

void TwoDScanPresenter::deactivate()
{

}

//from MCU to GUI

void TwoDScanPresenter::ADCPacketRecieved(float *ADCValues)
{
	view.ADCPacketRecieved(ADCValues);
}

void TwoDScanPresenter::motorResetScanComplete(uint8_t resetDone)
{
	view.motorResetScanComplete(resetDone);
}

void TwoDScanPresenter::scanTimeRemaining(float ScanTimeRemaining)
{
	view.scanTimeRemaining(ScanTimeRemaining);
}


//From GUI To MCU

void TwoDScanPresenter::SendData(uint8_t ID, float Value) //Sends Screen Number to MCU
{
	model->SendData(ID,Value);
}

//GUI to GUI

void TwoDScanPresenter::restoreSettings(float* values)
{
    const float* modelValues = model->getSettings();
    memcpy(values, modelValues, 14 * sizeof(float));
}

void TwoDScanPresenter::MotorCommand(float motorID, float value, float steptime) //Sends Motor command to MCU
{
	model->MotorCommandModel(motorID,value,steptime);
}

void TwoDScanPresenter::scanEndabled(uint8_t enable)
{
	model->scanEndabled(enable);
}

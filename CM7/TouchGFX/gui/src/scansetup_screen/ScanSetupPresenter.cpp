#include <gui/scansetup_screen/ScanSetupView.hpp>
#include <gui/scansetup_screen/ScanSetupPresenter.hpp>

ScanSetupPresenter::ScanSetupPresenter(ScanSetupView& v)
    : view(v)
{

}

void ScanSetupPresenter::activate()
{

}

void ScanSetupPresenter::deactivate()
{

}

//From GUI to GUI

void ScanSetupPresenter::setKeyboardEnt(uint8_t keyboardEnt)
{
	view.setKeyboardEnt(keyboardEnt);
}

//From GUI to MCU

void ScanSetupPresenter::SendGridValues(float *gridVal)
{
	model->SendGridValues(gridVal);
}

void ScanSetupPresenter::SendData(uint8_t ID, float Value) //Sends Screen Number to MCU
{
	model->SendData(ID,Value);
}

void ScanSetupPresenter::Bidirectional(uint8_t biDirectionalValue) //Sends Screen Number to MCU
{
	model->Direction(biDirectionalValue);
}


//From MCU

void ScanSetupPresenter::restoreSettings(float* values)
{
    const float* modelValues = model->getSettings();
    memcpy(values, modelValues, 14 * sizeof(float));
}

void ScanSetupPresenter::motorResetScanComplete(uint8_t resetDone)
{
	view.motorResetScanComplete(resetDone);
}

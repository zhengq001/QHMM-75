#include <gui/motorsetup_screen/MotorSetupView.hpp>
#include <gui/motorsetup_screen/MotorSetupPresenter.hpp>

MotorSetupPresenter::MotorSetupPresenter(MotorSetupView& v)
    : view(v)
{

}

void MotorSetupPresenter::activate()
{

}

void MotorSetupPresenter::deactivate()
{

}

//From GUI to GUI

void MotorSetupPresenter::setKeyboardEnt(uint8_t keyboardEnt)
{
	view.setKeyboardEnt(keyboardEnt);
}



//From GUI to MCU



void MotorSetupPresenter::SendData(uint8_t ID, float Value) //Sends Screen Number to MCU
{
	model->SendData(ID,Value);
}

void MotorSetupPresenter::MotorCommandModel(float motorID, float value, float steptime) //Sends Motor command to MCU
{
	model->MotorCommandModel(motorID,value,steptime);
}

//MCU to GUI


void MotorSetupPresenter::ADCDataPacketReceived(ADCfloatdata* packet)
{
	view.ADCDataPacketReceived(packet->adcValues, packet->count);
}

void MotorSetupPresenter::CoilDataPacketReceived(CoilDriverdata* packet)
{
	view.updateCoilDriverData(packet);
}

void MotorSetupPresenter::motorResetScanComplete(uint8_t resetDone)
{
	view.motorResetScanComplete(resetDone);
}

void MotorSetupPresenter::restoreSettings(float* values)
{
    const float* modelValues = model->getSettings();
    memcpy(values, modelValues, 14 * sizeof(float));
}


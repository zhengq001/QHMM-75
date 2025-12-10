#ifndef LINESCANVIEW_HPP
#define LINESCANVIEW_HPP

#include <gui_generated/linescan_screen/LineScanViewBase.hpp>
#include <gui/linescan_screen/LineScanPresenter.hpp>

class LineScanView : public LineScanViewBase
{
public:
    LineScanView();
    virtual ~LineScanView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
	//To GUI
    virtual void DataRecieved(float *rawADCValues);
	virtual void ADCPacketRecieved(float *ADCValues);
	virtual void BytesDataRecieved(uint8_t *Value);
	virtual void updateADCData(ADCfloatdata* packet);
	virtual void updateFFTData(FFTfloatdata* packet);
	virtual void updateCoilDriverData(CoilDriverdata* packet);
	//From GUI
	virtual void ScreenNumber();
	virtual void SendData();
	virtual void StartScan();
	virtual void StopScan();
	virtual void ChangeScreen();
	virtual void PGAup();
	virtual void PGAdown();

	//From GUI to GUI
	 void sendDataToPresenter();

protected:
	// float graphValues[128]; // Array holding the last 128 values
};

#endif // LINESCANVIEW_HPP


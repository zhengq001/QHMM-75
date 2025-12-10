#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <cstdint> // Include this header for uint8_t

//struct ADCfloatdata;  // Forward declaration

class ModelListener
{
public:
    ModelListener() : model(0) {}

    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    //These are for sending data to screen
    virtual void DataRecieved(float* RxDataPacketvalues) {}
    virtual void BytesDataRecieved(uint8_t* value) {} // Ensure the correct data type
    virtual void ADCPacketRecieved(float* ADCPacketvalues) {} // Ensure the correct data type
    virtual void ADCDataPacketReceived(ADCfloatdata* packet) {}
    virtual void FFTDataPacketReceived(FFTfloatdata* packet) {}
    virtual void CoilDataPacketReceived(CoilDriverdata* packet) {}
    virtual void endoderDataReceived(uint8_t encVal) {}
    virtual void SD_FileNamesReceived(FilenamesStruct* filenamesData) {}
    virtual void setKeyboardEnt(uint8_t keyboardEnt) {}
    virtual void motorResetScanComplete(uint8_t resetDone) {}
    virtual void scanTimeRemaining(float remainingScanTime) {}

protected:
    Model* model;
};

#endif // MODELLISTENER_HPP

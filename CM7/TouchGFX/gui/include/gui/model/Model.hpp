#ifndef MODEL_HPP
#define MODEL_HPP
#include <stdint.h>
#include <main.h>

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();
    //From GUI
    void SendScreenNumber(uint8_t ScreenNumber);
    void SendData(uint8_t ID, float Value);
    void scanEndabled(uint8_t enable);
    void MotorCommandModel(float motorID, float value, float steptime);
    void SD_FileNameRequest(bool Request);
    void SD_FormatRequest(bool Request);
    void SendGridValues(float *gridVal);
    void Direction(uint8_t biDirectionalValue);


   // void SD_Write_Data (char *FileData_t);

    void SD_Write_Data (char *Filename);
    void SD_Write_Float_Values(const char* filename, float* values, size_t numValues);

    //GUI to GUI
    void storeLineScanData(const float* values, int size);

    // Functions to access data
    const float* getSettings() const;
    const float* getLineScanData() const;
    int getLineScanDataSize() const;

    // Function to write data to SD card
    void writeLineScanDataToSDCard(const char* filename);

protected:
    ModelListener* modelListener;
    //To GUI
    float RxDataPacket[Display_Points]; //This is the raw data
    float ADCPacket[2];	//This is the FFT data
    uint8_t ByteValue[10]; // Changed to pointer to uint8_t  //4 bytes for each float + 2bytes counter
    ADCfloatdata adcFloatDataPacket;
    FFTfloatdata FFTFloatDataPacket;
    CoilDriverdata CoilDriverPacket;

    //GUI to GUI
    float lineScanData[128];
     int lineScanDataSize;

    uint8_t encVal;
    FilenamesStruct filenamesData;
};

#endif // MODEL_HPP

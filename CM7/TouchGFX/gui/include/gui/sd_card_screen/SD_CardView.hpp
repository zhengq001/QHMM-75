#ifndef SD_CARDVIEW_HPP
#define SD_CARDVIEW_HPP

#include <gui_generated/sd_card_screen/SD_CardViewBase.hpp>
#include <gui/sd_card_screen/SD_CardPresenter.hpp>
#include "main.h"

class SD_CardView : public SD_CardViewBase
{
public:
    SD_CardView();
    virtual ~SD_CardView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void Format();
    virtual void New_Folder();
    virtual void New_File();
    virtual void UpdateScreen();
    virtual void SD_Write_Data();
    virtual void startScreenChangeTimer(uint32_t delay_ms);  // Delay in milliseconds
    virtual void updateFilenames(FilenamesStruct* filenamesData);

   virtual void FileListUpdateItem(Files& item, int16_t itemIndex);
   virtual void SDFormat();




protected:
 //   SD_FileData_t SD_fileData;
    virtual void handleTickEvent();  // Called every frame

private:
    uint32_t delayCounter;  // Timer counter in milliseconds
    static const int MAX_FILES = 10; // Adjust as needed
    static const int MAX_FILENAME_LENGTH = 14; // Adjust as needed

    Unicode::UnicodeChar fileNames[MAX_FILES][MAX_FILENAME_LENGTH];
    int numberOfFiles;
};


#endif // SD_CARDVIEW_HPP

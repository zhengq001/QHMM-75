#include <gui/sd_card_screen/SD_CardView.hpp>
#include <cstring>
#include <string>
//#include "main.h"

int indx=0;
int File_New=0;
Unicode::UnicodeChar nameBuf[18];  //copied contents of keyboard into nameBuf to use in this screenview

char dataBuf[50];
char name[18];

char FILE_NAME[14];
char FULL_FILE_NAME[18];
//char data_char_array[max_x];

char fileNames[6][14]; // Adjust size as needed

//extern int numpad;

SD_CardView::SD_CardView()
{

}

void SD_CardView::setupScreen()
{
//	numpad=0;
	SD_CardViewBase::setupScreen();
    SavedMsg.setVisible(false);
    SavedMsg.invalidate();

    presenter->SD_FileNameRequest(1);

}

void SD_CardView::tearDownScreen()
{
    SD_CardViewBase::tearDownScreen();
}

void SD_CardView::Format()
{
	//if(f_mkfs((TCHAR const*)SDPath, FM_ANY, 0, rtext, sizeof(rtext)) != FR_OK)
//	{
//    Error_Handler();
//	{
}

void SD_CardView::New_Folder()
{

}

void SD_CardView::New_File()
{

	File_New=1;

}

void SD_CardView::UpdateScreen()
{
	if(Unicode::strlen(nameBuf) > 0)
	{
		Unicode::strncpy(Text_Area_File_NameBuffer, nameBuf, TEXT_AREA_FILE_NAME_SIZE);
		Text_Area_File_Name.invalidate();
	}
}

void SD_CardView::SD_Write_Data()
{
	//convert the unicode chars to chars
	int i=0;
	do
	{
		name[i] = (char) nameBuf[i];
		i++;
	}while (Text_Area_File_NameBuffer[i]!=0);

	//Store data in a presentable format

	sprintf(dataBuf, "%s.csv", name);

	//send data to presenter

//	strncpy(Filename,dataBuf , 14);
//
// //     strncpy(SD_fileData.filename, "example.txt", 14);
//      SD_fileData.filename[14 - 1] = '\0';
//
//      for (int i = 0; i < 128; ++i)
//      {
//          SD_fileData.values[i] = i / 1000.0f;
//      }

	presenter->SD_Write_Data(dataBuf);

	//clear the buffers

	memset (name, '\0',TEXT_AREA_FILE_NAME_SIZE);

	Unicode::snprintf(SavedMsgBuffer, SAVEDMSG_SIZE, "%s", Text_Area_File_NameBuffer);
    SavedMsg.setVisible(true);
    SavedMsg.invalidate();
    startScreenChangeTimer(50);

}


void SD_CardView::startScreenChangeTimer(uint32_t delay_ms)
{
    delayCounter = delay_ms;  // No conversion needed as each tick is 1 ms
}

void SD_CardView::handleTickEvent()
{
    // Only decrement counter if it's greater than zero
    if (delayCounter > 0)
    {
        delayCounter--;

        // When the counter reaches zero, trigger the screen change
        if (delayCounter == 0)
        {
            application().gotoLineScanScreenNoTransition(); // Call your screen transition
        }
    }
}

void SD_CardView::updateFilenames(FilenamesStruct* filenamesData)
{
    numberOfFiles = filenamesData->numFiles;

    for (int i = 0; i < numberOfFiles; ++i)
    {
        // Convert from char* to Unicode::UnicodeChar*
        touchgfx::Unicode::fromUTF8((const uint8_t*)filenamesData->filenamesArray[i], fileNames[i], MAX_FILENAME_LENGTH);
        fileNames[i][MAX_FILENAME_LENGTH - 1] = '\0'; // Ensure null-termination
    }

    // Update the number of items in the scrollable list
    FileList.setNumberOfItems(numberOfFiles);
    FileList.invalidate();
}



void SD_CardView::FileListUpdateItem(Files& item, int16_t itemIndex)
{
    item.setItem(fileNames[itemIndex]);
}


void SD_CardView::SDFormat()
{
	// presenter->SD_FormatRequest(1);
}

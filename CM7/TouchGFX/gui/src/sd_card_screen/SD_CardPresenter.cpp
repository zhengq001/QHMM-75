#include <gui/sd_card_screen/SD_CardView.hpp>
#include <gui/sd_card_screen/SD_CardPresenter.hpp>

SD_CardPresenter::SD_CardPresenter(SD_CardView& v)
    : view(v)
{

}

void SD_CardPresenter::activate()
{

}

void SD_CardPresenter::deactivate()
{

}

//TO MCU

void SD_CardPresenter::SD_Write_Data(char *Filename)
{
	model->SD_Write_Data (Filename);
}

void SD_CardPresenter::SD_FileNameRequest(bool Request)
{
	 model->SD_FileNameRequest(Request);
}

void SD_CardPresenter::SD_FileNamesReceived(FilenamesStruct* filenamesData)
{
    view.updateFilenames(filenamesData);
}

void SD_CardPresenter::SD_FormatRequest(bool Request)
{
	model->SD_FormatRequest(Request);
}

#ifndef SD_CARDPRESENTER_HPP
#define SD_CARDPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class SD_CardView;

class SD_CardPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    SD_CardPresenter(SD_CardView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~SD_CardPresenter() {}

    //TO MCU

    virtual void SD_Write_Data (char *Filename);
    virtual void SD_FileNameRequest(bool Request);
    virtual void SD_FormatRequest(bool Request);

   //TO GUI
    virtual void SD_FileNamesReceived(FilenamesStruct* filenamesData);


private:
    SD_CardPresenter();

    SD_CardView& view;
};

#endif // SD_CARDPRESENTER_HPP

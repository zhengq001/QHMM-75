#ifndef TWODSCANVIEW_HPP
#define TWODSCANVIEW_HPP
#include <gui_generated/twodscan_screen/TwoDScanViewBase.hpp>
#include <gui/twodscan_screen/TwoDScanPresenter.hpp>
#include <touchgfx/mixins/Draggable.hpp>
#include <touchgfx/widgets/PixelDataWidget.hpp>
#include <touchgfx/widgets/Image.hpp>

class TwoDScanView : public TwoDScanViewBase
{
public:
    TwoDScanView();
    virtual ~TwoDScanView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void sizeCalculation();
    virtual void Intensity_Plot(float Value);
    virtual void Colour_Calculator(float Value);
    virtual void Recalculate_Intensity();
    virtual void Recalculate_Intensity_Experimental();
    virtual void Reset();
    virtual void startScan();
    virtual void stopScan();
    virtual void motorResetScanComplete(uint8_t resetDone);
    virtual void scanTimeRemaining(float ScanTimeRemaining);
    virtual void leftShiftClicked();
    virtual void rightShiftClicked();
    virtual void ExperimentalSetting();

 //   virtual void Intensity_Plot_Recalculated(float Value);

	//From MCU
    virtual void ADCPacketRecieved(float *ADCValues);
protected:

private:
    Draggable<PixelDataWidget> pixelDataWidget;

     uint16_t size_x;
     uint16_t size_y;


};

#endif // TWODSCANVIEW_HPP

/*
 #ifndef TWODSCANVIEW_HPP
#define TWODSCANVIEW_HPP

#include <gui_generated/twodscan_screen/TwoDScanViewBase.hpp>
#include <gui/twodscan_screen/TwoDScanPresenter.hpp>

#include <touchgfx/mixins/Draggable.hpp>
#include <touchgfx/widgets/PixelDataWidget.hpp>
#include <touchgfx/widgets/Image.hpp>

class TwoDScanView : public TwoDScanViewBase
{
public:
    TwoDScanView();
    virtual ~TwoDScanView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:

private:

    Draggable<PixelDataWidget> pixelDataWidget;

        uint16_t size;
        uint16_t size_x;
        uint16_t size_y;

};

#endif // TWODSCANVIEW_HPP

 */

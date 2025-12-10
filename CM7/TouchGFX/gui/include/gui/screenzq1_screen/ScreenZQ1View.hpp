#ifndef SCREENZQ1VIEW_HPP
#define SCREENZQ1VIEW_HPP

#include <gui_generated/screenzq1_screen/ScreenZQ1ViewBase.hpp>
#include <gui/screenzq1_screen/ScreenZQ1Presenter.hpp>

class ScreenZQ1View : public ScreenZQ1ViewBase
{
public:
    ScreenZQ1View();
    virtual ~ScreenZQ1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // SCREENZQ1VIEW_HPP

#ifndef SCREENZQ1PRESENTER_HPP
#define SCREENZQ1PRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class ScreenZQ1View;

class ScreenZQ1Presenter : public touchgfx::Presenter, public ModelListener
{
public:
    ScreenZQ1Presenter(ScreenZQ1View& v);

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

    virtual ~ScreenZQ1Presenter() {}

private:
    ScreenZQ1Presenter();

    ScreenZQ1View& view;
};

#endif // SCREENZQ1PRESENTER_HPP

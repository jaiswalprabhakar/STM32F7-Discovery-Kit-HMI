#ifndef OTPSCREENPRESENTER_HPP
#define OTPSCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class OtpScreenView;

class OtpScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    OtpScreenPresenter(OtpScreenView& v);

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

    virtual ~OtpScreenPresenter() {}

private:
    OtpScreenPresenter();

    OtpScreenView& view;
};

#endif // OTPSCREENPRESENTER_HPP

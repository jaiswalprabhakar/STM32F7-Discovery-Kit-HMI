#ifndef OTPSCREENVIEW_HPP
#define OTPSCREENVIEW_HPP

#include <gui_generated/otpscreen_screen/OtpScreenViewBase.hpp>
#include <gui/otpscreen_screen/OtpScreenPresenter.hpp>

class OtpScreenView : public OtpScreenViewBase
{
public:
    OtpScreenView();
    virtual ~OtpScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // OTPSCREENVIEW_HPP

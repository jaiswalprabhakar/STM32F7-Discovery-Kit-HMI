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

    virtual void onBtn0();
    virtual void onBtn1();
    virtual void onBtn2();
    virtual void onBtn3();
    virtual void onBtn4();
    virtual void onBtn5();
    virtual void onBtn6();
    virtual void onBtn7();
    virtual void onBtn8();
    virtual void onBtn9();
    virtual void onBtnClear();
    virtual void onBtnOk();

protected:
    char    digits[7];
    uint8_t digitCount;

    void appendDigit(char d);
    void refreshDisplay();
};

#endif // OTPSCREENVIEW_HPP
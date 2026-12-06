#include <gui/otpscreen_screen/OtpScreenView.hpp>
#include <gui/common/FrontendApplication.hpp>
#include <stdlib.h>

#include <gui/common/TotpAuth.hpp>
#include <time.h>

static const char* BIKE_TOTP_SECRET = "JBSWY3DPEHPK3PXP";

static uint64_t getCurrentUtcEpoch()
{
#ifdef SIMULATOR
    return static_cast<uint64_t>(time(NULL));
#else
    // Hardware RTC hook (replaced in Step 5 once STM32 RTC is enabled)
    return 0ULL;
#endif
}


OtpScreenView::OtpScreenView() : digitCount(0)
{
    digits[0] = '\0';
}

void OtpScreenView::setupScreen()
{
    OtpScreenViewBase::setupScreen();
    onBtnClear();
}

void OtpScreenView::tearDownScreen()
{
    OtpScreenViewBase::tearDownScreen();
}

void OtpScreenView::appendDigit(char d)
{
    if (digitCount >= 6) return;
    digits[digitCount++] = d;
    digits[digitCount] = '\0';
    refreshDisplay();

    // Auto-check as soon as 6 digits are entered
    if (digitCount == 6)
    {
        onBtnOk();
    }
}

void OtpScreenView::refreshDisplay()
{
    char formatted[16];
    int pos = 0;
    for (int i = 0; i < 6; ++i)
    {
        formatted[pos++] = (i < digitCount) ? digits[i] : '_';
        if (i < 5) formatted[pos++] = ' ';
    }
    formatted[pos] = '\0';

    Unicode::strncpy(txtOtpDisplayBuffer, formatted, TXTOTPDISPLAY_SIZE);
    txtOtpDisplay.invalidate();
}

void OtpScreenView::onBtnClear()
{
    digitCount = 0;
    digits[0] = '\0';
    refreshDisplay();
    Unicode::strncpy(txtOtpStatusBuffer, "Enter 6-Digit OTP", TXTOTPSTATUS_SIZE);
    txtOtpStatus.invalidate();
}

void OtpScreenView::onBtnOk()
{
    if (digitCount < 6) return;

    uint32_t enteredCode = static_cast<uint32_t>(strtoul(digits, NULL, 10));

    // Step 1 test PIN: 123456 (we will swap this 1 line for TOTP once keypad works!)
    //bool isValid = (enteredCode == 123456UL);
    bool isValid = TotpAuth::verifyBase32(BIKE_TOTP_SECRET, getCurrentUtcEpoch(), enteredCode);

    if (isValid)
    {
        application().gotoScreen1ScreenSlideTransitionEast();
    }
    else
    {
        digitCount = 0;
        digits[0] = '\0';
        refreshDisplay();
        Unicode::strncpy(txtOtpStatusBuffer, "Invalid OTP - Try Again", TXTOTPSTATUS_SIZE);
        txtOtpStatus.invalidate();
    }
}

void OtpScreenView::onBtn0() { appendDigit('0'); }
void OtpScreenView::onBtn1() { appendDigit('1'); }
void OtpScreenView::onBtn2() { appendDigit('2'); }
void OtpScreenView::onBtn3() { appendDigit('3'); }
void OtpScreenView::onBtn4() { appendDigit('4'); }
void OtpScreenView::onBtn5() { appendDigit('5'); }
void OtpScreenView::onBtn6() { appendDigit('6'); }
void OtpScreenView::onBtn7() { appendDigit('7'); }
void OtpScreenView::onBtn8() { appendDigit('8'); }
void OtpScreenView::onBtn9() { appendDigit('9'); }
#include <gui/lockscreen_screen/LockScreenView.hpp>
#include <gui/common/FrontendApplication.hpp>

LockScreenView::LockScreenView() : snappingBack(false) {}

void LockScreenView::setupScreen()
{
    LockScreenViewBase::setupScreen();
    snappingBack = false;
    sliderUnlock.setValue(0);
}
void LockScreenView::tearDownScreen()
{
    LockScreenViewBase::tearDownScreen();
}
void LockScreenView::onUnlockSliderConfirmed(int value)
{
    if (value >= 85)
    {
        application().gotoOtpScreenScreenSlideTransitionEast();
    }
    else
    {
        snappingBack = true;
    }
}

void LockScreenView::handleTickEvent()
{
    if (snappingBack)
    {
        int cur = sliderUnlock.getValue();
        int next = (cur > 8) ? (cur - 8) : 0;
        sliderUnlock.setValue(next);
        sliderUnlock.invalidate();
        if (next == 0) snappingBack = false;
    }
}
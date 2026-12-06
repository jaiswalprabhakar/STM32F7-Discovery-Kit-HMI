#ifndef LOCKSCREENVIEW_HPP
#define LOCKSCREENVIEW_HPP

#include <gui_generated/lockscreen_screen/LockScreenViewBase.hpp>
#include <gui/lockscreen_screen/LockScreenPresenter.hpp>

class LockScreenView : public LockScreenViewBase
{
public:
    LockScreenView();
    virtual ~LockScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();
    virtual void onUnlockSliderConfirmed(int value);
protected:
    bool snappingBack;
};

#endif // LOCKSCREENVIEW_HPP

#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>
#include <gui/common/BikeTelemetry.hpp>
#include <stdint.h>

class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();

    // Push fresh telemetry from Screen1Presenter
    void applyTelemetry(const BikeTelemetry& data);

    // TouchGFX Designer Flex Button interaction callbacks
    // (Safe even if you have not added the optional Flex Buttons yet)
    virtual void onLeftTurnClicked();
    virtual void onRightTurnClicked();
    virtual void onPasClicked();
    virtual void onHeadlightClicked();
    virtual void onDemoToggleClicked();

protected:
    static const uint8_t ALPHA_ON  = 255;
    static const uint8_t ALPHA_OFF = 42;

    uint32_t blinkTick;
    bool     blinkPhaseOn;
    bool     leftSignalActive;
    bool     rightSignalActive;

    // Last rendered values to avoid redundant redraws
    int16_t  lastSpeedTenths;
    int16_t  lastBattery;
    int32_t  lastPower;
    uint32_t lastOdo;
    uint16_t lastTrip;
    int8_t   lastPas;

    void updateSpeed(float speedKmh);
    void updateBattery(uint8_t percent);
    void updatePower(uint16_t watts);
    void updateOdoTrip(uint32_t odoKm, uint16_t tripKm);
    void updatePasLevel(uint8_t level);
    void updateStaticTelltales(bool phone, bool warn, bool highBeam, bool lowBeam);
    void refreshTurnSignalAlpha();
};

#endif // SCREEN1VIEW_HPP

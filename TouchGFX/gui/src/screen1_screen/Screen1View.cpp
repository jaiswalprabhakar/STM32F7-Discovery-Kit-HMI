#include <gui/screen1_screen/Screen1View.hpp>
#include <images/BitmapDatabase.hpp>

Screen1View::Screen1View()
    : blinkTick(0),
      blinkPhaseOn(true),
      leftSignalActive(false),
      rightSignalActive(false),
      lastSpeedTenths(-1),
      lastBattery(-1),
      lastPower(-1),
      lastOdo(0xFFFFFFFFu),
      lastTrip(0xFFFFu),
      lastPas(-1)
{
}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::applyTelemetry(const BikeTelemetry& data)
{
    updateSpeed(data.speedKmh);
    updateBattery(data.batteryPct);
    updatePower(data.powerWatts);
    updateOdoTrip(data.odoKm, data.tripKm);
    updatePasLevel(data.pasLevel);
    updateStaticTelltales(data.phoneConnected, data.warningActive, data.highBeam, data.lowBeam);

    if (leftSignalActive != data.turnLeft || rightSignalActive != data.turnRight)
    {
        leftSignalActive  = data.turnLeft;
        rightSignalActive = data.turnRight;
        blinkTick = 0;
        blinkPhaseOn = true;
        refreshTurnSignalAlpha();
    }
}

void Screen1View::updateSpeed(float speedKmh)
{
    if (speedKmh < 0.0f)  speedKmh = 0.0f;
    if (speedKmh > 99.9f) speedKmh = 99.9f;

    int16_t tenthsTotal = static_cast<int16_t>(speedKmh * 10.0f + 0.5f);
    if (tenthsTotal == lastSpeedTenths)
    {
        return;
    }
    lastSpeedTenths = tenthsTotal;

    int whole  = tenthsTotal / 10;
    int tenths = tenthsTotal % 10;

    Unicode::snprintf(txtSpeedIntBuffer, TXTSPEEDINT_SIZE, "%d", whole);
    Unicode::snprintf(txtSpeedDecBuffer, TXTSPEEDDEC_SIZE, ".%d", tenths);
    txtSpeedInt.invalidate();
    txtSpeedDec.invalidate();
}

void Screen1View::updateBattery(uint8_t percent)
{
    if (percent > 100) percent = 100;
    if (static_cast<int16_t>(percent) == lastBattery)
    {
        return;
    }
    lastBattery = static_cast<int16_t>(percent);

    progBattery.setValue(percent);
    Unicode::snprintf(txtBatteryBuffer, TXTBATTERY_SIZE, "%u", static_cast<unsigned int>(percent));
    txtBattery.invalidate();
}

void Screen1View::updatePower(uint16_t watts)
{
    if (static_cast<int32_t>(watts) == lastPower)
    {
        return;
    }
    lastPower = static_cast<int32_t>(watts);

    Unicode::snprintf(txtPowerBuffer, TXTPOWER_SIZE, "%u", static_cast<unsigned int>(watts));
    txtPower.invalidate();
}

void Screen1View::updateOdoTrip(uint32_t odoKm, uint16_t tripKm)
{
    if (odoKm != lastOdo)
    {
        lastOdo = odoKm;
        Unicode::snprintf(txtOdoBuffer, TXTODO_SIZE, "%u", static_cast<unsigned int>(odoKm));
        txtOdo.invalidate();
    }

    if (tripKm != lastTrip)
    {
        lastTrip = tripKm;
        Unicode::snprintf(txtTripBuffer, TXTTRIP_SIZE, "%u", static_cast<unsigned int>(tripKm));
        txtTrip.invalidate();
    }
}

void Screen1View::updatePasLevel(uint8_t level)
{
    if (level > 5) level = 5;
    if (static_cast<int8_t>(level) == lastPas)
    {
        return;
    }
    lastPas = static_cast<int8_t>(level);

    Unicode::snprintf(txtPasLevelBuffer, TXTPASLEVEL_SIZE, "%u", static_cast<unsigned int>(level));
    txtPasLevel.invalidate();

    // Swap bottom glow arch color to match assist intensity
    uint16_t arcBitmapId = BITMAP_ARC_CYAN_ID;
    if (level == 1 || level == 2)
    {
        arcBitmapId = BITMAP_ARC_GREEN_ID;
    }
    else if (level == 3)
    {
        arcBitmapId = BITMAP_ARC_AMBER_ID;
    }
    else if (level >= 4)
    {
        arcBitmapId = BITMAP_ARC_RED_ID;
    }

    imgModeArc.setBitmap(touchgfx::Bitmap(arcBitmapId));
    imgModeArc.invalidate();
}

void Screen1View::updateStaticTelltales(bool phone, bool warn, bool highBeam, bool lowBeam)
{
    const uint8_t aPhone = phone    ? ALPHA_ON : ALPHA_OFF;
    const uint8_t aWarn  = warn     ? ALPHA_ON : ALPHA_OFF;
    const uint8_t aHigh  = highBeam ? ALPHA_ON : ALPHA_OFF;
    const uint8_t aLow   = lowBeam  ? ALPHA_ON : ALPHA_OFF;

    if (imgPhone.getAlpha() != aPhone)
    {
        imgPhone.setAlpha(aPhone);
        imgPhone.invalidate();
    }
    if (imgWarning.getAlpha() != aWarn)
    {
        imgWarning.setAlpha(aWarn);
        imgWarning.invalidate();
    }
    if (imgHighBeam.getAlpha() != aHigh)
    {
        imgHighBeam.setAlpha(aHigh);
        imgHighBeam.invalidate();
    }
    if (imgLowBeam.getAlpha() != aLow)
    {
        imgLowBeam.setAlpha(aLow);
        imgLowBeam.invalidate();
    }
}

void Screen1View::refreshTurnSignalAlpha()
{
    const uint8_t aLeft  = (leftSignalActive  && blinkPhaseOn) ? ALPHA_ON : ALPHA_OFF;
    const uint8_t aRight = (rightSignalActive && blinkPhaseOn) ? ALPHA_ON : ALPHA_OFF;

    if (imgTurnLeft.getAlpha() != aLeft)
    {
        imgTurnLeft.setAlpha(aLeft);
        imgTurnLeft.invalidate();
    }
    if (imgTurnRight.getAlpha() != aRight)
    {
        imgTurnRight.setAlpha(aRight);
        imgTurnRight.invalidate();
    }
}

void Screen1View::handleTickEvent()
{
    blinkTick++;
    // Toggle turn signals every 30 ticks (~0.5 s at 60 Hz)
    if (blinkTick >= 30)
    {
        blinkTick = 0;
        blinkPhaseOn = !blinkPhaseOn;
        refreshTurnSignalAlpha();
    }
}

void Screen1View::onLeftTurnClicked()
{
    presenter->onLeftTurnPressed();
}

void Screen1View::onRightTurnClicked()
{
    presenter->onRightTurnPressed();
}

void Screen1View::onPasClicked()
{
    presenter->onPasPressed();
}

void Screen1View::onHeadlightClicked()
{
    presenter->onHeadlightPressed();
}

void Screen1View::onDemoToggleClicked()
{
    presenter->onDemoTogglePressed();
}

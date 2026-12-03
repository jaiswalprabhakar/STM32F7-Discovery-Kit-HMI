#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>
#include <math.h>

// Set to 1 for built-in animated demo; set to 0 when feeding real ESC/BMS data
#define EBIKE_START_IN_DEMO_MODE 1

#ifndef SIMULATOR
// Optional: declare a FreeRTOS queue or shared struct in main.c to feed real UART/CAN data
// extern "C" {
//     #include "main.h"
//     #include "cmsis_os.h"
// }
#endif

Model::Model()
    : modelListener(0),
      tickCount(0),
      phaseRad(0.0f),
      batFloat(36.0f),
      tripFloat(146.0f),
      headlightState(3)
{
    loadReferenceSnapshot();
#if EBIKE_START_IN_DEMO_MODE
    telemetry.demoMode = true;
    batFloat = 78.0f;
#else
    telemetry.demoMode = false;
#endif
}

void Model::loadReferenceSnapshot()
{
    telemetry.speedKmh       = 49.0f;
    telemetry.batteryPct     = 36;
    telemetry.powerWatts     = 47;
    telemetry.odoKm          = 19568;
    telemetry.tripKm         = 146;
    telemetry.pasLevel       = 5;
    telemetry.turnLeft       = true;
    telemetry.turnRight      = true;
    telemetry.phoneConnected = true;
    telemetry.warningActive  = true;
    telemetry.highBeam       = true;
    telemetry.lowBeam        = true;
    headlightState           = 3;
}

void Model::tick()
{
    tickCount++;

    if (telemetry.demoMode)
    {
        // Update simulated telemetry at ~15 Hz (every 4th 60 FPS frame)
        if ((tickCount % 4) == 0)
        {
            stepDemoSimulation();
            if (modelListener != 0)
            {
                modelListener->onTelemetryChanged(telemetry);
            }
        }
    }
    else
    {
        pollHardwareInputs();
    }
}

void Model::stepDemoSimulation()
{
    // Target cruise speed per PAS level (0..5)
    static const float pasMaxSpeed[6] = { 0.0f, 16.0f, 26.0f, 36.0f, 46.0f, 54.0f };

    phaseRad += 0.045f;
    if (phaseRad > 6.2831853f)
    {
        phaseRad -= 6.2831853f;
    }

    float maxSpd = pasMaxSpeed[telemetry.pasLevel % 6];
    float targetSpeed = 0.0f;
    if (maxSpd > 0.1f)
    {
        // Smooth wave between 30% and 100% of max PAS speed
        float wave = 0.65f + 0.35f * sinf(phaseRad);
        targetSpeed = maxSpd * wave;
    }

    // Exponential smoothing for natural acceleration/coasting
    float prevSpeed = telemetry.speedKmh;
    telemetry.speedKmh += (targetSpeed - telemetry.speedKmh) * 0.12f;
    if (telemetry.speedKmh < 0.05f)
    {
        telemetry.speedKmh = 0.0f;
    }

    // Realistic motor power: base aero/rolling load + acceleration surge
    float accel = (telemetry.speedKmh - prevSpeed) * 15.0f;
    float watts = telemetry.speedKmh * 8.5f + (accel > 0.0f ? accel * 32.0f : 0.0f);
    if (telemetry.pasLevel == 0 || telemetry.speedKmh < 0.2f)
    {
        watts = 0.0f;
    }
    if (watts > 999.0f) watts = 999.0f;
    telemetry.powerWatts = static_cast<uint16_t>(watts + 0.5f);

    // Slowly cycle battery (78% -> 12% -> reset to 95%) so fill bar & low-bat warning are visible
    batFloat -= 0.06f;
    if (batFloat < 12.0f)
    {
        batFloat = 95.0f;
    }
    telemetry.batteryPct = static_cast<uint8_t>(batFloat + 0.5f);

    // Trigger warning triangle automatically when battery drops below 20%
    telemetry.warningActive = (telemetry.batteryPct < 20);

    // Accumulate trip & ODO distance (accelerated slightly for demo visibility)
    float deltaKm = (telemetry.speedKmh / 3600.0f) * 4.0f;
    uint16_t prevTripInt = static_cast<uint16_t>(tripFloat);
    tripFloat += deltaKm;
    uint16_t newTripInt = static_cast<uint16_t>(tripFloat);
    if (newTripInt > prevTripInt)
    {
        telemetry.tripKm = newTripInt;
        telemetry.odoKm += (newTripInt - prevTripInt);
    }
}

void Model::pollHardwareInputs()
{
#ifndef SIMULATOR
    // --- Real Hardware Integration Hook (STM32F769I-DISCO) ---
    // Example: Poll a FreeRTOS queue filled by your UART/CAN motor-controller task:
    //
    // BikeTelemetry rx;
    // if (osMessageQueueGet(telemetryQueueHandle, &rx, NULL, 0) == osOK)
    // {
    //     telemetry = rx;
    //     if (modelListener != 0)
    //     {
    //         modelListener->onTelemetryChanged(telemetry);
    //     }
    // }
#endif
}

void Model::toggleLeftIndicator()
{
    telemetry.turnLeft = !telemetry.turnLeft;
    if (telemetry.turnLeft)
    {
        telemetry.turnRight = false;
    }
    if (modelListener != 0)
    {
        modelListener->onTelemetryChanged(telemetry);
    }
}

void Model::toggleRightIndicator()
{
    telemetry.turnRight = !telemetry.turnRight;
    if (telemetry.turnRight)
    {
        telemetry.turnLeft = false;
    }
    if (modelListener != 0)
    {
        modelListener->onTelemetryChanged(telemetry);
    }
}

void Model::cyclePasLevel()
{
    telemetry.pasLevel = (telemetry.pasLevel + 1) % 6;
    if (modelListener != 0)
    {
        modelListener->onTelemetryChanged(telemetry);
    }
}

void Model::toggleHeadlights()
{
    headlightState = (headlightState + 1) % 4;
    telemetry.lowBeam  = (headlightState == 1 || headlightState == 3);
    telemetry.highBeam = (headlightState == 2 || headlightState == 3);
    if (modelListener != 0)
    {
        modelListener->onTelemetryChanged(telemetry);
    }
}

void Model::toggleDemoMode()
{
    telemetry.demoMode = !telemetry.demoMode;
    if (!telemetry.demoMode)
    {
        // Pause demo at the exact reference screenshot values for visual inspection
        loadReferenceSnapshot();
        telemetry.demoMode = false;
    }
    if (modelListener != 0)
    {
        modelListener->onTelemetryChanged(telemetry);
    }
}

#ifndef BIKETELEMETRY_HPP
#define BIKETELEMETRY_HPP

#include <stdint.h>

struct BikeTelemetry
{
    float    speedKmh;       // 0.0 - 99.9 km/h
    uint8_t  batteryPct;     // 0 - 100 %
    uint16_t powerWatts;     // 0 - 9999 W
    uint32_t odoKm;          // Total odometer (km)
    uint16_t tripKm;         // Trip odometer (km)
    uint8_t  pasLevel;       // Pedal Assist System level (0 - 5)

    bool     turnLeft;       // Left turn signal active
    bool     turnRight;      // Right turn signal active
    bool     phoneConnected; // BLE / smartphone connected
    bool     warningActive;  // Fault / low battery warning
    bool     highBeam;       // High beam headlight on
    bool     lowBeam;        // Low beam headlight on
    bool     demoMode;       // true = animated demo, false = static / HW data
};

#endif // BIKETELEMETRY_HPP

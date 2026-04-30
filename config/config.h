#pragma once
#include <cmath>

namespace calculate_firing_angle 
{   
    // config: Default values
    inline static double gravitationalAcceleration    = 9.80665;              // Gravity m/s^2 (depends on equator)
    inline static double projectileMassKG             = 0.001;                // 1 gram
    inline static double LaunchKineticEnergy          = 0.022;                // Joules
    inline static double Humidity                     = 50.0;
    inline static double targetDistanceM              = 1;                    // 1m
    inline static double projectileDiameter           = 0.005;
    inline static double projectileVolumeM3           = 6.545e-8;
    inline static double projectileAreaM2             = 1.963e-5;
    inline static double startAltitudeMeters          = 0.0001;
    inline static double showGraph                    = 0.0;   
    inline static double maxDeltaTime                 = 0.0001;

    // Reference: calculateAirResistanceRKF45.h
    inline static constexpr double safetyValues       = 0.84;
    inline static constexpr double minDeltaTime       = 1e-8;
}

namespace simulator
{
    inline static float physicsScale                  = 100;
}
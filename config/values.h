#pragma once
#include <cmath>

#include "config.h"

namespace calculate_firing_angle 
{ 
    // A list of constants
    inline static constexpr double PI                           = 3.141592653589793;
    inline static constexpr double earthRotationRPM             = 0.000696345770631676;

    // Reference : getSpeedOfSoundAtHeight.h    
    inline static constexpr double temperatureLapseRate         = 0.0065;               // Temp drop per meter
    inline static constexpr double adiabaticIndex               = 1.4;                  // For air
    inline static constexpr double gasConstantDryAir            = 287.058;
    
    // Constants for Sea Level
    // Reference: getDensityAtAltitude.h
    inline static constexpr double seaLevelPressurePascals      = 101325.0;
    inline static constexpr double seaLevelTemperatureKelvin    = 288.15;               // 15 degree Celsius
    inline static constexpr double gasConstantWaterVapor        = 461.5;
    inline static const     double pressureExponent             = (gravitationalAcceleration * 0.0289644) / (gasConstantDryAir * temperatureLapseRate);

    // Constants for Sutherland's Law
    // Reference : getViscosityAtAltitude.h
    inline static constexpr double referenceViscosity           = 1.827e-5;             // Viscosity at sea level (Pa·s)
    inline static constexpr double referenceTemperature         = 291.15;               // Reference temp (Kelvin)
    inline static constexpr double sutherlandConstant           = 120.0;                // Constant for air

    // Reference: getAirHumidity.h
    inline static constexpr double scaleHeightForHumidity       = 2000.0;               // Humidity halves roughly every 2km

    // Reference: RKF45.h
    inline static constexpr double universalGravitationalConstant = 6.67430e-11;
    inline static constexpr double earthMass                    = 5.972e24;
    inline static constexpr double earthMeanRadius              = 6371000.0;
}




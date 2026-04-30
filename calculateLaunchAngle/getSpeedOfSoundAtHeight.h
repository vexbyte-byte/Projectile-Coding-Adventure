#pragma once
#include <cmath>

// -- self made module -- //
#include "../config/values.h"

namespace calculate_firing_angle
{
    double getSpeedOfSoundAtHeight(double currentHeightMeters)
    {
        double localTemperature = seaLevelTemperatureKelvin - (temperatureLapseRate * currentHeightMeters);
        
        // Formula: Square root of (gamma * R * T)
        return std::sqrt(adiabaticIndex * gasConstantDryAir * localTemperature);
    }
}
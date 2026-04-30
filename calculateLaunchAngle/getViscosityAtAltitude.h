#pragma once
#include <cmath>

namespace calculate_firing_angle
{
    double getViscosityAtAltitude(double currentHeightMeters)
    {
        // 1. Calculate local temperature at this height
        double localTemperatureKelvin = seaLevelTemperatureKelvin - (temperatureLapseRate * currentHeightMeters);

        // 2. Sutherland's Law Formula
        // This calculates how "sticky" the air is as it cools down
        double viscosityNumerator = std::pow(localTemperatureKelvin / referenceTemperature, 1.5) * (referenceTemperature + sutherlandConstant);
        double viscosityDenominator = localTemperatureKelvin + sutherlandConstant;
        
        double currentAirViscosity = referenceViscosity * (viscosityNumerator / viscosityDenominator);

        return currentAirViscosity;
    }

}
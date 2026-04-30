#pragma once
#include <cmath>

namespace calculate_firing_angle
{    
    double getDensityAtAltitude(double altitudeMeters, double humidityPercentage)
    {
        // 1. Calculate Temperature at this height
        // Formula : T(h) = T0 ​− Lh
        double currentTemperatureKelvin = seaLevelTemperatureKelvin - (temperatureLapseRate * altitudeMeters);

        // 2. Calculate Pressure at this height
        // This is the Barometric Formula
        // pressureExponent is approximately 5.255881094402788
        double currentPressurePascals   = seaLevelPressurePascals * std::pow((currentTemperatureKelvin / seaLevelTemperatureKelvin), pressureExponent);

        // 3. Account for Humidity
        // We calculate "Saturation Vapor Pressure"
        double saturationVaporPressure  = 6.1078 * std::pow(10, (7.5 * (currentTemperatureKelvin - 273.15) / (currentTemperatureKelvin - 35.85)));
        double actualVaporPressure      = (humidityPercentage / 100.0) * saturationVaporPressure * 100.0; // Convert to Pascals
        double partialPressureDryAir    = currentPressurePascals - actualVaporPressure;

        // 4. Final Density Calculation (The "Air Mix")
        double densityDryAir            = partialPressureDryAir / (gasConstantDryAir * currentTemperatureKelvin);
        double densityWaterVapor        = actualVaporPressure   / (gasConstantWaterVapor * currentTemperatureKelvin);

        return densityDryAir + densityWaterVapor;
    }
}
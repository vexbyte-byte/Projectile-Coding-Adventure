#pragma once
#include <cmath>

namespace calculate_firing_angle
{
    double getAirHumidityAtHeight(double currentHeightMeters, double seaLevelHumidityPercentage)
    {
        // In the Troposphere (where your projectile is), humidity generally 
        // decreases as you go up because the air gets colder and thinner.

        // Calculate the local Humidity
        // This formula ensures that as currentHeightMeters goes up, the humidity 
        // percentage naturally tapers off.

        // Formula : \phi(h) = \phi_0 \cdot e^{ -h / H }
        double currentHumidityPercentage = seaLevelHumidityPercentage * std::exp(-currentHeightMeters / scaleHeightForHumidity);

        // 3. Safety Clamp
        // Humidity can't be more than 100% or less than 0.1% (there's always a tiny bit of vapor)
        if (currentHumidityPercentage > 100.0) return 100.0;
        if (currentHumidityPercentage < 0.1) return 0.1;

        return currentHumidityPercentage;
    }

}
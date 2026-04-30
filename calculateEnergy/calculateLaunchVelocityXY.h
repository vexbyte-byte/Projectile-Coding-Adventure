#pragma once
#include <cmath>

// -- self made modules -- //
#include "../config/values.h"

namespace calculate_firing_angle
{
    double calculateUpwardVelocity(double LaunchAngle, double totalLaunchVelocity)
    {
        double theta                       = LaunchAngle * (PI / 180.0);
        double upwardVelocityPercentage    = std::sin(theta);
        double upwardVelocityTotal         = totalLaunchVelocity * upwardVelocityPercentage;
        return upwardVelocityTotal;
    }

    double calculateFowardVelocity(double LaunchAngle, double totalLaunchVelocity)
    {
        double theta                       = LaunchAngle * (PI / 180.0);
        double fowardVelocityPercentage    = std::cos(theta);
        double fowardVelocityTotal         = totalLaunchVelocity * fowardVelocityPercentage;
        return fowardVelocityTotal;
    }

    // Returns final velocity
    static double calculateLaunchVelocity(double TotalKineticEnergy) 
    {
        // KINETIC ENERGY: 1/2 MV²
        // velocity = sqrt[2(kinetic energy / mass)]
        return std::sqrt(2 * TotalKineticEnergy / projectileMassKG);
    }
}

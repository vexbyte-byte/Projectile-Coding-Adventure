#pragma once
#include <cmath>

// -- self made module -- //
#include "../config/values.h"

namespace calculate_firing_angle
{
    double calculateUpwardKineticEnergy(double LaunchAngle, double totalLaunchKineticEnergy)
    {
        double theta                          = LaunchAngle * (PI / 180.0);
        double upwardKineticEnergyPercentage  = std::sin(theta);
        double upwardKineticEnergyTotal       = totalLaunchKineticEnergy * (upwardKineticEnergyPercentage * upwardKineticEnergyPercentage);
        return upwardKineticEnergyTotal;
    }

    double calculateFowardKineticEnergy(double LaunchAngle, double totalLaunchKineticEnergy)
    {
        double theta                          = LaunchAngle * (PI / 180.0);
        double fowardKineticEnergyPercentage  = std::cos(theta);
        double fowardKineticEnergyTotal       = totalLaunchKineticEnergy * (fowardKineticEnergyPercentage * fowardKineticEnergyPercentage);
        return fowardKineticEnergyTotal;
    }
}
    
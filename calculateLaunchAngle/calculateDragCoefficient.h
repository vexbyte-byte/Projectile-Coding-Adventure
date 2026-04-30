#pragma once
#include <cmath>

namespace calculate_firing_angle
{
    double calculateDragCoefficient(double ReynoldsNumber)
    {
        // If the projectile isn't moving, there is no drag
        if (ReynoldsNumber <= 0.0) return 0.0;

        // This is a high-precision approximation for a sphere's drag
        // It covers everything from slow (laminar) to fast (turbulent) flow
        double CoefficientDrag = (24.0 / ReynoldsNumber) + 
            (2.6 * (ReynoldsNumber / 5.0) / (1.0 + std::pow(ReynoldsNumber / 5.0, 1.52))) + 
            (0.411 * std::pow(ReynoldsNumber / 263000.0, -7.94) / (1.0 + std::pow(ReynoldsNumber / 263000.0, -8.0))) + 
            (0.25 * (ReynoldsNumber / 1000000.0) / (1.0 + (ReynoldsNumber / 1000000.0)));

        return CoefficientDrag;
    }
}
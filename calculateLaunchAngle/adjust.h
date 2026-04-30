#pragma once
#include <iostream>

// -- self built module -- //
#include "calculateAirResistanceRKF45.h"
#include "../calculateEnergy/calculateLaunchVelocityXY.h"
#include "../calculateEnergy/calculateLaunchKineticEnergyXY.h"
#include "RKF45.h"
#include "calculateAirResistanceRKF45.h"
#include "../simulation/window.h"

namespace calculate_firing_angle
{
    void adjustAngle(double targetDistance, double launchVelocity, double LaunchKineticEnergy) 
    {        
        double lowAngle    = 0.0;
        double highAngle   = 90.0;
        double foundAngle  = 0.0;

        double currentDt   = 0.001; // Starting guess: 1ms
        double tolerance   = 1e-6;  // NASA-tier precision (1 micron)

        // This loop finds the angle in ~100 steps
        for (int iteration = 0; iteration < 300; iteration++) 
        {
            foundAngle = (lowAngle + highAngle) / 2.0;

            // --- THE INITIALIZATION (Crucial!) ---
            ProjectileState state       = initializeProjectile(foundAngle, launchVelocity);
            state.altitudeMeters        = 0.0;
            state.forwardDistanceMeters = 0.0;
            
            // Convert angle to Radians and set the velocities
            state.forwardVelocity = calculateFowardVelocity(foundAngle, launchVelocity);
            state.upwardVelocity  = calculateUpwardVelocity(foundAngle, launchVelocity);

            // --- THE SIMULATION ---
            while (state.altitudeMeters >= 0) 
            {
                updateRKF45(state, currentDt, 0.00001, false, foundAngle); // 1e-5 tolerance
            }

            // --- THE OUTPUT/ADJUSTMENT ---
            double resultDistance               = state.forwardDistanceMeters;

            double LaunchKineticEnergyUpward    = calculateUpwardKineticEnergy(foundAngle, LaunchKineticEnergy);
            double LaunchKineticEnergyFoward    = calculateFowardKineticEnergy(foundAngle, LaunchKineticEnergy);

            double LaunchVelocityUpward         = calculateUpwardVelocity(foundAngle, launchVelocity);
            double LaunchVelocityFoward         = calculateFowardVelocity(foundAngle, launchVelocity);
            
            std::cout << "Trial                    : " << iteration                                     << std::endl;
            std::cout << std::string(50, '-')                                                           << std::endl;
            std::cout << "Launch Angle             : " << foundAngle                    << " Degrees"   << std::endl;
            std::cout << "Total Kinetic Energy     : " << LaunchKineticEnergy           << " Joules"    << std::endl;
            std::cout << "Final Launch Velocity    : " << launchVelocity                << " m/s"       << std::endl;
            std::cout << "Kinetic Energy Upward    : " << LaunchKineticEnergyUpward     << " Joules"    << std::endl;
            std::cout << "Kinetic Energy Foward    : " << LaunchKineticEnergyFoward     << " Joules"    << std::endl;
            std::cout << "Velocity Upward          : " << LaunchVelocityUpward          << " m/s"       << std::endl;
            std::cout << "Velocity Foward          : " << LaunchVelocityFoward          << " m/s"       << std::endl;
            std::cout << "Landed at (Distance)     : " << resultDistance                << " m"         << std::endl;
            std::cout << "\n\n"                                                                         << std::endl;

            if (std::abs(targetDistance - resultDistance) < 0.0001) 
            {
                std::cout << "SUCCESS! Final Angle: " << foundAngle << std::endl;
                updateRKF45(state, currentDt, 0.00001, true, foundAngle); // 1e-5 tolerance
                break;
            }

            // Logic: If we hit too far, increase angle (for high arcs)
            // or decrease (for low arcs). Let's assume high arc:
            if (resultDistance > targetDistance) 
            {
                lowAngle  = foundAngle; 
            } else {
                highAngle = foundAngle;
            }
        }
    }

}

#pragma once
#include <iostream>
#include <map>
#include <string>
#include <stdexcept>
#include <iomanip>

// -- self made modules -- //
#include "../calculateEnergy/calculateLaunchVelocityXY.h"
#include "../calculateLaunchAngle/adjust.h"
#include "values.h"
#include "config.h"

namespace calculate_firing_angle
{
    void showHelpCommands()
    {
        std::cout << "\nBallistic Solver Utility - CLI Help\n";
        std::cout << "+--------------------------------+------------------------------------------+----------------------------+" << std::endl;
        std::cout << "| Flag                           | Meaning                                  | Default Value (If Not Set) |" << std::endl;
        std::cout << "+--------------------------------+------------------------------------------+----------------------------+" << std::endl;
        std::cout << "| --ProjectileMass=              | Projectile Mass in KG                    | 0.001                      |" << std::endl;
        std::cout << "| --LaunchKineticEnergyJoules=   | Total Launch Kinetic Energy in Joules    | 0.022                      |" << std::endl;
        std::cout << "| --TargetDistance=              | Distance Targeted in Meters              | 1.0                        |" << std::endl;
        std::cout << "| --Humidity=                    | Humidity in Percentage                   | 50.0                       |" << std::endl;
        std::cout << "| --GravitationalAcceleration=   | Gravitational Acceleration in m/s2       | 9.80665                    |" << std::endl;
        std::cout << "| --ProjectileDiameter=          | Projectile Diameter in Meters            | 0.005                      |" << std::endl;
        std::cout << "| --ProjectileVolumeM3=          | Volume of Projectile in Cubic Meters     | 6.545e-8                   |" << std::endl;
        std::cout << "| --ProjectileAreaM2=            | Area of Projectile in Square Meters      | 1.963e-5                   |" << std::endl;
        std::cout << "| --StartAltitudeMeters=         | Altitude of Start Position in meters     | 0.0001                     |" << std::endl;
        std::cout << "| --MaxDeltaTime=                | Maximum Delta Time in Seconds            | 0.0001                     |" << std::endl;
        std::cout << "| --GraphSizeMultiplier=         | Scale Multiplier of Graph                | 100                        |" << std::endl;
        std::cout << "| --ShowGraph=                   | Projectile Motion Visualization (Pop-Up) | false                      |" << std::endl;
        std::cout << "+--------------------------------+------------------------------------------+----------------------------+" << std::endl;
    }

    int filterArguments(int argc, char* argv[]) 
    {
        if (argc == 1)
        {
            std::cout << "No Arguments parsed, use --help to see a list of commands." << std::endl;
            return 1;
        }

        std::map<std::string, double*> flagMap = {
            {"--ProjectileMass=",            &projectileMassKG},
            {"--LaunchKineticEnergyJoules=", &LaunchKineticEnergy},
            {"--TargetDistance=",            &targetDistanceM},
            {"--Humidity=",                  &Humidity},
            {"--GravitationalAcceleration=", &gravitationalAcceleration},
            {"--ProjectileDiameter=",        &projectileDiameter},
            {"--ProjectileVolumeM3=",        &projectileVolumeM3},
            {"--ProjectileAreaM2=",          &projectileAreaM2},
            {"--StartAltitudeMeters=",       &startAltitudeMeters},
            {"--MaxDeltaTime=",              &maxDeltaTime}
        };

        for (int i = 1; i < argc; ++i) 
        {
            std::string arg = argv[i];

            if (arg == "--help") {
                showHelpCommands();
                return 1; 
            }

            if (arg.find("--GraphSizeMultiplier=") == 0) // Check if it starts with this flag
            {
                simulator::physicsScale = std::stod(arg.substr(22)); 
                continue;
            }

            // Handle Boolean Toggle
            if (arg.find("--ShowGraph=") == 0) {
                std::string val = arg.substr(12);
                showGraph = (val == "true" || val == "1");
                continue;
            }

            // Altitude Safety
            if (arg == "--StartAltitudeMeters=0") {
                startAltitudeMeters = 0.0001;
                continue;
            }

            // Map-based Numerical Flags
            for (auto const& [flag, varPtr] : flagMap) {
                if (arg.find(flag) == 0) {
                    try {
                        *varPtr = std::stod(arg.substr(flag.length()));
                    } catch (...) {
                        std::cerr << "[!] Error: Invalid numeric value for " << flag << std::endl;
                        return 1; 
                    }
                }
            }
        }

        // Calculation Trigger
        double velocity = calculateLaunchVelocity(LaunchKineticEnergy);
        adjustAngle(targetDistanceM, velocity, LaunchKineticEnergy);
        
        return 0;
    }
}
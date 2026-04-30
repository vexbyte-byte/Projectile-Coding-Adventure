#pragma once

namespace calculate_firing_angle 
{
    struct ProjectileState
    {
        double seaLevelHumidity;
        // Environment (These change with altitude)
        double currentAirDensity;           // kg/m^3
        double currentAirViscosity;         // How "thick" the air is
        double currentGravity;              // m/s^2

        // Geometry (These stay constant)
        double projectileMassKG;            // 0.001 for 1 gram
        double projectileVolumeM3;          // For buoyancy
        double projectileAreaM2;            // For air resistance
        double dragCoefficient;             // Calculated based on shape/speed
        double projectileDiameter;

        // Motion
        double altitudeMeters;              // Height above ground
        double forwardDistanceMeters;       // Distance traveled
        double upwardVelocity;              // m/s
        double forwardVelocity;             // m/s
        
        // Forces (The "Results" of our calculation)
        double forceGravity;
        double forceDragUpward;
        double forceDragForward;
        double forceBuoyancy;
        double forceCoriolis;
    };

    // A helper struct to hold the "Delta" (changes)
    struct Derivatives {
        double dAltitude;
        double dForwardDistance;
        double dUpwardVelocity;
        double dForwardVelocity;
    };
}
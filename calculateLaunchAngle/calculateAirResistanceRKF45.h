#pragma once
#include <cmath>
#include <algorithm>

// -- self made modules -- //
#include "RKF45.h"
#include "getAirHumidityAtHeight.h"
#include "getDensityAtAltitude.h"
#include "getViscosityAtAltitude.h"
#include "calculateDragCoefficient.h"
#include "../config/values.h"
#include "../config/config.h"
#include "../calculateEnergy/calculateLaunchVelocityXY.h"
#include "../simulation/window.h"

namespace calculate_firing_angle
{
    // --- 1. DERIVATIVE MATH (Intermediate Steps) ---
    inline Derivatives operator*(double scalar, const Derivatives& derivative) 
    {
        return 
        { 
            derivative.dAltitude         * scalar, 
            derivative.dForwardDistance  * scalar, 
            derivative.dUpwardVelocity   * scalar, 
            derivative.dForwardVelocity  * scalar 
        };
    }

    inline Derivatives operator*(const Derivatives& derivative, double scalar) 
    {
        return scalar * derivative; 
    }

    inline Derivatives operator/(const Derivatives& derivative, double scalar) 
    {
        return 
        { 
            derivative.dAltitude         / scalar, 
            derivative.dForwardDistance  / scalar, 
            derivative.dUpwardVelocity   / scalar, 
            derivative.dForwardVelocity  / scalar 
        };
    }

    inline Derivatives operator+(const Derivatives& a, const Derivatives& b) 
    {
        return 
        { 
            a.dAltitude         + b.dAltitude, 
            a.dForwardDistance  + b.dForwardDistance, 
            a.dUpwardVelocity   + b.dUpwardVelocity, 
            a.dForwardVelocity  + b.dForwardVelocity 
        };
    }

    inline Derivatives operator-(const Derivatives& a, const Derivatives& b) 
    {
        return 
        { 
            a.dAltitude         - b.dAltitude, 
            a.dForwardDistance  - b.dForwardDistance, 
            a.dUpwardVelocity   - b.dUpwardVelocity, 
            a.dForwardVelocity  - b.dForwardVelocity 
        };
    }

    // --- 2. STATE MATH (The Final Result) ---
    inline ProjectileState operator+(ProjectileState state, const Derivatives& derivative) 
    {
        state.altitudeMeters        += derivative.dAltitude;
        state.forwardDistanceMeters += derivative.dForwardDistance;
        state.upwardVelocity        += derivative.dUpwardVelocity;
        state.forwardVelocity       += derivative.dForwardVelocity;
        return state;
    }

    inline ProjectileState initializeProjectile(double angleDegrees, double launchVelocity) 
    {
        ProjectileState state;
        
        // 1. PROJECTILE GEOMETRY (Crucial!)
        state.projectileMassKG      =  projectileMassKG;    // 1 gram
        state.projectileDiameter    =  projectileDiameter;  // 5mm (example)
        state.projectileVolumeM3    =  projectileVolumeM3;  // Volume of 5mm sphere
        state.projectileAreaM2      =  projectileAreaM2;    // Cross-section of 5mm sphere
        
        // 2. ENVIRONMENT
        state.seaLevelHumidity      =  Humidity;
        state.altitudeMeters        =  0.0001;              // Start slightly above 0 to avoid ground issues
        state.forwardDistanceMeters =  0.0;
        
        // 3. INITIAL VELOCITY
        state.forwardVelocity       =  calculateFowardVelocity(angleDegrees, launchVelocity);
        state.upwardVelocity        =  calculateUpwardVelocity(angleDegrees, launchVelocity);

        return state;
    }

    void updateRKF45(ProjectileState& state, double& dt, double tolerance = 1e-6, bool truth=false, double angle=45)
    {
        bool accepted = false;

        while (!accepted)
        {
            /* ---- RKF45 stages ----
            *  Pre-Calculated Weights:
            *  +-------+------------------+----------------------------+-----------------------------+
            *  | Stage | Time Offset (ai​) | Weights for 4th Order (ci​) | Weights for 5th Order (c^i​) |
            *  +-------+------------------+----------------------------+-----------------------------+
            *  |  k1   | 0                | 25/216                     | 16/135                      | 
            *  |  k2   | 1/4              | 0                          | 0                           |
            *  |  k3   | 3/8              | 1408/2565                  | 6656/12825                  |
            *  |  k4   | 12/13            | 2197/4104                  | 28561/56430                 |
            *  |  k5   | 1                | −1/5                       | −9/50                       |
            *  |  k6   | 1/2              | 0                          | 2/55                        |
            *  +-------+------------------+----------------------------+-----------------------------+
            */
            auto k1 = getDerivatives(state);
            auto k2 = getDerivatives(state + dt * (1.0/4.0) * k1);
            auto k3 = getDerivatives(state + dt * (3.0/32.0 * k1 + 9.0/32.0 * k2));

            auto k4 = getDerivatives(state + dt *
            (1932.0/2197.0      * k1
             - 7200.0/2197.0    * k2
             + 7296.0/2197.0    * k3));

            auto k5 = getDerivatives(state + dt *
            (439.0/216.0        * k1
             - 8.0              * k2
             + 3680.0/513.0     * k3
             - 845.0/4104.0     * k4));

            auto k6 = getDerivatives(state + dt *
            (-8.0/27.0          * k1
             + 2.0              * k2
             - 3544.0/2565.0    * k3
             + 1859.0/4104.0    * k4
             - 11.0/40.0        * k5));

            // ---- 4th / 5th order solutions ----
            ProjectileState y4 = state + dt *
            (25.0/216.0         * k1
             + 1408.0/2565.0    * k3
             + 2197.0/4104.0    * k4
             - 1.0/5.0          * k5);

            ProjectileState y5 = state + dt *
            (16.0/135.0         * k1
             + 6656.0/12825.0   * k3
             + 28561.0/56430.0  * k4
             - 9.0/50.0         * k5
             + 2.0/55.0         * k6);
                    
            // ---- relative error scaling ----
            auto scale = [&](double a, double b)
            {
                return std::max({1.0, std::abs(a), std::abs(b)});
            };

            double errAlt  = std::abs(y5.altitudeMeters - y4.altitudeMeters)
                            / scale(y5.altitudeMeters, state.altitudeMeters);

            double errDist = std::abs(y5.forwardDistanceMeters - y4.forwardDistanceMeters)
                            / scale(y5.forwardDistanceMeters, state.forwardDistanceMeters);

            double errVy   = std::abs(y5.upwardVelocity - y4.upwardVelocity)
                            / scale(y5.upwardVelocity, state.upwardVelocity);

            double errVx   = std::abs(y5.forwardVelocity - y4.forwardVelocity)
                            / scale(y5.forwardVelocity, state.forwardVelocity);

            double error = std::max({errAlt, errDist, errVy, errVx});

            // ---- timestep control ----
            double factor;

            // safety
            if (!std::isfinite(error) || error <= 1e-16) error = 1e-16;

            // compute factor
            double ratio = tolerance / error;
            factor = safetyValues * std::exp(0.2 * std::log(ratio));
            factor = std::clamp(factor, 0.1, 4.0);

            // proposed next step size
            double next_dt = dt * factor;
            next_dt = std::clamp(next_dt, minDeltaTime, maxDeltaTime);

            // accept step
            if (error <= tolerance || dt <= minDeltaTime)
            {
                state = y5;
                accepted = true;
            }
            dt = next_dt;

            // Draw Graph
            if (accepted && showGraph) simulator::main(state.forwardDistanceMeters, state.altitudeMeters, truth, angle, dt);
        }
    }
}
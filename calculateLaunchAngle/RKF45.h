#pragma once
#include <iostream>

// -- self made modules -- //
#include "projectileTypes.h"
#include "getAirHumidityAtHeight.h"
#include "getDensityAtAltitude.h"
#include "getViscosityAtAltitude.h"
#include "calculateAirResistanceRKF45.h"
#include "calculateDragCoefficient.h"


namespace calculate_firing_angle 
{
    Derivatives getDerivatives(const ProjectileState& state)
    {
        Derivatives derivative;

        double localHumidity        = getAirHumidityAtHeight(state.altitudeMeters, state.seaLevelHumidity);
        double density              = getDensityAtAltitude(state.altitudeMeters, localHumidity);
        double viscosity            = getViscosityAtAltitude(state.altitudeMeters);

        double velocityX            = state.forwardVelocity;
        double velocityY            = state.upwardVelocity;

        double speed                = std::sqrt(velocityX*velocityX + velocityY*velocityY);

        double current_r            = earthMeanRadius + state.altitudeMeters;
        double localGravity         = (universalGravitationalConstant * earthMass) / (current_r * current_r);

        double forceGravity         = state.projectileMassKG * localGravity;
        double forceBuoyancy        = density * state.projectileVolumeM3 * localGravity;

        double upwardAcceleration   = (forceBuoyancy - forceGravity) / state.projectileMassKG;
        double forwardAcceleration  = 0.0;

        if (speed > 1e-9)
        {
            double reynolds         = (density * speed * state.projectileDiameter) / viscosity;
            double dragCoefficient  = calculateDragCoefficient(reynolds);
            double drag             = 0.5 * density * speed * speed * dragCoefficient * state.projectileAreaM2;

            upwardAcceleration     += -(drag * (velocityY / speed)) / state.projectileMassKG;
            forwardAcceleration    += -(drag * (velocityX / speed)) / state.projectileMassKG;
        }

        derivative.dAltitude        = velocityY;
        derivative.dForwardDistance = velocityX;
        derivative.dUpwardVelocity  = upwardAcceleration;
        derivative.dForwardVelocity = forwardAcceleration;

        return derivative;
    }
}
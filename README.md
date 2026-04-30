## Technical Specifications: High-Fidelity Projectile Launcher

### Numerical Methods
*   **Solver:** Runge–Kutta–Fehlberg (RKF45).
*   **Stepping:** Adaptive timestep integration for error control and stability.

### Environmental Modeling
The simulation accounts for the following variables:
*   **Fluid Dynamics:** Air Resistance (Drag), Air Viscosity, and Drag Coefficient ($C_d$).
*   **Atmospheric Physics:** 
    *   Buoyancy (density-dependent displacement).
    *   Lapse Rate (temperature change at altitude).
    *   Relative Humidity (air density correction).
    *   Sonic Velocity ($a$) mapped to altitude/temperature.

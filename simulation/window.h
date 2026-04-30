#pragma once
#include <vector>
#include "../include/raylib.h"

// -- self made modles -- //
#include "../config/config.h"

namespace simulator {
    inline int main(float forwardDistance, float altitude, bool engineFoundAngle, double angle, double dt) 
    {
        static bool initialized     = false;
        static bool searchComplete  = false; 
        static std::vector<Vector2> trail; 
        
        if (!initialized) 
        {
            SetConfigFlags(FLAG_FULLSCREEN_MODE); 
            InitWindow(0, 0, "Ballistic Sim"); 
            SetTargetFPS(5000); 
            initialized = true;
        }

        // 1. If engine finds the angle, "Latch" the success state
        if (engineFoundAngle) searchComplete = true;

        int screenWidth     = GetScreenWidth();
        int screenHeight    = GetScreenHeight();
        float originX       = 100.0f;
        float originY       = (float)screenHeight - 100.0f;

        Vector2 projectilePos = { 
            originX + (forwardDistance * physicsScale), 
            originY - (altitude * physicsScale)
        };

        // 2. Record the point (Force it to be highlighted if searchComplete is true)
        trail.push_back(projectilePos);

        auto DrawAll = [&]() 
        {
            BeginDrawing();
            ClearBackground({40, 42, 44, 1});

            if (trail.size() >= 2) 
            {   
                for (size_t i = 1; i < trail.size() - 1; i++) 
                {   
                    if (std::abs(trail[i].x - trail[i-1].x) < 500.0f) 
                    { 
                        DrawLineEx(trail[i-1], trail[i], 2.0f, Fade(RED, 0.4f));
                    }
                }

                Vector2 secondToLast        = trail[trail.size() - 2];
                Vector2 last                = trail.back();
                
                float highlightThickness    = searchComplete ? 10.0f : 6.0f;
                Color highlightColor        = searchComplete ? GOLD : RED;
                
                DrawLineEx(secondToLast, last, highlightThickness, highlightColor);
            }

            // Draw Axes
            DrawLineEx({30, originY}, {(float)screenWidth - 30, originY}, 3.0f, WHITE);
            DrawLineEx({originX, 30}, {originX, (float)screenHeight - 30}, 3.0f, WHITE);

            // Draw Projectile
            DrawCircleV(projectilePos, searchComplete ? 12.0f : 6.0f, searchComplete ? GOLD : RED);

            // Status
            DrawText(TextFormat("X: %.2fm Y: %.2fm", forwardDistance, altitude), 120, 40, 20, LIGHTGRAY);
            DrawText(TextFormat("Current testing Angle    : %.4f degrees", angle), 120, 70, 20, LIGHTGRAY);
            DrawText(TextFormat("Current Delta Time Angle : %.4f ", dt), 120, 100, 20, LIGHTGRAY);
            
            if (searchComplete) DrawText("OPTIMAL ANGLE FOUND", 120, 130, 20, YELLOW);

            EndDrawing();
        };

        // 3. Keep drawing normally while the ball is in the air
        if (!WindowShouldClose()) DrawAll();

        // 4. THE HOLD LOOP
        if (searchComplete && altitude <= 0.0f && forwardDistance > 0.1f) 
        {
            SetTargetFPS(60); 
            while (!WindowShouldClose()) DrawAll(); 

            CloseWindow();
            exit(0);
        }

        return 0;
    }
}

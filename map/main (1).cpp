#include "raylib.h"
#include "SmartCityMap.h" 
#include "EmergencyVehicle.h"
// Pas besoin d'inclure cmath ni rlgl.h ici car ils sont inclus dans les .cpp respectifs

// --- FONCTION PRINCIPALE ---
int main(void)
{
    // --- Initialisation de Raylib ---
    const int screenWidth = 1200;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "Smart City 3D Simulation (POO)");
    SetTargetFPS(60);

    // --- Initialisation des objets POO ---
    
    // La carte gère elle-même ses constantes (GRID_SIZE, TILE_SIZE)
    SmartCityMap cityMap; 
    float mapSize = cityMap.GetMapSize(); // Taille totale (ex: 15 * 4.0 = 60.0)

    EmergencyVehicle ambulance(
        (Vector3){ TILE_SIZE * 1.5f, 0.0f, TILE_SIZE * 1.5f },
        90.0f, // Rotation initiale (vers la droite)
        8.0f,  // Vitesse de base
        mapSize
    );

    // --- BOUCLE PRINCIPALE ---
    while (!WindowShouldClose())
    {
        // ----------------------------------------------------
        // 1. MISE À JOUR (UPDATE)
        // ----------------------------------------------------
        float deltaTime = GetFrameTime();
        
        // Mise à jour de la position du véhicule et de la caméra
        ambulance.Update(deltaTime); 

        // ----------------------------------------------------
        // 2. DESSIN (DRAWING)
        // ----------------------------------------------------

        BeginDrawing();
            ClearBackground(GetColor(0xAAAAAAFF));

            BeginMode3D(ambulance.GetCamera()); 
                
                // Dessin de la carte statique (Sol, Routes, Bâtiments, Feux)
                cityMap.Draw();

                // Dessin du Véhicule d'urgence
                ambulance.Draw();

            EndMode3D();

            // ----------------------------------------------------
            // 3. DESSIN 2D (Overlay)
            // ----------------------------------------------------
            DrawFPS(10, 10);
            DrawText("Contrôles : W/S Avancer/Reculer, A/D Tourner. Caméra FIXE.", 10, screenHeight - 20, 15, BLACK);
            DrawText(TextFormat("Position: (%.2f, %.2f)", ambulance.GetPosition().x, ambulance.GetPosition().z), 10, 30, 15, BLACK);


        EndDrawing();
    }

    // --- Nettoyage ---
    CloseWindow();
    return 0;
}
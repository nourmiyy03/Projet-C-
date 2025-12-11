#include "raylib.h"
#include "NormalVehicle.h"
#include <vector>
#include <cstdlib>
#include <ctime>

int main() 
{
    // Initialisation
    InitWindow(1200, 800, "WAFAE - Véhicules Intelligents");
    Camera camera = {{0, 50, 50}, {0, 0, 0}, {0, 1, 0}, 45.0f, CAMERA_PERSPECTIVE};
    SetTargetFPS(60);
    
    // Initialisation aléatoire
    srand(time(NULL));

    // Création des véhicules
    std::vector<NormalVehicle*> vehicules;
    
    for (int i = 0; i < 6; i++) {
        float x = (rand() % 60) - 30;
        float z = (rand() % 60) - 30;
        
        // Note: Votre constructeur NormalVehicle a besoin de Vector3 pour position
        // et Vector3 pour velocity. Assurez-vous que c'est correct.
        NormalVehicle* v = new NormalVehicle({x, 1.0f, z}, {0.1f, 0, 0.1f});
        
        // Définir une destination
        float destX = (rand() % 60) - 30;
        float destZ = (rand() % 60) - 30;
        v->setDestination({destX, 1.0f, destZ});
        
        vehicules.push_back(v);
    }
    
    // Définir le premier véhicule comme contrôlé par le joueur
    if (!vehicules.empty()) {
        vehicules[0]->setPlayerControlled(true);
    }

    // Boucle principale
    while (!WindowShouldClose())
    {
        // Mise à jour de la caméra
        UpdateCamera(&camera, CAMERA_ORBITAL);
        
        // Obtenir le delta time
        float deltaTime = GetFrameTime();
        
        // CORRECTION: Le vecteur s'appelle "vehicules", pas "vehicles"
        // Et la méthode update() doit prendre deltaTime en paramètre
        for (auto* v : vehicules) {
            v->update(deltaTime);  // CORRIGÉ: ajout de deltaTime
            v->avoidObstacles();
            v->obeyTrafficRules();
            v->avoidOtherVehicles(vehicules);
            v->maintainSafeDistance(vehicules);
        }

        // Rendu
        BeginDrawing();
        ClearBackground(SKYBLUE);
        
        BeginMode3D(camera);
        
        // Dessiner l'environnement
        DrawPlane({0, 0, 0}, {100, 100}, LIGHTGRAY);
        DrawCube({0, 0.1f, 0}, 20.0f, 0.2f, 100.0f, DARKGRAY);
        DrawCube({0, 0.1f, 0}, 100.0f, 0.2f, 20.0f, DARKGRAY);
        
        // Obstacles
        DrawCube({15.0f, 1.5f, 0.0f}, 3.0f, 3.0f, 3.0f, RED);
        DrawCube({-15.0f, 1.5f, 0.0f}, 3.0f, 3.0f, 3.0f, RED);
        DrawCube({0.0f, 1.5f, 20.0f}, 3.0f, 3.0f, 3.0f, RED);
        DrawCube({0.0f, 1.5f, -20.0f}, 3.0f, 3.0f, 3.0f, RED);
        
        // Dessiner les véhicules
        for (auto* v : vehicules) {
            v->draw();  // Assurez-vous que cette méthode existe dans NormalVehicle
        }
        
        EndMode3D();
        
        // Interface
        DrawText("WAFAE - VEHICULES INTELLIGENTS", 400, 20, 24, DARKBLUE);
        DrawText("Controles: Fleches/ZQSD (voiture verte)", 420, 50, 18, GREEN);
        DrawText("Espace: Mode Auto/Manuel", 450, 80, 18, WHITE);
        DrawText("Comportements: Evitement, Distance, Pathfinding", 350, 110, 18, YELLOW);
        
        EndDrawing();
    }

    // Nettoyage
    for (auto* v : vehicules) {
        delete v;
    }
    
    CloseWindow();
    return 0;
}
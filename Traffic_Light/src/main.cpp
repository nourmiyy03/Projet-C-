#include "raylib.h"
#include "TrafficLight.h"
#include "Intersection.h"
#include <iostream>
#include <sstream>

int main() {
    std::cout << "🚦 Système Smart City - Détection Véhicules Prioritaires" << std::endl;
    
    const int screenWidth = 1000;
    const int screenHeight = 700;
    
    InitWindow(screenWidth, screenHeight, "Smart City - Détection Urgences");
    SetTargetFPS(60);//Limite à 60 FPS pour des performances stables

    Camera3D camera = { 0 };
    camera.position = (Vector3){ 15.0f, 12.0f, 15.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Intersection intersection;
    std::cout << "✅ Système avec détection initialisé" << std::endl;

    Vector3 lightPositions[4] = { 
        {-3.0f, 2.0f, -6.0f}, {3.0f, 2.0f, 6.0f},
        {-6.0f, 2.0f, 3.0f}, {6.0f, 2.0f, -3.0f}
    };

    float radius = 0.35f;
    float spacing = 1.2f;
    float simulationTime = 0.0f;

    std::cout << "🎮 Contrôles: E/D=R Priorité N/S, R/F=Priorité E/O" << std::endl;
    std::cout << "A=Ambulance N/S, Z=Pompier E/O, P=Police N/S" << std::endl;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        simulationTime += dt;

        // Contrôles priorités
        if (IsKeyPressed(KEY_E)) intersection.setPriorityDirection(true, false);
        if (IsKeyPressed(KEY_D)) intersection.setPriorityDirection(false, false);
        if (IsKeyPressed(KEY_R)) intersection.setPriorityDirection(false, true);
        if (IsKeyPressed(KEY_F)) intersection.setPriorityDirection(false, false);
        
        // Détections manuelles
        if (IsKeyPressed(KEY_A)) intersection.addVehicleDetection("NS", "AMBULANCE");
        if (IsKeyPressed(KEY_Z)) intersection.addVehicleDetection("EO", "FIRE_TRUCK");
        if (IsKeyPressed(KEY_P)) intersection.addVehicleDetection("NS", "POLICE");

        intersection.update(dt);

        BeginDrawing();
        ClearBackground(SKYBLUE);

        BeginMode3D(camera);
        DrawPlane((Vector3){0, 0, 0}, (Vector2){30, 30}, DARKGRAY);
        
        auto &lights = intersection.getLights();
        for (int i = 0; i < 4; i++) {
            Vector3 pos = lightPositions[i];
            bool isEmergency = lights[i].getPriorityMode();
            Color boxColor = isEmergency ? RED : BLACK;
            DrawCube(pos, 1.0f, 4.0f, 0.6f, boxColor);
            
            Color red = (lights[i].getState() == LightState::LIGHT_RED) ? RED : GRAY;
            Color yellow = (lights[i].getState() == LightState::LIGHT_YELLOW) ? YELLOW : GRAY;
            Color green = (lights[i].getState() == LightState::LIGHT_GREEN) ? GREEN : GRAY;

            DrawSphere((Vector3){pos.x, pos.y + spacing, pos.z + 0.4f}, radius, red);
            DrawSphere((Vector3){pos.x, pos.y, pos.z + 0.4f}, radius, yellow);
            DrawSphere((Vector3){pos.x, pos.y - spacing, pos.z + 0.4f}, radius, green);
            
            DrawCylinder((Vector3){pos.x, pos.y - 3.0f, pos.z}, 0.15f, 0.15f, 2.0f, 8, DARKGRAY);
        }
        EndMode3D();

        // Interface
        DrawText("🚨 SMART CITY - DÉTECTION VÉHICULES PRIORITAIRES", 200, 10, 20, DARKBLUE);
        
        // Section Détection
        DrawRectangle(50, 50, 900, 200, Fade(BLUE, 0.1f));
        DrawText("🔍 SYSTÈME DE DÉTECTION ACTIF", 70, 60, 18, BLUE);
        DrawText("A: 🚑 Ambulance N/S | Z: 🚒 Pompier E/O | P: 🚓 Police N/S", 90, 90, 16, BLACK);
        DrawText("Détection auto: 8 secondes | Activation auto des priorités", 90, 115, 14, DARKGREEN);
        
        auto vehicles = intersection.getDetectedVehicles();
        std::string vehiclesText = "Véhicules détectés: " + std::to_string(vehicles.size());
        DrawText(vehiclesText.c_str(), 90, 140, 16, RED);
        
        if (!vehicles.empty()) {
            int yPos = 165;
            for (const auto& vehicle : vehicles) {
                std::stringstream ss;
                ss << vehicle.type << " " << vehicle.direction << " - ETA: " << (int)vehicle.estimatedArrival << "s";
                DrawText(ss.str().c_str(), 90, yPos, 14, BLACK);
                yPos += 18;
            }
        }
        
        // Section Contrôles
        DrawRectangle(50, 270, 900, 100, Fade(GREEN, 0.1f));
        DrawText("🎮 CONTRÔLES FEUX", 70, 280, 18, DARKGREEN);
        DrawText("E: Priorité N/S | D: Normal | R: Priorité E/O | F: Normal", 90, 310, 16, BLACK);
        
        std::string priorityText = "Priorité active: " + intersection.getCurrentPriority();
        DrawText(priorityText.c_str(), 90, 340, 16, BLACK);
        
        // Section État
        DrawRectangle(50, 390, 900, 100, Fade(ORANGE, 0.1f));
        DrawText("📊 ÉTAT SYSTÈME", 70, 400, 18, ORANGE);
        
        std::string timeText = "Temps: " + std::to_string((int)simulationTime) + "s";
        DrawText(timeText.c_str(), 90, 430, 16, BLACK);
        
        if (intersection.hasActiveEmergency()) {
            DrawText("🚨 URGENCE ACTIVE - PRIORITÉ EN COURS", 90, 460, 18, RED);
        } else {
            DrawText("✅ SITUATION NORMALE - SURVEILLANCE", 90, 460, 18, DARKGREEN);
        }

        DrawText("ALA.E - SYSTÈME COMPLET DE DÉTECTION VÉHICULES", 250, 520, 18, DARKBLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
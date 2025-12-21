#include "EmergencyVehicle.h"
#include "raylib.h"
#include <cmath>
#include <iostream>
#include <algorithm>

using std::sin;
using std::cos;
using std::sqrt;

EmergencyVehicle::EmergencyVehicle(Vector3 startPosition, 
                                   EmergencyVehicleType vehicleType, 
                                   const std::string& missionName)
    : Vehicle(startPosition, {0, 0, 0}),
      type(vehicleType),
      mission(missionName),
      emergencyActive(false),
      hasDestination(false),
      emergencySpeedMultiplier(2.0f),
      sirenTimer(0.0f),
      sirenOn(false),
      currentPathIndex(0)
{
    isEmergencyVehicle = true;
    
    switch(type) {
        case EMERGENCY_AMBULANCE:
            sirenColor = RED;
            break;
        case EMERGENCY_FIRE_TRUCK:
            sirenColor = ORANGE;
            break;
        case EMERGENCY_POLICE:
            sirenColor = BLUE;
            break;
    }
    
    speed = {0, 0, 1.5f};
}

void EmergencyVehicle::update(float deltaTime) {
    if (!isActive) return;
    
    // Sirène
    if (emergencyActive) {
        sirenTimer += deltaTime;
        if (sirenTimer >= 0.2f) {
            sirenOn = !sirenOn;
            sirenTimer = 0.0f;
        }
        
        // Avance plus vite en mode urgence
        position.z += 3.0f * deltaTime;
    } else {
        Vehicle::update(deltaTime);
    }
    
    // Limites
    if (position.x < -45.0f) position.x = -45.0f;
if (position.x > 45.0f) position.x = 45.0f;
if (position.z < -45.0f) position.z = -45.0f;
if (position.z > 45.0f) position.z = 45.0f;
}

void EmergencyVehicle::draw() {
    if (!isActive) return;
    
    // Couleur selon type
    Color baseColor;
    switch(type) {
        case EMERGENCY_AMBULANCE:
            baseColor = WHITE;
            DrawCube(position, 2.5f, 1.5f, 5.0f, baseColor);
            // Croix rouge
            DrawCube((Vector3){position.x, position.y + 1.0f, position.z}, 
                     0.8f, 0.1f, 0.8f, RED);
            break;
        case EMERGENCY_FIRE_TRUCK:
            baseColor = RED;
            DrawCube(position, 2.5f, 1.5f, 5.0f, baseColor);
            break;
        case EMERGENCY_POLICE:
            baseColor = BLUE;
            DrawCube(position, 2.5f, 1.5f, 5.0f, baseColor);
            // Bande blanche
            DrawCube((Vector3){position.x, position.y + 0.3f, position.z}, 
                     2.6f, 0.1f, 5.2f, WHITE);
            break;
    }
    
    DrawCubeWires(position, 2.5f, 1.5f, 5.0f, DARKGRAY);
    
    // Sirènes
    if (emergencyActive && sirenOn) {
        DrawCube((Vector3){position.x, position.y + 1.5f, position.z}, 
                 0.5f, 0.5f, 0.5f, sirenColor);
    }
    
    // Phares
    DrawCube((Vector3){position.x + 1.0f, position.y, position.z + 2.5f}, 
             0.2f, 0.5f, 0.2f, YELLOW);
    DrawCube((Vector3){position.x - 1.0f, position.y, position.z + 2.5f}, 
             0.2f, 0.5f, 0.2f, YELLOW);
}

void EmergencyVehicle::handleInput() {
    // Vide pour l'instant
}

void EmergencyVehicle::activateEmergency(bool active) {
    emergencyActive = active;
    std::cout << "Urgence " << (active ? "activée" : "désactivée") 
              << ": " << mission << std::endl;
}

void EmergencyVehicle::setEmergencyDestination(Vector3 dest) {
    destination = dest;
    hasDestination = true;
    emergencyActive = true;
    std::cout << "Destination urgente définie" << std::endl;
}
#ifndef EMERGENCY_VEHICLE_H
#define EMERGENCY_VEHICLE_H

#include "raylib.h"

class EmergencyVehicle {
private:
    Vector3 position;
    float rotationY; 
    float speed;
    Camera3D camera; 
    float mapBoundary; // Limite de la carte (GRID_SIZE * TILE_SIZE)

    // Fonctions privées pour la logique interne
    void UpdateFollowCamera(); 
    void DrawEmergencyVehicle();

public:
    // Constructeur. mapSize est la taille totale de la map (ex: 15 * 4.0f)
    EmergencyVehicle(Vector3 startPos, float startRotation, float startSpeed, float mapSize);

    // Méthodes publiques
    void Update(float dt); 
    void Draw();
    Camera3D GetCamera() const { return camera; }
    Vector3 GetPosition() const { return position; }
};

#endif // EMERGENCY_VEHICLE_H
#include "EmergencyVehicle.h"
#include <cmath> // Pour sin/cos
#include "rlgl.h" // *** CORRECTION CRUCIALE pour rlPushMatrix/rlPopMatrix ***

// Constructeur
EmergencyVehicle::EmergencyVehicle(Vector3 startPos, float startRotation, float startSpeed, float mapSize) 
    : position(startPos), rotationY(startRotation), speed(startSpeed), mapBoundary(mapSize)
{
    // Initialisation de la caméra 
    camera = { 0 };
    camera.target = position; 
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 55.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    UpdateFollowCamera(); 
}

// Logique de la caméra suiveuse (dynamique)
void EmergencyVehicle::UpdateFollowCamera() {
    
    const float FOLLOW_DISTANCE = 15.0f;
    const float HEIGHT_OFFSET = 10.0f;
    
    camera.target = position;
    
    // La caméra doit être derrière le véhicule (angle_rotation + 180 degrés)
    float rad = (rotationY + 180.0f) * DEG2RAD; 
    
    camera.position.x = position.x + FOLLOW_DISTANCE * sin(rad);
    camera.position.y = position.y + HEIGHT_OFFSET;
    camera.position.z = position.z + FOLLOW_DISTANCE * cos(rad);
}

// Logique de mise à jour du véhicule
void EmergencyVehicle::Update(float dt) {
    
    float moveSpeed = speed * dt;
    float rotateSpeed = 120.0f * dt; 
    Vector3 oldPos = position;

    // 1. GESTION DE LA ROTATION
    if (IsKeyDown(KEY_A)) {
        rotationY -= rotateSpeed;
    }
    if (IsKeyDown(KEY_D)) {
        rotationY += rotateSpeed;
    }
    
    // 2. GESTION DU DÉPLACEMENT
    float rad = rotationY * DEG2RAD;
    float dirX = sin(rad);
    float dirZ = cos(rad);

    if (IsKeyDown(KEY_W)) {
        position.x += dirX * moveSpeed;
        position.z -= dirZ * moveSpeed; 
    }
    if (IsKeyDown(KEY_S)) {
        position.x -= dirX * moveSpeed;
        position.z += dirZ * moveSpeed;
    }
    
    // 3. VÉRIFICATION SIMPLE DES LIMITES (utilisation de mapBoundary)
    if (position.x < 0 || position.x > mapBoundary ||
        position.z < 0 || position.z > mapBoundary)
    {
        position = oldPos;
    }

    // 4. MISE À JOUR DE LA CAMÉRA
    UpdateFollowCamera();
}

// Logique de dessin du véhicule
void EmergencyVehicle::DrawEmergencyVehicle() {
    rlPushMatrix();
        rlTranslatef(position.x, position.y, position.z);
        rlRotatef(rotationY, 0.0f, 1.0f, 0.0f);
        
        // Corps de l'ambulance
        DrawCube((Vector3){0.0f, 0.3f, 0.0f}, 0.9f, 0.6f, 1.5f, RED);
        
        // Gyrophare bleu
        Vector3 lightPos = { 0.0f, 0.7f, 0.0f };
        DrawCube(lightPos, 0.2f, 0.2f, 0.2f, BLUE);
        
    rlPopMatrix();
}

void EmergencyVehicle::Draw() {
    DrawEmergencyVehicle();
}
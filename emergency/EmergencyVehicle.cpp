#include "EmergencyVehicle.h"
#include "raylib.h"
#include "rlgl.h"
#include <cmath>
#include <iostream>
#include <algorithm>

// Constructeur - CHANGE EmergencyVehicle::EmergencyType to EmergencyVehicleType
EmergencyVehicle::EmergencyVehicle(Vector3 startPosition, EmergencyVehicleType vehicleType, const std::string& missionName)
    : Vehicle(startPosition, {0, 0, 0}),  // Vitesse initiale nulle
      type(vehicleType),
      mission(missionName),
      emergencyActive(false),
      hasDestination(false),
      emergencySpeedMultiplier(2.0f),  // 2x plus rapide en urgence
      sirenTimer(0.0f),
      sirenOn(false),
      currentPathIndex(0) {
    
    // Définir la couleur selon le type de véhicule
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
    
    // Initialiser la vitesse de base
    speed = {0, 0, 1.5f};  // Avance lentement en mode normal
}

// REST OF THE FILE STAYS THE SAME, just make sure to use EmergencyVehicleType instead of EmergencyVehicle::EmergencyType
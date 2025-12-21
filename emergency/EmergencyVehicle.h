
#ifndef EMERGENCYVEHICLE_H
#define EMERGENCYVEHICLE_H

#include "Vehicle.h"
#include "EmergencyTypes.h"  // Include the shared enum
#include <string>
#include <vector>





class EmergencyVehicle : public Vehicle {
private:
    EmergencyVehicleType type;          // Type du véhicule d'urgence
    std::string mission;                // Mission en cours
    bool emergencyActive;               // Mode urgence activé
    Vector3 destination;                // Destination pour la mission
    bool hasDestination;                // Vrai si destination définie
    
    // Comportement d'urgence
    float emergencySpeedMultiplier;     // Multiplicateur de vitesse en urgence
    float sirenTimer;                   // Timer pour les sirènes
    bool sirenOn;                       // État de la sirène
    Color sirenColor;                   // Couleur de la sirène
    
    // Navigation
    std::vector<Vector3> path;          // Chemin calculé
    int currentPathIndex;               // Index actuel dans le chemin

public:
    // Constructeur
    EmergencyVehicle(Vector3 startPosition, EmergencyVehicleType vehicleType, const std::string& missionName);
    
    // Méthodes virtuelles redéfinies
    void update(float deltaTime) override;
    void draw() override;
    void handleInput() override;
    
    // Méthodes spécifiques aux véhicules d'urgence
    void activateEmergency(bool active);      // Active/désactive le mode urgence
    void setEmergencyDestination(Vector3 dest); // Définit une destination d'urgence
    
    // Getters
    bool isEmergencyActive() const { return emergencyActive; }
    EmergencyVehicleType getEmergencyType() const { return type; }
    std::string getMission() const { return mission; }
    bool getHasDestination() const { return hasDestination; }
    Vector3 getDestination() const { return destination; }
    
private:
    // Méthodes privées
    void updateSiren(float deltaTime);        // Mise à jour des effets visuels
    void calculateEmergencyPath();            // Calcule le chemin optimal
    void followPath(float deltaTime);         // Suit le chemin calculé
    void drawEmergencyLights() const;         // Dessine les lumières d'urgence
};

#endif // EMERGENCYVEHICLE_H
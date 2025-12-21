#ifndef EMERGENCYVEHICLE_H
#define EMERGENCYVEHICLE_H

#include "Vehicle.h"
#include <string>
#include <vector>

// ============================================================================
// ÉNUMÉRATION DES TYPES DE VÉHICULES D'URGENCE
// ============================================================================
enum EmergencyVehicleType {
    EMERGENCY_AMBULANCE,    // Ambulance
    EMERGENCY_FIRE_TRUCK,   // Camion de pompiers
    EMERGENCY_POLICE        // Voiture de police
};

// ============================================================================
// CLASSE EmergencyVehicle
// Description : Véhicules d'urgence (ambulance, pompiers, police)
// Hérite de : Vehicle
// ============================================================================
class EmergencyVehicle : public Vehicle {
private:
    // ========================================================================
    // ATTRIBUTS PRIVÉS
    // ========================================================================
    
    EmergencyVehicleType type;          // Type du véhicule d'urgence
    std::string mission;                // Nom de la mission en cours
    bool emergencyActive;               // Mode urgence activé (true) ou désactivé (false)
    Vector3 destination;                // Position de destination pour la mission
    bool hasDestination;                // Vrai si une destination est définie
    
    // Comportement d'urgence
    float emergencySpeedMultiplier;     // Multiplicateur de vitesse en mode urgence
    float sirenTimer;                   // Timer pour l'animation des sirènes
    bool sirenOn;                       // État de la sirène (allumée/éteinte)
    Color sirenColor;                   // Couleur des lumières d'urgence
    
    // Navigation
    std::vector<Vector3> path;          // Chemin calculé vers la destination
    int currentPathIndex;               // Index actuel dans le chemin

public:
    // ========================================================================
    // CONSTRUCTEUR
    // ========================================================================
    EmergencyVehicle(Vector3 startPosition, 
                     EmergencyVehicleType vehicleType, 
                     const std::string& missionName);
    
    // ========================================================================
    // MÉTHODES VIRTUELLES REDÉFINIES (override) depuis Vehicle
    // ========================================================================
    void update(float deltaTime) override;  // Met à jour la logique du véhicule
    void draw() override;                   // Dessine le véhicule avec effets d'urgence
    void handleInput() override;            // Gère les entrées utilisateur
    
    // ========================================================================
    // MÉTHODES SPÉCIFIQUES AUX VÉHICULES D'URGENCE
    // ========================================================================
    void activateEmergency(bool active);      // Active/désactive le mode urgence
    void setEmergencyDestination(Vector3 dest); // Définit une destination d'urgence
    
    // ========================================================================
    // GETTERS
    // ========================================================================
    bool isEmergencyActive() const { return emergencyActive; }
    EmergencyVehicleType getEmergencyType() const { return type; }
    std::string getMission() const { return mission; }
    bool getHasDestination() const { return hasDestination; }
    Vector3 getDestination() const { return destination; }
    
    // ========================================================================
    // MÉTHODE SPÉCIFIQUE POUR IDENTIFIER LE TYPE DE VÉHICULE
    // ========================================================================
    bool isEmergency() const override { return true; }  // Toujours vrai pour cette classe

private:
    // ========================================================================
    // MÉTHODES PRIVÉES (UTILITAIRES INTERNES)
    // ========================================================================
    void updateSiren(float deltaTime);        // Met à jour l'animation des sirènes
    void calculateEmergencyPath();            // Calcule le chemin optimal vers la destination
    void followPath(float deltaTime);         // Suit le chemin calculé
    void drawEmergencyLights() const;         // Dessine les lumières d'urgence clignotantes
};

#endif // EMERGENCYVEHICLE_H
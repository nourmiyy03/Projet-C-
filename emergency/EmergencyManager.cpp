#include "EmergencyManager.h"
#include "EmergencyVehicle.h"  // Now include the full class definition
#include <iostream>
#include <algorithm>

// Initialisation du singleton
EmergencyManager* EmergencyManager::instance = nullptr;

// Constructeur privé
EmergencyManager::EmergencyManager() {
    // Initialisation par défaut
}

// Singleton getInstance
EmergencyManager& EmergencyManager::getInstance() {
    if (!instance) {
        instance = new EmergencyManager();
    }
    return *instance;
}

// Initialisation
void EmergencyManager::initialize() {
    emergencyVehicles.clear();
    missionQueue.clear();
    
    std::cout << "Emergency Manager initialisé" << std::endl;
}

// Mise à jour
void EmergencyManager::update(float deltaTime) {
    // Mettre à jour tous les véhicules d'urgence
    for (auto& vehicle : emergencyVehicles) {
        vehicle->update(deltaTime);
    }
    
    // Traiter les missions en attente
    for (auto& mission : missionQueue) {
        if (!mission.active) {
            // Créer un nouveau véhicule pour cette mission
            auto vehicle = std::make_unique<EmergencyVehicle>(
                mission.startPosition,
                mission.type,
                mission.description
            );
            
            vehicle->setEmergencyDestination(mission.destination);
            vehicle->activateEmergency(true);
            
            emergencyVehicles.push_back(std::move(vehicle));
            mission.active = true;
            
            std::cout << "Mission d'urgence lancée: " << mission.description << std::endl;
        }
    }
    
    // Remove completed missions from queue
    missionQueue.erase(
        std::remove_if(missionQueue.begin(), missionQueue.end(),
            [](const EmergencyMission& mission) { return mission.active; }),
        missionQueue.end()
    );
}

// Rendu
void EmergencyManager::draw() {
    for (const auto& vehicle : emergencyVehicles) {
        vehicle->draw();
    }
}

// Créer une mission d'urgence
void EmergencyManager::createEmergencyMission(
    EmergencyVehicleType type,
    const std::string& description,
    Vector3 startPosition,
    Vector3 destination) {
    
    EmergencyMission newMission;
    newMission.type = type;
    newMission.description = description;
    newMission.startPosition = startPosition;
    newMission.destination = destination;
    newMission.active = false;
    
    missionQueue.push_back(newMission);
    
    std::cout << "Mission d'urgence créée: " << description << std::endl;
}

// Ajouter un véhicule d'urgence
void EmergencyManager::addEmergencyVehicle(std::unique_ptr<EmergencyVehicle> vehicle) {
    emergencyVehicles.push_back(std::move(vehicle));
}

// Supprimer un véhicule d'urgence
void EmergencyManager::removeEmergencyVehicle(int index) {
    if (index >= 0 && (size_t)index < emergencyVehicles.size()) {
        emergencyVehicles.erase(emergencyVehicles.begin() + index);
    }
}

// Getters
const std::vector<std::unique_ptr<EmergencyVehicle>>& EmergencyManager::getVehicles() const {
    return emergencyVehicles;
}

bool EmergencyManager::hasActiveEmergency() const {
    for (const auto& vehicle : emergencyVehicles) {
        if (vehicle->isEmergencyActive()) return true;
    }
    return false;
}
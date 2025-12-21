#ifndef EMERGENCYMANAGER_H
#define EMERGENCYMANAGER_H

#include "raylib.h"  // ADD THIS LINE for Vector3 definition
#include "EmergencyTypes.h"
#include <vector>
#include <memory>
#include <string>


// Forward declaration (we don't need the full class definition in header)
class EmergencyVehicle;

class EmergencyManager {
private:
    static EmergencyManager* instance;
    
    std::vector<std::unique_ptr<EmergencyVehicle>> emergencyVehicles;
    
    struct EmergencyMission {
        EmergencyVehicleType type;
        std::string description;
        Vector3 startPosition;    // Now Vector3 is defined (from raylib.h)
        Vector3 destination;      // Now Vector3 is defined (from raylib.h)
        bool active;
    };
    
    std::vector<EmergencyMission> missionQueue;
    
    EmergencyManager();  // Constructeur privé
    
public:
    // Singleton pattern
    static EmergencyManager& getInstance();
    EmergencyManager(const EmergencyManager&) = delete;
    void operator=(const EmergencyManager&) = delete;
    
    // Initialisation
    void initialize();
    
    // Mise à jour et rendu
    void update(float deltaTime);
    void draw();
    
    // Gestion des missions
    void createEmergencyMission(EmergencyVehicleType type,
                                const std::string& description,
                                Vector3 startPosition,
                                Vector3 destination);
    
    // Gestion des véhicules
    void addEmergencyVehicle(std::unique_ptr<EmergencyVehicle> vehicle);
    void removeEmergencyVehicle(int index);
    
    // Getters
    const std::vector<std::unique_ptr<EmergencyVehicle>>& getVehicles() const;
    
    bool hasActiveEmergency() const;
    
    int getEmergencyCount() const { return emergencyVehicles.size(); }
};

#endif // EMERGENCYMANAGER_H
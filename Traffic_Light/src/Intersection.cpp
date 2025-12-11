#include "Intersection.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Intersection::Intersection() : detectionTimer(0.0f) {
    srand(static_cast<unsigned int>(time(nullptr)));//initialise le générateur de nombres aléatoires avec l'heure actuelle
    
    // creer des feux
    lights.push_back(TrafficLight(0.0f));
    lights.push_back(TrafficLight(0.0f));
    lights.push_back(TrafficLight(7.0f));//Crée un feu avec 7 secondes de décalage
    lights.push_back(TrafficLight(7.0f));
}

void Intersection::update(float deltaTime) {
    // Détection automatique
    detectionTimer += deltaTime;
    if (detectionTimer >= 8.0f) {
        detectionTimer = 0;
        simulateAutomaticDetection();
    }
    
    // Mise à jour des feux
    for (auto &light : lights) {  //Pour chaque feu dans la liste
        light.update(deltaTime); // Met à jour le feu avec le temps écoulé
    }

    // Synchronisation
    bool NS_green = lights[0].getState() == LightState::LIGHT_GREEN || 
                    lights[1].getState() == LightState::LIGHT_GREEN;
    bool EO_green = lights[2].getState() == LightState::LIGHT_GREEN || 
                    lights[3].getState() == LightState::LIGHT_GREEN;

    if (NS_green) {
        lights[2].forceRed();
        lights[3].forceRed();
    } else if (EO_green) {
        lights[0].forceRed();
        lights[1].forceRed();
    }
    
    // Supprime les véhicules qui ont passé l'intersection
    clearExpiredDetections();
}

void Intersection::simulateAutomaticDetection() {
    if (rand() % 100 < 50) { // 50% de chance
        std::string direction = (rand() % 2 == 0) ? "NS" : "EO";
        std::string type;
        switch(rand() % 3) {
            case 0: type = "AMBULANCE"; break;
            case 1: type = "FIRE_TRUCK"; break;
            case 2: type = "POLICE"; break;
        }
        
        DetectedVehicle vehicle;
        vehicle.type = type;
        vehicle.direction = direction;
        vehicle.distance = 60.0f + (rand() % 120);
        vehicle.estimatedArrival = vehicle.distance / (10.0f + (rand() % 10));
        vehicle.id = vehicle.type + "_" + std::to_string(rand() % 1000);
        
        detectedVehicles.push_back(vehicle);
        std::cout << "VÉHICULE DÉTECTÉ: " << vehicle.id 
                  << " (" << direction << ") à " << (int)vehicle.distance << "m" 
                  << " - ETA: " << (int)vehicle.estimatedArrival << "s" << std::endl;
                  
        // Activation automatique de la priorité
        if (direction == "NS") setPriorityDirection(true, false);
        else setPriorityDirection(false, true);
    }
}

void Intersection::addVehicleDetection(const std::string& direction, const std::string& type) {
    DetectedVehicle vehicle;
    vehicle.type = type;
    vehicle.direction = direction;
    vehicle.distance = 80.0f + (rand() % 100);
    vehicle.estimatedArrival = vehicle.distance / (12.0f + (rand() % 8));
    vehicle.id = vehicle.type + "_MANUAL_" + std::to_string(rand() % 1000);
    
    detectedVehicles.push_back(vehicle);
    std::cout << "DÉTECTION MANUELLE: " << vehicle.id 
              << " (" << direction << ") - ETA: " << (int)vehicle.estimatedArrival << "s" << std::endl;
              
    // Activation de la priorité
    if (direction == "NS") setPriorityDirection(true, false);
    else setPriorityDirection(false, true);
}

void Intersection::clearExpiredDetections() {
    for (auto it = detectedVehicles.begin(); it != detectedVehicles.end(); ) {
        it->estimatedArrival -= 0.1f;
        if (it->estimatedArrival <= 0) {
            std::cout << "Véhicule " << it->id << " a passé l'intersection" << std::endl;
            it = detectedVehicles.erase(it);
        } else {
            ++it;
        }
    }
}

std::vector<TrafficLight>& Intersection::getLights() {
    return lights;
}

void Intersection::setPriorityDirection(bool NS, bool EO) {
    lights[0].setPriority(NS);
    lights[1].setPriority(NS);
    lights[2].setPriority(EO);
    lights[3].setPriority(EO);
}

std::vector<DetectedVehicle> Intersection::getDetectedVehicles() const {
    return detectedVehicles;
}

bool Intersection::hasActiveEmergency() const {
    for (const auto& light : lights) {
        if (light.getPriorityMode()) return true;
    }
    return false;
}

std::string Intersection::getCurrentPriority() const {
    if (lights[0].getPriorityMode() || lights[1].getPriorityMode()) return "N/S";
    if (lights[2].getPriorityMode() || lights[3].getPriorityMode()) return "E/O";
    return "AUCUNE";
}
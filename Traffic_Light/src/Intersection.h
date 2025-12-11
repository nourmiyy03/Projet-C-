#ifndef INTERSECTION_H
#define INTERSECTION_H

#include "TrafficLight.h"
#include <vector>
#include <string>

// Structure pour les véhicules détectés
struct DetectedVehicle {
    std::string id;
    std::string type;  // "AMBULANCE", "FIRE_TRUCK", "POLICE"
    std::string direction; // "NS", "EO"
    float distance;    //Distance jusqu'au feu
    float estimatedArrival;  //Temps estimé d'arrivée
};

class Intersection {
private:
    std::vector<TrafficLight> lights;
    std::vector<DetectedVehicle> detectedVehicles;
    float detectionTimer;  // Timer pour la détection automatique
    
public:
    Intersection();//Crée les feux de circulation (Nord-Sud, Est-Ouest)&Initialise detectionTimer à 0
    void update(float deltaTime);
    std::vector<TrafficLight>& getLights();//Cette fonction donne un accès direct au tableau des feux de circulation
    void setPriorityDirection(bool NS, bool EO);// Force manuellement une direction prioritaire
    
    // Méthodes de détection
    void addVehicleDetection(const std::string& direction, const std::string& type);//Ajoute un véhicule (direction,type)détecté manuellement
    void simulateAutomaticDetection(); //Génère aléatoirement des véhicules prioritaires
    std::vector<DetectedVehicle> getDetectedVehicles() const;
    bool hasActiveEmergency() const; //Vérifie si au moins un véhicule prioritaire est détecté
    std::string getCurrentPriority() const;  // Retourne la direction prioritaire actuelle
    
private:
    void clearExpiredDetections();
};

#endif
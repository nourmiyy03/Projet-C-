#ifndef VEHICLE_H
#define VEHICLE_H

#include "raylib.h"

class Vehicle {
protected:
    Vector3 position;    // Position dans l'espace 3D
    Vector3 speed;       // Vitesse actuelle (x, y, z)
    float rotation;      // Angle de rotation en radians/degrees(Sert à savoir dans quelle direction le véhicule regarde)
    bool isActive;       // État d'activation du véhicule

public:
    // Constructeur avec paramètre optionnel pour la vitesse initiale
    Vehicle(Vector3 startPosition, Vector3 startSpeed = {0, 0, 0});
    
    // Méthodes virtuelles pures pour polymorphisme
   virtual void update(float deltaTime);     // Mettre à jour la logique du véhicule
    virtual void draw();         // Dessiner le véhicule
    virtual void handleInput();  // Gérer les entrées utilisateur
    
    // Setters
    void setPosition(Vector3 newPosition);
    void setSpeed(Vector3 newSpeed);
    
    // Contrôle d'état
    void stop();    // Désactiver le véhicule
    void start();   // Activer le véhicule
    
    // Getters (const pour garantir l'immutabilité)
    Vector3 getPosition() const;
    Vector3 getSpeed() const;
    bool getIsActive() const;
    
    virtual ~Vehicle() {}
};

#endif
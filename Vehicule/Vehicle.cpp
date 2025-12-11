#include "raylib.h"
#include "Vehicle.h"

// Constructeur: initialise la position, vitesse, rotation et état
Vehicle::Vehicle(Vector3 startPosition, Vector3 startSpeed) 
    : position(startPosition), speed(startSpeed), rotation(0), isActive(true) {}

// Mise à jour: ajout du paramètre deltaTime pour mouvement indépendant du framerate
void Vehicle::update(float deltaTime) {
    if (isActive) {
        // Appliquer le mouvement en multipliant par deltaTime
        // Cela garantit une vitesse constante peu importe le FPS
        position.x += speed.x * deltaTime;  // Déplacement latéral
        position.z += speed.z * deltaTime;  // Déplacement avant/arrière
        // Note: position.y n'est pas modifiée (hauteur fixe pour une voiture)
    }
}

// Dessin: affiche le véhicule comme un cube rouge
void Vehicle::draw() {
    if (isActive) {
        // Dessine un cube pour représenter le véhicule
        DrawCube(position, 2.0f, 1.0f, 4.0f, RED);
        // Ajoute un contour au cube
        DrawCubeWires(position, 2.0f, 1.0f, 4.0f, DARKGRAY);
    }
}

// Gestion des entrées: méthode vide à implémenter si besoin
void Vehicle::handleInput() {
    // À compléter dans une classe dérivée ou ici
}

// Setters
void Vehicle::setPosition(Vector3 newPosition) { position = newPosition; }
void Vehicle::setSpeed(Vector3 newSpeed) { speed = newSpeed; }

// Contrôle d'état
void Vehicle::stop() { isActive = false; }
void Vehicle::start() { isActive = true; }

// Getters
Vector3 Vehicle::getPosition() const { return position; }
Vector3 Vehicle::getSpeed() const { return speed; }
bool Vehicle::getIsActive() const { return isActive; }
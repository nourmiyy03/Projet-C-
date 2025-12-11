#include "raylib.h"
#include "NormalVehicle.h"
#include <cmath>       // Pour les fonctions mathématiques (sqrt, sin, cos, etc.)
#include <vector>      // Pour utiliser std::vector
#include <algorithm>   // Pour std::clamp
#include <cstdlib>     // Pour rand() et srand()

// Constructeur : initialise le véhicule avec sa position et vitesse
// Hérite de Vehicle et initialise les membres spécifiques à NormalVehicle
NormalVehicle::NormalVehicle(Vector3 startPosition, Vector3 startSpeed) 
    : Vehicle(startPosition, startSpeed),  // Appel du constructeur parent
      hasDestination(false),               // Pas de destination initiale
      isPlayerControlled(false),           // Par défaut contrôlé par l'IA
      safeDistance(8.0f),                  // Distance de sécurité de 8 unités
      reactionTimer(0.0f) {}               // Timer de réaction à zéro

// Méthode update : met à jour la logique du véhicule à chaque frame
void NormalVehicle::update(float deltaTime){
    if (!isActive) return;  // Si le véhicule est inactif, on ne fait rien
    
    // Incrémente le timer de réaction avec le temps écoulé
    reactionTimer += GetFrameTime();
    
    // Comportement différent selon le mode de contrôle
    if (isPlayerControlled) {
        // Mode joueur : gestion des entrées clavier
        handleInput();
    } 
    else if (hasDestination) {
        // Mode IA avec destination : navigation vers la cible
        calculatePath();  // Calcule le chemin optimal
        
        // Calcule la direction vers la destination
        Vector3 direction = {target.x - position.x, 0, target.z - position.z};
        float distance = sqrt(direction.x*direction.x + direction.z*direction.z);
        
        if (distance > 2.0f) {
            // Si on est encore loin (>2 unités), on avance
            float adaptiveSpeed = (distance < 10.0f) ? 0.5f : 1.0f;  // Ralentit en approchant
            position.x += (direction.x / distance) * speed.x * adaptiveSpeed;
            position.z += (direction.z / distance) * speed.z * adaptiveSpeed;
            
            // Calcule et applique la rotation vers la cible
            float targetRotation = atan2(direction.x, direction.z) * RAD2DEG;
            float rotationDiff = targetRotation - rotation;
            
            // Normalise la différence d'angle entre -180 et 180 degrés
            if (rotationDiff > 180) rotationDiff -= 360;
            if (rotationDiff < -180) rotationDiff += 360;
            
            // Applique la rotation progressivement (10% de la différence)
            rotation += rotationDiff * 0.1f;
        } 
        else {
            // Destination atteinte : génère une nouvelle destination aléatoire
            target.x = (rand() % 80) - 40;  // Entre -40 et +40
            target.z = (rand() % 80) - 40;  // Entre -40 et +40
        }
    } 
    else {
        // Mode IA sans destination : comportement de base du véhicule
        Vehicle::update(deltaTime);
    }
    
    // Limite la position du véhicule dans la zone de jeu (-45 à +45)
    position.x = std::clamp(position.x, -45.0f, 45.0f);
    position.z = std::clamp(position.z, -45.0f, 45.0f);
}

// Méthode draw : dessine le véhicule avec plus de détails que la classe parente
void NormalVehicle::draw() {
    if (!isActive) return;
    
    // Corps principal de la voiture (plus grand que le parent)
    DrawCube(position, 2.2f, 1.2f, 4.5f, BLUE);
    DrawCubeWires(position, 2.2f, 1.2f, 4.5f, DARKBLUE);
    
    // Toit de la voiture
    DrawCube((Vector3){position.x, position.y + 0.3f, position.z}, 1.8f, 0.3f, 3.0f, DARKBLUE);
    
    // Phares avant (jaunes)
    DrawCube((Vector3){position.x + 0.9f, position.y, position.z + 2.0f}, 0.2f, 0.4f, 0.2f, YELLOW);
    DrawCube((Vector3){position.x - 0.9f, position.y, position.z + 2.0f}, 0.2f, 0.4f, 0.2f, YELLOW);
    
    // Feux arrière (rouges)
    DrawCube((Vector3){position.x + 0.9f, position.y, position.z - 2.0f}, 0.2f, 0.4f, 0.2f, RED);
    DrawCube((Vector3){position.x - 0.9f, position.y, position.z - 2.0f}, 0.2f, 0.4f, 0.2f, RED);
    
    // Pneus (cylindres noirs)
    DrawCylinder((Vector3){position.x + 1.1f, position.y - 0.6f, position.z + 1.2f}, 
                 0.4f, 0.4f, 0.3f, 16, BLACK);
    DrawCylinder((Vector3){position.x - 1.1f, position.y - 0.6f, position.z + 1.2f}, 
                 0.4f, 0.4f, 0.3f, 16, BLACK);
    DrawCylinder((Vector3){position.x + 1.1f, position.y - 0.6f, position.z - 1.2f}, 
                 0.4f, 0.4f, 0.3f, 16, BLACK);
    DrawCylinder((Vector3){position.x - 1.1f, position.y - 0.6f, position.z - 1.2f}, 
                 0.4f, 0.4f, 0.3f, 16, BLACK);
    
    // Jantes (cylindres gris plus petits)
    DrawCylinder((Vector3){position.x + 1.1f, position.y - 0.45f, position.z + 1.2f}, 
                 0.2f, 0.2f, 0.2f, 8, GRAY);
    DrawCylinder((Vector3){position.x - 1.1f, position.y - 0.45f, position.z + 1.2f}, 
                 0.2f, 0.2f, 0.2f, 8, GRAY);
    DrawCylinder((Vector3){position.x + 1.1f, position.y - 0.45f, position.z - 1.2f}, 
                 0.2f, 0.2f, 0.2f, 8, GRAY);
    DrawCylinder((Vector3){position.x - 1.1f, position.y - 0.45f, position.z - 1.2f}, 
                 0.2f, 0.2f, 0.2f, 8, GRAY);
    
    // Pare-brise (verre transparent)
    DrawCube((Vector3){position.x + 0.01f, position.y + 0.3f, position.z}, 
             1.6f, 0.2f, 3.2f, Fade(SKYBLUE, 0.6f));
}

// Méthode handleInput : gère les contrôles du joueur
void NormalVehicle::handleInput() {
    float moveSpeed = 0.4f;    // Vitesse de déplacement
    float turnSpeed = 2.5f;    // Vitesse de rotation
    
    // Avancer (flèche haut ou W)
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
        position.x += sin(rotation * DEG2RAD) * moveSpeed;
        position.z += cos(rotation * DEG2RAD) * moveSpeed;
    }
    // Reculer (flèche bas ou S)
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        position.x -= sin(rotation * DEG2RAD) * moveSpeed;
        position.z -= cos(rotation * DEG2RAD) * moveSpeed;
    }
    // Tourner à gauche (flèche gauche ou A)
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        rotation -= turnSpeed;
    }
    // Tourner à droite (flèche droite ou D)
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        rotation += turnSpeed;
    }
}

// Définit une destination pour le véhicule (mode IA)
void NormalVehicle::setDestination(Vector3 destination) {
    target = destination;
    hasDestination = true;
}

// Calcule un chemin intelligent vers la destination
void NormalVehicle::calculatePath() {
    // Si le véhicule est proche du centre, il tourne autour
    float distanceAuCentre = sqrt(position.x*position.x + position.z*position.z);
    if (distanceAuCentre < 25.0f) {
        float angle = atan2(position.z, position.x) * RAD2DEG + 90.0f;
        target.x = 35.0f * cos(angle * DEG2RAD);
        target.z = 35.0f * sin(angle * DEG2RAD);
    }
    
    // Simplifie le chemin : suit principalement un axe à la fois
    if (fabs(position.x) > fabs(position.z)) {
        target.z = position.z;  // Priorité à l'axe X
    } else {
        target.x = position.x;  // Priorité à l'axe Z
    }
}

// Évite les obstacles statiques prédéfinis
void NormalVehicle::avoidObstacles() {
    // Liste des obstacles fixes
    std::vector<Vector3> obstacles = {
        {15.0f, 0, 0.0f}, {-15.0f, 0, 0.0f},
        {0.0f, 0, 20.0f}, {0.0f, 0, -20.0f}
    };
    
    // Pour chaque obstacle
    for (const auto& obstacle : obstacles) {
        float dx = position.x - obstacle.x;
        float dz = position.z - obstacle.z;
        float distance = sqrt(dx*dx + dz*dz);
        
        // Si trop proche, repousse le véhicule
        if (distance < 12.0f) {
            float force = (12.0f - distance) * 0.08f;  // Force proportionnelle à la proximité
            position.x += (position.x - obstacle.x) * force;
            position.z += (position.z - obstacle.z) * force;
            speed.x *= 0.7f;  // Ralentit
            speed.z *= 0.7f;
        }
    }
}

// Évite les collisions avec les autres véhicules
void NormalVehicle::avoidOtherVehicles(const std::vector<NormalVehicle*>& autresVehicules) {
    for (auto* autre : autresVehicules) {
        if (autre != this && autre->getIsActive()) {
            Vector3 autrePos = autre->getPosition();
            float dx = position.x - autrePos.x;
            float dz = position.z - autrePos.z;
            float distance = sqrt(dx*dx + dz*dz);
            
            // Si distance inférieure à la distance de sécurité
            if (distance < safeDistance) {
                float force = (safeDistance - distance) * 0.05f;  // Force de répulsion
                position.x += (position.x - autrePos.x) * force;
                position.z += (position.z - autrePos.z) * force;
                
                // Si très proche, ralentit davantage
                if (distance < safeDistance * 0.5f) {
                    speed.x *= 0.8f;
                    speed.z *= 0.8f;
                }
            }
        }
    }
}

// Maintient une distance de sécurité avec les véhicules devant
void NormalVehicle::maintainSafeDistance(const std::vector<NormalVehicle*>& vehiculesDevant) {
    for (auto* vehiculeDevant : vehiculesDevant) {
        if (vehiculeDevant != this) {
            Vector3 devantPos = vehiculeDevant->getPosition();
            Vector3 directionDevant = {devantPos.x - position.x, 0, devantPos.z - position.z};
            float distanceDevant = sqrt(directionDevant.x*directionDevant.x + directionDevant.z*directionDevant.z);
            
            // Vérifie si le véhicule est bien devant (produit scalaire positif)
            float dotProduct = directionDevant.x * sin(rotation * DEG2RAD) + 
                              directionDevant.z * cos(rotation * DEG2RAD);
            
            if (dotProduct > 0 && distanceDevant < safeDistance * 1.5f) {
                // Ajuste la vitesse proportionnellement à la distance
                float speedFactor = distanceDevant / (safeDistance * 1.5f);
                speed.x *= speedFactor;
                speed.z *= speedFactor;
                
                // Si trop proche, envisage de changer de voie
                if (distanceDevant < safeDistance) {
                    changeLaneIfNeeded({vehiculeDevant});
                }
            }
        }
    }
}

// Change de voie si nécessaire pour éviter un véhicule lent
void NormalVehicle::changeLaneIfNeeded(const std::vector<NormalVehicle*>& tousVehicules) {
    // Calcule la position de la nouvelle voie (4 unités à gauche ou à droite)
    float nouvelleVoie = (position.x > 0) ? position.x - 4.0f : position.x + 4.0f;
    
    // Vérifie si la voie est libre
    bool voieLibre = true;
    for (auto* autre : tousVehicules) {
        if (autre != this) {
            Vector3 autrePos = autre->getPosition();
            // Vérifie si un véhicule est sur la nouvelle voie et proche en Z
            if (fabs(autrePos.x - nouvelleVoie) < 3.0f && 
                fabs(autrePos.z - position.z) < 10.0f) {
                voieLibre = false;
                break;
            }
        }
    }
    
    // Si la voie est libre, change de voie
    if (voieLibre) {
        target.x = nouvelleVoie;
        rotation += (nouvelleVoie > position.x) ? 5.0f : -5.0f;  // Tourne légèrement
    }
}

// Applique les règles de circulation de base
void NormalVehicle::obeyTrafficRules() {
    // Limite de vitesse
    float maxSpeed = 0.35f;
    speed.x = std::min(speed.x, maxSpeed);
    speed.z = std::min(speed.z, maxSpeed);
    
    // Essaye de rester au centre de la voie (multiples de 4)
    float voieCentree = round(position.x / 4.0f) * 4.0f;
    if (fabs(position.x - voieCentree) > 1.0f && !isPlayerControlled) {
        target.x = voieCentree;  // Corrige la position
    }
}

// Se range sur le côté pour laisser passer les véhicules d'urgence
void NormalVehicle::pullOverForEmergency() {
    if (isPlayerControlled) return;  // Le joueur n'est pas forcé de se ranger
    
    // Se dirige vers le côté de la route (gauche ou droite selon position)
    target.x = (position.x > 0) ? 18.0f : -18.0f;
    
    // Ralentit significativement
    speed.x = 0.05f;
    speed.z = 0.05f;
    
    // Tourne vers le bord de la route
    rotation += 45.0f * ((position.x > 0) ? 1.0f : -1.0f);
}

// Getters et setters
bool NormalVehicle::getHasDestination() const { return hasDestination; }
bool NormalVehicle::getIsPlayerControlled() const { return isPlayerControlled; }
void NormalVehicle::setPlayerControlled(bool controlled) { isPlayerControlled = controlled; }
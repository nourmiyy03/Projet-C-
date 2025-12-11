#ifndef NORMALVEHICLE_H  // Garde d'inclusion pour éviter les inclusions multiples
#define NORMALVEHICLE_H

#include "Vehicle.h"     // Inclut la classe parente Vehicle
#include <vector>        // Pour utiliser std::vector

// Classe dérivée de Vehicle pour les véhicules normaux (IA ou joueur)
class NormalVehicle : public Vehicle {
private:
    // Attributs privés spécifiques à NormalVehicle
    
    Vector3 target;              // Position de destination du véhicule
    bool hasDestination;         // Indique si le véhicule a une destination à atteindre
    bool isPlayerControlled;     // True = contrôlé par le joueur, False = contrôlé par l'IA
    float safeDistance;          // Distance de sécurité à maintenir avec les autres véhicules
    float reactionTimer;         // Timer pour simuler le temps de réaction de l'IA

public:
    // Constructeur - initialise le véhicule avec position et vitesse optionnelle
    NormalVehicle(Vector3 startPosition, Vector3 startSpeed = {0, 0, 0});
    
    // Méthodes virtuelles redéfinies (override) depuis Vehicle
   void update(float deltaTime) override;  // Met à jour la logique du véhicule
    void draw() override;        // Dessine le véhicule (peut être spécialisé)
    void handleInput() override; // Gère les entrées clavier/souris
    
    // Méthodes de navigation et d'IA
    void setDestination(Vector3 destination);  // Définit une destination à atteindre
    void calculatePath();                      // Calcule le chemin vers la destination
    void avoidObstacles();                     // Évite les obstacles statiques
    
    // Méthodes d'évitement des autres véhicules
    void avoidOtherVehicles(const std::vector<NormalVehicle*>& autresVehicules);
    void maintainSafeDistance(const std::vector<NormalVehicle*>& vehiculesDevant);
    void changeLaneIfNeeded(const std::vector<NormalVehicle*>& tousVehicules);
    
    // Getters et setters
    bool getHasDestination() const;            // Retourne si le véhicule a une destination
    bool getIsPlayerControlled() const;        // Retourne si le véhicule est contrôlé par le joueur
    void setPlayerControlled(bool controlled); // Change le mode de contrôle (joueur/IA)
    
    // Méthodes de comportement
    void obeyTrafficRules();     // Applique les règles de circulation
    void pullOverForEmergency(); // Se range pour laisser passer les véhicules d'urgence
};

#endif // Fin de la garde d'inclusion
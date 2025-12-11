#ifndef SMART_CITY_MAP_H
#define SMART_CITY_MAP_H

#include "raylib.h"

// --- CONSTANTES GLOBALES (communes à la ville) ---
#define GRID_SIZE 15        // La taille de la grille (15x15 dalles)
#define TILE_SIZE 4.0f      // La taille d'une dalle (mètres)
#define ROAD_TYPE 1         // Identifiant pour les routes
#define BUILDING_TYPE 2     // Identifiant pour les bâtiments
#define TREE_TYPE 3         // Identifiant pour les arbres

// --- DÉCLARATION DE LA CLASSE DE LA CARTE ---
class SmartCityMap {
private:
    // Variable globale de la grille (privée à la classe)
    int map[GRID_SIZE][GRID_SIZE] = {
        {3, 2, 2, 2, 3, 0, 2, 2, 2, 3, 3, 2, 2, 2, 3},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {2, 2, 3, 2, 0, 2, 0, 2, 0, 2, 0, 2, 3, 2, 2},
        {2, 2, 0, 2, 3, 2, 0, 2, 0, 2, 0, 2, 0, 2, 2},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 2, 3, 0, 2, 0, 0, 2, 0, 0, 2, 0, 0, 0},
        {2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2},
        {2, 1, 0, 2, 0, 2, 3, 2, 0, 2, 0, 2, 0, 1, 2},
        {2, 1, 0, 2, 0, 2, 0, 2, 0, 2, 3, 2, 0, 1, 2},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {0, 2, 2, 2, 0, 0, 2, 2, 2, 3, 0, 2, 2, 2, 0},
        {2, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 2},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {2, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 2},
        {0, 2, 2, 2, 0, 0, 2, 2, 2, 0, 0, 2, 2, 2, 0}
    };
    
    // Fonctions de dessin low-poly (privées)
    void DrawBuilding(Vector3 position, float width, float height, float depth);
    void DrawCrosswalk(Vector3 center);
    void DrawRectangleTree(Vector3 position);
    void DrawTrafficLight(Vector3 position, float rotationY, Color current_color);

public:
    SmartCityMap() = default; // Constructeur par défaut

    // Méthode principale pour dessiner tous les éléments statiques
    void Draw();

    // Méthode pour obtenir le centre de la carte (pour le sol)
    float GetMapCenter() const { return (GRID_SIZE * TILE_SIZE) / 2.0f; }
    
    // Méthode pour obtenir la taille totale de la carte (pour les limites)
    float GetMapSize() const { return GRID_SIZE * TILE_SIZE; }
};

#endif // SMART_CITY_MAP_H
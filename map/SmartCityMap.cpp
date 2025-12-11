#include "SmartCityMap.h"
#include <cmath> // Pour fmod
#include "rlgl.h" // Nécessaire pour les transformations (si on en ajoute)

// --- FONCTIONS DE DESSIN LOW-POLY (Transférées de main.cpp) ---

void SmartCityMap::DrawBuilding(Vector3 position, float width, float height, float depth)
{
    Vector3 center = { position.x, position.y + height / 2.0f, position.z };
    
    // 1. Corps principal
    DrawCube(center, width, height, depth, (Color){ 240, 240, 240, 255 }); 

    // 2. Toit (Légèrement en retrait)
    float roof_width = width * 0.95f;
    float roof_depth = depth * 0.95f;
    DrawCube((Vector3){ center.x, position.y + height, center.z }, roof_width, 0.1f, roof_depth, DARKGRAY);

    // 3. Fenêtres 
    const float window_spacing = 1.0f;
    const float window_size = 0.5f;
    const float window_depth_offset = 0.01f;
    Color window_color = (Color){ 50, 50, 50, 255 }; 
    
    // ... Logique de dessin des fenêtres inchangée ...
    for (float h = 1.0f; h < height - 1.0f; h += window_spacing) {
        
        // Face Z-
        for (float w = -width / 2.0f + window_spacing; w < width / 2.0f; w += window_spacing) {
            Vector3 windowPos = { position.x + w, position.y + h, position.z - depth / 2.0f + window_depth_offset };
            DrawCube(windowPos, window_size, window_size, 0.01f, window_color);
        }
        
        // Face X+
        for (float d = -depth / 2.0f + window_spacing; d < depth / 2.0f; d += window_spacing) {
            Vector3 windowPos = { position.x + width / 2.0f - window_depth_offset, position.y + h, position.z + d };
            DrawCube(windowPos, 0.01f, window_size, window_size, window_color);
        }
        
        // Face Z+
        for (float w = -width / 2.0f + window_spacing; w < width / 2.0f; w += window_spacing) {
            Vector3 windowPos = { position.x + w, position.y + h, position.z + depth / 2.0f - window_depth_offset };
            DrawCube(windowPos, window_size, window_size, 0.01f, window_color);
        }

        // Face X-
        for (float d = -depth / 2.0f + window_spacing; d < depth / 2.0f; d += window_spacing) {
            Vector3 windowPos = { position.x - width / 2.0f + window_depth_offset, position.y + h, position.z + d };
            DrawCube(windowPos, 0.01f, window_size, window_size, window_color);
        }
    }

    // 4. Contour
    DrawCubeWires(center, width, height, depth, (Color){ 50, 50, 50, 255 }); 
}

void SmartCityMap::DrawCrosswalk(Vector3 center) {
    for (int i = -2; i <= 2; i++) {
        Vector3 barPos = { center.x, 0.012f, center.z + (float)i * 0.5f}; 
        DrawCube(barPos, TILE_SIZE * 0.8f, 0.01f, 0.3f, WHITE);
    }
}

void SmartCityMap::DrawRectangleTree(Vector3 position)
{
    DrawCube((Vector3){position.x, 0.5f, position.z}, 0.3f, 1.0f, 0.3f, BROWN);
    DrawCube((Vector3){position.x, 2.0f, position.z}, 1.5f, 2.0f, 1.5f, LIME);
}

void SmartCityMap::DrawTrafficLight(Vector3 position, float rotationY, Color current_color)
{
    rlPushMatrix();
        rlTranslatef(position.x, position.y, position.z);
        rlRotatef(rotationY, 0.0f, 1.0f, 0.0f); 
        
        DrawCube((Vector3){0.0f, 1.5f, 0.0f}, 0.2f, 3.0f, 0.2f, DARKGRAY);
        
        Vector3 boxPos = {0.0f, 3.2f, 0.15f};
        DrawCube(boxPos, 0.5f, 1.2f, 0.3f, BLACK);

        Color red_light = (current_color.r == 255 && current_color.g == 0 && current_color.b == 0) ? RED : DARKGRAY;
        DrawCube((Vector3){0.0f, 3.6f, 0.31f}, 0.3f, 0.3f, 0.01f, red_light);
        
        Color orange_light = (current_color.r == 255 && current_color.g == 165) ? ORANGE : DARKGRAY;
        DrawCube((Vector3){0.0f, 3.2f, 0.31f}, 0.3f, 0.3f, 0.01f, orange_light);
        
        Color green_light = (current_color.g == 255) ? GREEN : DARKGRAY;
        DrawCube((Vector3){0.0f, 2.8f, 0.31f}, 0.3f, 0.3f, 0.01f, green_light);

    rlPopMatrix();
}

// --- MÉTHODE PRINCIPALE DE DESSIN ---
void SmartCityMap::Draw() {
    
    // 1. Sol vert
    float mapCenter = GetMapCenter();
    DrawPlane((Vector3){ mapCenter, 0.0f, mapCenter }, 
              (Vector2){ GRID_SIZE * TILE_SIZE, GRID_SIZE * TILE_SIZE }, 
              (Color){ 100, 150, 100, 255 }); 

    // 2. Boucle sur la grille pour dessiner les éléments
    for (int x = 0; x < GRID_SIZE; x++) {
        for (int z = 0; z < GRID_SIZE; z++) {
            
            Vector3 worldPos = { (float)x * TILE_SIZE + TILE_SIZE/2.0f, 0.0f, (float)z * TILE_SIZE + TILE_SIZE/2.0f };

            if (map[x][z] == ROAD_TYPE) {
                DrawPlane((Vector3){ worldPos.x, 0.01f, worldPos.z }, 
                          (Vector2){ TILE_SIZE, TILE_SIZE }, 
                          (Color){ 70, 70, 70, 255 });

                // AJOUT DE PASSAGES PIÉTONS
                if (x == 1 || x == 4 || x == 6 || x == 9 || x == 12) {
                    if (z == 1 || z == 4 || z == 9 || z == 12) {
                        DrawCrosswalk((Vector3){ worldPos.x, 0.0f, worldPos.z }); 
                    }
                }

            } else if (map[x][z] == BUILDING_TYPE) {
                float hash = (float)(x * 7 + z * 13) * 0.1f;
                float buildingHeight = 3.0f + fmod(hash, 5.0f); 
                DrawBuilding((Vector3){ worldPos.x, 0.0f, worldPos.z }, 
                             TILE_SIZE * 0.9f, buildingHeight, TILE_SIZE * 0.9f);
            
            } else if (map[x][z] == TREE_TYPE) {
                DrawRectangleTree(worldPos);
            }
        }
    }
    
    // 3. AJOUT DES FEUX DE SIGNALISATION
    float x_cross = TILE_SIZE * 5.0f; // Croisement X (entre dalle 4 et 5)
    float z_cross = TILE_SIZE * 2.0f; // Croisement Z (entre dalle 1 et 2)
    float offset = TILE_SIZE / 2.0f - 0.5f; 

    // Feux pour l'intersection (x=4/5, z=1/2) - (Le vert donne la priorité sur l'axe Z)
    
    // Feu 1 : Bloque X+ (Regarde à l'Ouest, près du coin NE) -> VERT (laisse passer l'axe Z)
    DrawTrafficLight((Vector3){ x_cross + offset, 0.0f, z_cross - offset }, 270.0f, GREEN);
    
    // Feu 2 : Bloque X- (Regarde à l'Est, près du coin SO) -> VERT (laisse passer l'axe Z)
    DrawTrafficLight((Vector3){ x_cross - offset, 0.0f, z_cross + offset }, 90.0f, GREEN);
    
    // Feu 3 : Bloque Z+ (Regarde au Sud, près du coin SE) -> ROUGE (bloque l'axe X)
    DrawTrafficLight((Vector3){ x_cross - offset, 0.0f, z_cross - offset }, 180.0f, RED); 
    
    // Feu 4 : Bloque Z- (Regarde au Nord, près du coin NO) -> ROUGE (bloque l'axe X)
    DrawTrafficLight((Vector3){ x_cross + offset, 0.0f, z_cross + offset }, 0.0f, RED); 
}
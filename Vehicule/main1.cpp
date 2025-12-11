#include "raylib.h"
int main() {
    InitWindow(800, 600, "Voiture Demo");
    SetTargetFPS(60);

    // Position de la voiture
    int carX = 100;
    int carY = 400;
    int carSpeed = 5;

    while (!WindowShouldClose()) {
        // Déplacement avec les flèches
        if (IsKeyDown(KEY_RIGHT)) carX += carSpeed;
        if (IsKeyDown(KEY_LEFT)) carX -= carSpeed;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Carrosserie de la voiture (rectangle)
        DrawRectangle(carX, carY, 150, 50, RED);

        // Toit de la voiture (rectangle plus petit)
       // DrawRectangle(carX + 30, carY - 30, 90, 30, RED);

        // Roues (cercles)
       DrawCircle(carX + 30, carY + 50, 15, BLACK); // roue gauche
      DrawCircle(carX + 120, carY + 50, 15, BLACK); // roue droite

        DrawText("Ma voiture Raylib!", 10, 10, 20, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
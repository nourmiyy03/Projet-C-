#include "raylib.h"

int main() {
    InitWindow(800, 600, "TEST URGENCE");
    SetTargetFPS(60);
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLUE);
        DrawText("CA MARCHE ENFIN!", 250, 300, 30, WHITE);
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}
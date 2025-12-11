#include "raylib.h"

int main() {
    InitWindow(800, 600, "Demo");
    SetTargetFPS(60);
    Vector2 p1 = {20, 20};
Vector2 p2 = {5, 40};
Vector2 p3 = {35, 40};
  int playerX = 50;
    int playerY = 100;


    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(RED);
        if (IsKeyDown(KEY_RIGHT)) playerX += 5;
        if (IsKeyDown(KEY_LEFT)) playerX -= 5;
        if (IsKeyDown(KEY_UP)) playerY -= 5;
        if (IsKeyDown(KEY_DOWN)) playerY += 5;


        DrawLine(100, 100, 200, 200, BLACK);
        DrawCircle(400, 300, 50, RED);
        DrawTriangle(p1,p2,p3, PURPLE);
        DrawRectangle(playerX, playerY,60, 60, BLUE);
        DrawText("Hello there im using this app yay", 10, 10, 20, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
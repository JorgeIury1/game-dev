#include "raylib.h"

int main(void) {
    InitWindow(800, 600, "Game 1 - Day 1");
    SetTargetFPS(60);

    int x = 375, y = 275; // Starting position near the center
    int speed = 5;        // Pixels moved per frame (upgrade to float + dt in M1.2!)

    while (!WindowShouldClose()) {
        // 1. Input & Update
        if (IsKeyDown(KEY_RIGHT)) x += speed;
        if (IsKeyDown(KEY_LEFT))  x -= speed;
        if (IsKeyDown(KEY_DOWN))  y += speed;
        if (IsKeyDown(KEY_UP))    y -= speed;

        // 2. Render
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawRectangle(x, y, 50, 50, BLUE);
            DrawText("Use Arrow Keys to Move!", 10, 10, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

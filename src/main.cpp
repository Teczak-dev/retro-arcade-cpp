#include "raylib.h"

int main() {
  const int screenWidth = 800;
  const int screenHeight = 450;

  InitWindow(screenWidth, screenHeight, "retro arcade");

  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    // UPDATE
    // float deltaTime = GetFrameTime();

    // DRAW
    BeginDrawing();

    ClearBackground(BLACK);
    DrawText("Welcome to the Retro Arcade!", 230, 200, 20, LIGHTGRAY);

    EndDrawing();
  }
  CloseWindow();
  return 0;
}

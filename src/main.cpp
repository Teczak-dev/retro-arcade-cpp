#include "MainMenu.hpp"
#include "MenuManager.hpp"
#include "ScoreManager.hpp"
#include "TicTacToe.hpp"
#include "raylib.h"
#include <string>

const bool DEBUGMODE = true;

int main() {
  const int screenWidth = 1280;
  const int screenHeight = 720;

  InitWindow(screenWidth, screenHeight, "retro arcade");
  Vector2 mousePosition = GetMousePosition();
  SetTargetFPS(60);
  MenuManager menuManager;
  ScoreManager scoreManager;
  MainMenu mainMenu;
  TicTacToe ticTacToe;

  while (!WindowShouldClose()) {
    // UPDATE
    // float deltaTime = GetFrameTime();
    //

    menuManager.updateMenu(mainMenu, scoreManager, ticTacToe);

    std::string mousePosText;
    if (DEBUGMODE) {
      mousePosition = GetMousePosition();
      mousePosText = "Mouse Position: " + std::to_string(mousePosition.x) +
                     ", " + std::to_string(mousePosition.y);
    }
    // DRAW
    BeginDrawing();
    ClearBackground(BLACK);

    menuManager.displayMenu(mainMenu, scoreManager, ticTacToe);
    if (DEBUGMODE && (menuManager.getCurrentState() != STATE_MENU &&
                      menuManager.getCurrentState() != STATE_SCORES &&
                      menuManager.getCurrentState() != STATE_TIC_TAC_TOE))
      DrawText(mousePosText.c_str(), 10, 10, 20, LIGHTGRAY);

    EndDrawing();
  }
  CloseWindow();
  return 0;
}

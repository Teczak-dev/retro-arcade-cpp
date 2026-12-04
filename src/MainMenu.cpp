#include "MainMenu.hpp"
#include "MenuManager.hpp"
#include "Methods.hpp"
#include "raylib.h"
#include <string>

MainMenu::MainMenu() {
  for (auto &btn : menuButtons) {
    btn.bounds.x = static_cast<float>(GetCenteredTextX(btn.label, 20) - 10);
    btn.bounds.width = static_cast<float>(MeasureText(btn.label.c_str(), 20) +
                                          20); // text length + 20px of padding
  }
}
MainMenu::~MainMenu() {}

const std::string text[] = {"Welcome to the Retro Arcade - SP!", "Main Menu"};

void MainMenu::Update(MenuManager &instanceMenuManager) {
  for (const auto &btn : menuButtons) {
    if (CheckCollisionPointRec(GetMousePosition(), btn.bounds)) {
      if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        instanceMenuManager.setCurrentState(btn.targetState);
    }
  }
}

void MainMenu::Draw() {
  DrawText(text[0].c_str(), GetCenteredTextX(text[0], 20), 100, 20, LIGHTGRAY);
  DrawText(text[1].c_str(), GetCenteredTextX(text[1], 20), 125, 20, LIGHTGRAY);

  // Draw Menu Buttons
  for (const auto &btn : menuButtons) {
    if (CheckCollisionPointRec(GetMousePosition(), btn.bounds)) {
      DrawRectangleRec(btn.bounds, LIGHTGRAY);
      DrawText(btn.label.c_str(), GetCenteredTextX(btn.label, 20),
               static_cast<int>(btn.bounds.y) + 5, 20, WHITE);
    } else {
      DrawRectangleRec(btn.bounds, GRAY);
      DrawText(btn.label.c_str(), GetCenteredTextX(btn.label, 20),
               static_cast<int>(btn.bounds.y) + 5, 20, WHITE);
    }
  }
}

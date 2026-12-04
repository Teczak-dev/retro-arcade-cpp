#pragma once

#include "MenuManager.hpp"
#include "raylib.h"
#include <string>
#include <vector>

class MenuManager;

struct MenuButton {
  Rectangle bounds;
  std::string label;
  GameState targetState;
};

class MainMenu {
public:
  MainMenu();
  ~MainMenu();
  void Update(MenuManager &instanceMenuManager);
  void Draw();

private:
  std::vector<MenuButton> menuButtons = {
      {{100, 300, 75, 30}, "Tic Tac Toe", STATE_TIC_TAC_TOE},
      {{100, 350, 75, 30}, "MINESWEEPER", STATE_MINESWEEPER},
      {{100, 400, 75, 30}, "BATTLESHIPS", STATE_BATTLESHIPS},
      {{100, 450, 75, 30}, "MASTERMIND", STATE_MASTERMIND},
      {{100, 500, 75, 30}, "SCORES", STATE_SCORES},
  };
};

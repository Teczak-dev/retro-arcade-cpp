#include "MenuManager.hpp"
#include "MainMenu.hpp"
#include "ScoreManager.hpp"
#include "raylib.h"

MenuManager::MenuManager() : currentState(STATE_MENU) {}

MenuManager::~MenuManager() {}

GameState MenuManager::getCurrentState() const { return currentState; }

void MenuManager::setCurrentState(GameState state) { currentState = state; }

void MenuManager::updateMenu(MainMenu &instanceMainMenu) {
  // Logic xD
  if (currentState == STATE_MENU) {
    instanceMainMenu.Update(*this);
  }
  if (IsKeyPressed(KEY_TAB) && currentState != STATE_MENU)
    setCurrentState(STATE_MENU);
}

void MenuManager::displayMenu(MainMenu &instanceMainMenu,
                              ScoreManager &instanceScoreManager) const {
  // display xD
  if (currentState == STATE_MENU)
    instanceMainMenu.Draw();
  else if (currentState == STATE_TIC_TAC_TOE)
    DrawText("TIC_TAC_TOE", 10, 30, 10, WHITE);
  else if (currentState == STATE_MINESWEEPER)
    DrawText("MINESWEEPER", 10, 30, 10, WHITE);
  else if (currentState == STATE_BATTLESHIPS)
    DrawText("BATTLESHIPS", 10, 30, 10, WHITE);
  else if (currentState == STATE_MASTERMIND)
    DrawText("MASTERMIND", 10, 30, 10, WHITE);
  else if (currentState == STATE_SCORES) {
    instanceScoreManager.DrawTable();
  }
}

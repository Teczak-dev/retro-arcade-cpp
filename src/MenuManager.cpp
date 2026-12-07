#include "MenuManager.hpp"
#include "MainMenu.hpp"
#include "ScoreManager.hpp"
#include "TicTacToe.hpp"
#include "raylib.h"

MenuManager::MenuManager() : currentState(STATE_MENU) {}

MenuManager::~MenuManager() {}

GameState MenuManager::getCurrentState() const { return currentState; }

void MenuManager::setCurrentState(GameState state) { currentState = state; }

void MenuManager::updateMenu(MainMenu &instanceMainMenu,
                             ScoreManager &instanceScoreManager,
                             TicTacToe &instanceTicTacToe) {
  if (currentState == STATE_MENU)
    instanceMainMenu.Update(*this);
  else if (currentState == STATE_TIC_TAC_TOE)
    instanceTicTacToe.Update(instanceScoreManager);
  if (IsKeyPressed(KEY_TAB) && currentState != STATE_MENU) {
    if (currentState == STATE_TIC_TAC_TOE)
      instanceTicTacToe.Reset();
    setCurrentState(STATE_MENU);
  }
}

void MenuManager::displayMenu(MainMenu &instanceMainMenu,
                              ScoreManager &instanceScoreManager,
                              TicTacToe &instanceTicTacToe) const {
  // display xD
  if (currentState == STATE_MENU)
    instanceMainMenu.Draw();
  else if (currentState == STATE_TIC_TAC_TOE)
    instanceTicTacToe.Draw();
  else if (currentState == STATE_MINESWEEPER)
    DrawText("Press TAB to Return", 10, 30, 15, WHITE);
  else if (currentState == STATE_BATTLESHIPS)
    DrawText("Press TAB to Return", 10, 30, 15, WHITE);
  else if (currentState == STATE_MASTERMIND)
    DrawText("Press TAB to Return", 10, 30, 15, WHITE);
  else if (currentState == STATE_SCORES) {
    instanceScoreManager.DrawTable();
  }
}

#pragma once

class MainMenu;
class ScoreManager;

enum GameState {
  STATE_MENU,
  STATE_TIC_TAC_TOE,
  STATE_MINESWEEPER,
  STATE_BATTLESHIPS,
  STATE_MASTERMIND,
  STATE_SCORES
};

class MenuManager {
public:
  MenuManager();
  ~MenuManager();

  GameState getCurrentState() const;
  void setCurrentState(GameState state);
  void updateMenu(MainMenu &instanceMainMenu);
  void displayMenu(MainMenu &instanceMainMenu,
                   ScoreManager &instanceScoreManager) const;

private:
  GameState currentState;
};

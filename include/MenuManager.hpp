#pragma once

class MainMenu;
class ScoreManager;

class TicTacToe;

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

  void updateMenu(MainMenu &instanceMainMenu,
                  ScoreManager &instanceScoreManager,
                  TicTacToe &instanceTicTacToe);

  void displayMenu(MainMenu &instanceMainMenu,
                   ScoreManager &instanceScoreManager,
                   TicTacToe &instanceTicTacToe) const;

private:
  GameState currentState;
};

#pragma once
#include <vector>

enum class GameMode { PVP, PVC }; // 1v1 lokalnie lub 1vCPU
enum class MatchResult { PLAYING, X_WINS, O_WINS, DRAW };

class ScoreManager;

class TicTacToe {
public:
  TicTacToe();
  ~TicTacToe();

  void Reset();
  void Reset(int size, GameMode selectedMode);
  bool MakeMove(int row, int col);

  MatchResult CheckWinner() const;

  void MakeCpuMove();

  void Update(ScoreManager &instanceScoreManager);

  void Draw() const;

private:
  std::vector<std::vector<char>> board;
  char currentPlayer = 'X';
  char humanSymbol = 'X';

  int boardSize;
  int winLength;

  bool scoreSaved = false;

  GameMode mode = GameMode::PVC;
  MatchResult result = MatchResult::PLAYING;
};

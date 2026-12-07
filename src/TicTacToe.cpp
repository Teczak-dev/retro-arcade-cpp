#include "TicTacToe.hpp"
#include "Methods.hpp"
#include "ScoreManager.hpp"
#include "raylib.h"
#include <iostream>

const int BOARD_X = 415;
const int BOARD_Y = 150;
const int BOARD_SIZE_PX = 450;
int cellSize{};

TicTacToe::TicTacToe() { Reset(3, GameMode::PVP); }

TicTacToe::~TicTacToe() {}

void TicTacToe::Reset() { Reset(boardSize, mode); }
void TicTacToe::Reset(int size, GameMode selectedMode) {
  const char symbols[2] = {'X', 'O'};
  boardSize = size;
  winLength = (size == 3) ? 3 : 4;
  mode = selectedMode;
  currentPlayer = symbols[GetRandomValue(0, 1)];
  if (selectedMode == GameMode::PVC)
    humanSymbol = symbols[GetRandomValue(0, 1)];
  result = MatchResult::PLAYING;
  scoreSaved = false;
  cellSize = BOARD_SIZE_PX / boardSize;
  board.assign(boardSize, std::vector<char>(boardSize, ' '));
}

bool TicTacToe::MakeMove(int row, int col) {
  if (result != MatchResult::PLAYING || row < 0 || row >= boardSize ||
      col < 0 || col >= boardSize || board[row][col] != ' ')
    return false;

  board[row][col] = currentPlayer;
  std::cout << "Player " << currentPlayer << " made a move at (" << row << ", "
            << col << ")" << std::endl;

  result = CheckWinner();
  if (result == MatchResult::PLAYING)
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';

  return true;
}

MatchResult TicTacToe::CheckWinner() const {
  int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
  for (int row = 0; row < boardSize; ++row) {
    for (int col = 0; col < boardSize; ++col) {
      const char symbol = board[row][col];
      if (symbol == ' ')
        continue;

      for (const auto &direction : directions) {
        const int endRow = row + (winLength - 1) * direction[0];
        const int endCol = col + (winLength - 1) * direction[1];
        if (endRow < 0 || endRow >= boardSize || endCol < 0 ||
            endCol >= boardSize)
          continue;

        bool wins = true;
        for (int offset = 1; offset < winLength; ++offset) {
          if (board[row + offset * direction[0]][col + offset * direction[1]] !=
              symbol) {
            wins = false;
            break;
          }
        }
        if (wins)
          return (symbol == 'X') ? MatchResult::X_WINS : MatchResult::O_WINS;
      }
    }
  }

  for (const auto &row : board)
    for (char cell : row)
      if (cell == ' ')
        return MatchResult::PLAYING;

  return MatchResult::DRAW;
}

void TicTacToe::Update(ScoreManager &instanceScoreManager) {
  if (IsKeyPressed(KEY_R))
    Reset(boardSize, mode);

  if (IsKeyPressed(KEY_M)) {
    if (mode == GameMode::PVP) {
      mode = GameMode::PVC;
      Reset(boardSize, mode);
    } else {
      mode = GameMode::PVP;
      Reset(boardSize, mode);
    }
  }
  if (IsKeyPressed(KEY_B)) {
    int newSize = (boardSize == 3) ? 5 : 3;
    Reset(newSize, mode);
  }

  if (mode == GameMode::PVC && currentPlayer != humanSymbol &&
      result == MatchResult::PLAYING) {
    MakeCpuMove();
  } else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    Vector2 m = GetMousePosition();

    if (m.x >= BOARD_X && m.x < BOARD_X + BOARD_SIZE_PX && m.y >= BOARD_Y &&
        m.y < BOARD_Y + BOARD_SIZE_PX) {
      int col = static_cast<int>(m.x - BOARD_X) / cellSize;
      int row = static_cast<int>(m.y - BOARD_Y) / cellSize;

      if (MakeMove(row, col) && mode == GameMode::PVC &&
          currentPlayer != humanSymbol && result == MatchResult::PLAYING)
        MakeCpuMove();
    }
  }

  if (result != MatchResult::PLAYING && !scoreSaved) {
    bool playerWon = false;
    if (mode == GameMode::PVC) {
      playerWon = (result == MatchResult::X_WINS && humanSymbol == 'X') ||
                  (result == MatchResult::O_WINS && humanSymbol == 'O');
    } else {
      playerWon = (result == MatchResult::X_WINS);
    }

    int matchScore = 0;
    if (playerWon) {
      matchScore = 100; // Win
    } else if (result == MatchResult::DRAW) {
      matchScore = 50; // Draw
    }

    instanceScoreManager.RecordResult("tic_tac_toe", playerWon, matchScore,
                                      false);
    scoreSaved = true;
  }
}

void TicTacToe::Draw() const {
  int symbolFontSize = cellSize / 2;

  DrawText("Press TAB to Return", 10, 10, 20, WHITE);

  DrawText("TIC TAC TOE", GetCenteredTextX("TIC TAC TOE", 40), 50, 40, WHITE);

  if (result == MatchResult::PLAYING && mode == GameMode::PVP) {
    std::string text = "Turn : ";
    text += std::string(1, currentPlayer);
    DrawText(text.c_str(), GetCenteredTextX(text, 20),
             (BOARD_Y + BOARD_SIZE_PX) + 10, 20, WHITE);
    DrawText("Mode: 1v1, available to switch to 1vCPU mode( Press M )",
             GetCenteredTextX(
                 "Mode: 1v1, available to switch to 1vCPU mode( Press M )", 20),
             (BOARD_Y + BOARD_SIZE_PX) + 40, 20, WHITE);

  } else if (result == MatchResult::PLAYING && mode == GameMode::PVC) {
    std::string text = "You are ";
    text += std::string(1, humanSymbol);
    DrawText(text.c_str(), GetCenteredTextX(text, 20),
             (BOARD_Y + BOARD_SIZE_PX) + 10, 20, WHITE);

    DrawText("Mode: 1vCPU, available to switch to 1v1 mode( Press M )",
             GetCenteredTextX(
                 "Mode: 1vCPU, available to switch to 1v1 mode( Press M )", 20),
             (BOARD_Y + BOARD_SIZE_PX) + 40, 20, WHITE);
  } else if (result == MatchResult::X_WINS || result == MatchResult::O_WINS) {
    if (mode == GameMode::PVP) { // Display result for player vs player mode
      std::string text = "Player ";

      if (result == MatchResult::X_WINS)
        text += "X Wins!";
      else
        text += "O Wins!";
      text += " Press R to restart";
      DrawText(text.c_str(), GetCenteredTextX(text, 30), 110, 30, WHITE);

    } else if (mode == GameMode::PVC) { // Display result for player vs CPU mode
      std::string text = "You ";
      if (humanSymbol == 'X' && result == MatchResult::X_WINS)
        text += "Win!";
      else if (humanSymbol == 'O' && result == MatchResult::O_WINS)
        text += "Win!";
      else
        text += "Lose!";
      text += " Press R to restart";
      DrawText(text.c_str(), GetCenteredTextX(text, 30), 110, 30, WHITE);
    }

  } else if (result == MatchResult::DRAW) {
    std::string text = "Draw! Press R to restart";
    DrawText(text.c_str(), GetCenteredTextX(text, 30), 110, 30, WHITE);
  }

  for (int r = 0; r < boardSize; ++r) {
    for (int c = 0; c < boardSize; ++c) {
      int x = BOARD_X + c * cellSize;
      int y = BOARD_Y + r * cellSize;
      DrawRectangleLines(x, y, cellSize, cellSize, LIGHTGRAY);
      if (board[r][c] != ' ') {
        std::string s(1, board[r][c]);
        DrawText(s.c_str(),
                 x + (cellSize - MeasureText(s.c_str(), symbolFontSize)) / 2,
                 y + (cellSize - symbolFontSize) / 2, symbolFontSize, WHITE);
      }
    }
  }

  if (result == MatchResult::PLAYING) {
    if (boardSize == 5)
      DrawText("Board: 5x5 (Press B to switch 3x3/5x5)",
               GetCenteredTextX("Board: 5x5 (Press B to switch 3x3/5x5)", 20),
               (BOARD_Y + BOARD_SIZE_PX) + 70, 20, WHITE);
    else
      DrawText("Board: 3x3 (Press B to switch 3x3/5x5)",
               GetCenteredTextX("Board: 3x3 (Press B to switch 3x3/5x5)", 20),
               (BOARD_Y + BOARD_SIZE_PX) + 70, 20, WHITE);
  }
}

void TicTacToe::MakeCpuMove() {
  // Check if CPU can win in the next move
  for (int r = 0; r < boardSize; ++r) {
    for (int c = 0; c < boardSize; ++c) {
      if (board[r][c] == ' ') {
        board[r][c] = currentPlayer;
        bool wins = CheckWinner() == MatchResult::X_WINS ||
                    CheckWinner() == MatchResult::O_WINS;
        board[r][c] = ' ';
        if (wins) {
          MakeMove(r, c);
          return;
        }
      }
    }
  }
  // Check if the player can win in the next move and block them
  for (int r = 0; r < boardSize; ++r) {
    for (int c = 0; c < boardSize; ++c) {
      if (board[r][c] == ' ') {
        board[r][c] = humanSymbol;
        bool blocksWin = CheckWinner() == MatchResult::X_WINS ||
                         CheckWinner() == MatchResult::O_WINS;
        board[r][c] = ' ';
        if (blocksWin) {
          MakeMove(r, c);
          return;
        }
      }
    }
  }
  // If no winning move, make a random move ( focus on middle )
  const int center = boardSize / 2;
  if (board[center][center] == ' ') {
    MakeMove(center, center);
    return;
  }
  int row, col;
  do {
    row = GetRandomValue(0, boardSize - 1);
    col = GetRandomValue(0, boardSize - 1);
  } while (board[row][col] != ' ');
  MakeMove(row, col);
}

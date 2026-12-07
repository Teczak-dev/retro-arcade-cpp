#include "TicTacToe.hpp"
#include "Methods.hpp"
#include "ScoreManager.hpp"
#include "raylib.h"
#include <iostream>

// Const size of board
const int BOARD_X = 415;
const int BOARD_Y = 150;
const int BOARD_SIZE_PX = 450;
int cellSize{};

TicTacToe::TicTacToe() {
  Reset(3, GameMode::PVP);
  cellSize = BOARD_SIZE_PX / boardSize;
}

TicTacToe::~TicTacToe() {}

void TicTacToe::Reset(int size, GameMode selectedMode) {
  boardSize = size;
  winLength = (size == 3) ? 3 : 4;
  mode = selectedMode;
  currentPlayer = 'X';
  result = MatchResult::PLAYING;
  scoreSaved = false;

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
  for (int i = 0; i < 3; ++i) {
    // check for a win in row or col
    if (board[i][0] != ' ' && board[i][0] == board[i][1] &&
        board[i][1] == board[i][2])
      return (board[i][1] == 'X') ? MatchResult::X_WINS : MatchResult::O_WINS;

    if (board[0][i] != ' ' && board[0][i] == board[1][i] &&
        board[1][i] == board[2][i])
      return (board[1][i] == 'X') ? MatchResult::X_WINS : MatchResult::O_WINS;

    if (board[1][1] != ' ') {
      if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return (board[1][1] == 'X') ? MatchResult::X_WINS : MatchResult::O_WINS;
      else if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return (board[1][1] == 'X') ? MatchResult::X_WINS : MatchResult::O_WINS;
    }
  }
  int sum = 0;
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      if (board[i][j] == ' ')
        sum++;
    }
  }
  if (sum == 0)
    return MatchResult::DRAW;
  return MatchResult::PLAYING;
}

void TicTacToe::Update(ScoreManager &instanceScoreManager) {
  if (IsKeyPressed(KEY_R))
    Reset(boardSize, mode);

  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    Vector2 m = GetMousePosition();

    if (m.x >= BOARD_X && m.x < BOARD_X + BOARD_SIZE_PX && m.y >= BOARD_Y &&
        m.y < BOARD_Y + BOARD_SIZE_PX) {
      int col = static_cast<int>(m.x - BOARD_X) / cellSize;
      int row = static_cast<int>(m.y - BOARD_Y) / cellSize;
      MakeMove(row, col);
      std::cout << "Mouse Clicked at: (" << row << ", " << col << ")"
                << std::endl;
    }
  }

  if (result != MatchResult::PLAYING && !scoreSaved) {
    instanceScoreManager.RecordResult(
        "tic_tac_toe", (result == MatchResult::X_WINS) ? 1 : 0, 1, false);
    scoreSaved = true;
  }
}

void TicTacToe::Draw() const {
  DrawText("TIC TAC TOE", GetCenteredTextX("TIC TAC TOE", 40), 50, 40, WHITE);

  if (result == MatchResult::PLAYING) {
    std::string text = "Turn : ";
    text += std::string(1, currentPlayer);
    DrawText(text.c_str(), GetCenteredTextX(text, 20),
             (BOARD_Y + BOARD_SIZE_PX) + 10, 20, WHITE);
  } else if (result == MatchResult::X_WINS || result == MatchResult::O_WINS) {
    std::string text = "";
    if (result == MatchResult::X_WINS)
      text += "X Wins!";
    else
      text += "O Wins!";
    text += " Press R to restart";
    DrawText(text.c_str(), GetCenteredTextX(text, 30), 110, 30, WHITE);
  }

  for (int r = 0; r < boardSize; ++r) {
    for (int c = 0; c < boardSize; ++c) {
      int x = BOARD_X + c * cellSize;
      int y = BOARD_Y + r * cellSize;
      DrawRectangleLines(x, y, cellSize, cellSize, LIGHTGRAY);
      if (board[r][c] != ' ') {
        std::string s(1, board[r][c]);
        DrawText(s.c_str(), x + (cellSize - MeasureText(s.c_str(), 50)) / 2,
                 y + (cellSize - 50) / 2, 50, WHITE);
      }
    }
  }
}

void TicTacToe::MakeCpuMove() {}

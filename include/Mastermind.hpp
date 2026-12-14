#pragma once

#include "raylib.h"
#include <vector>

struct GuessRow {
  std::vector<Color> guess; // player selected colors
  int exactMatches =
      0; // number of colors that are correct and in the correct position
  int colorMatches =
      0; // number of colors that are correct but in the wrong position
};

class Mastermind {
public:
  Mastermind();
  ~Mastermind();

private:
  const int CODE_LENGTH = 4;
  const int MAX_ATTEMPTS = 10;
  const Color COLORS[6] = {RED, GREEN, BLUE, YELLOW, PURPLE, ORANGE};

  std::vector<Color> secretCode;
  std::vector<GuessRow> history;
  std::vector<int> currentGuess; // -1 empty
  int activeSlot = 0;
  bool gameOver = false;
  bool playerWon = false;
  bool scoreSaved = false;
};

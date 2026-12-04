#include "Methods.hpp"
#include "raylib.h"

int GetCenteredTextX(const std::string &text, int fontSize) {
  return (GetScreenWidth() - MeasureText(text.c_str(), fontSize)) / 2;
}

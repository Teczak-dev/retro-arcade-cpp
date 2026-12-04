#include "ScoreManager.hpp"
#include "Methods.hpp"
#include "raylib.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

struct Record {
  std::string gameId;
  int w1, w2, w3, w4;
};

ScoreManager::ScoreManager(const std::string &path) {
  filePath = path;
  stats.push_back({"tic_tac_toe", "Tic Tac Toe", 0, 0, 0, 0});
  stats.push_back({"minesweeper", "MINESWEEPER", 0, 0, 0, 0});
  stats.push_back({"battleships", "BATTLESHIPS", 0, 0, 0, 0});
  stats.push_back({"mastermind", "MASTERMIND", 0, 0, 0, 0});
  if (!LoadFromFile()) {
    saveError = !SaveToFile();
  }
}

ScoreManager::~ScoreManager() {}

bool ScoreManager::LoadFromFile() {
  std::ifstream file(filePath);

  if (!file.is_open())
    return false;

  std::vector<Record> result;
  std::string line;

  if (!std::getline(file, line) || line.empty())
    return false;

  while (std::getline(file, line)) {
    if (line.empty())
      continue;

    std::stringstream ss(line);
    Record r;
    char s1, s2, s3; // semicolon

    if (!std::getline(ss, r.gameId, ';') || r.gameId.empty())
      return false;

    if (!(ss >> r.w1 >> s1 >> r.w2 >> s2 >> r.w3 >> s3 >> r.w4))
      return false;

    if (s1 != ';' || s2 != ';' || s3 != ';')
      return false;

    std::string rest;
    if (ss >> rest)
      return false;
    result.push_back(r);
  }

  if (result.empty())
    return false;

  file.close();
  for (auto &stat : stats) {
    for (size_t i = 0; i < result.size(); ++i) {
      if (result[i].gameId == stat.gameId) {
        stat.played = result[i].w1;
        stat.wins = result[i].w2;
        stat.bestScore = result[i].w3;
        stat.lastScore = result[i].w4;
      }
    }
  }

  return true;
}

bool ScoreManager::SaveToFile() const {
  std::filesystem::path p(filePath);
  if (p.has_parent_path()) {
    std::filesystem::create_directories(p.parent_path());
  }
  std::ofstream file(filePath);
  if (!file.is_open())
    return false;

  file << "game;played;wins;best_score;last_score\n";
  for (const auto &r : stats) {
    file << r.gameId << ';' << r.played << ';' << r.wins << ';' << r.bestScore
         << ';' << r.lastScore << '\n';
  }

  if (file.fail())
    return false;

  return true;
}

void ScoreManager::RecordResult(const std::string &gameId, bool won, int score,
                                bool lowerIsBetter) {
  for (auto &stat : stats) {
    if (stat.gameId == gameId) {
      stat.played++;
      if (won)
        stat.wins++;
      stat.lastScore = score;
      if (lowerIsBetter) {
        stat.bestScore = (score < stat.bestScore || stat.bestScore == 0)
                             ? score
                             : stat.bestScore;
      } else {
        stat.bestScore = (score > stat.bestScore) ? score : stat.bestScore;
      }
    }
  }
  saveError = !SaveToFile();
}

void ScoreManager::DrawTable() {
  if (saveError) {
    DrawText("Warning: Could not save scores to file!",
             GetCenteredTextX("Warning: Could not save scores to file!", 20),
             GetScreenHeight() / 2 - 10, 20, RED);
  } else {
    int colW = 190, rowH = 50;
    int startX = 165, startY = 160;
    const char *headers[5] = {"Game", "Played", "Wins", "Best Score",
                              "Last Score"};
    DrawText("SCORES", GetCenteredTextX("SCORES", 50), 60, 50, WHITE);
    DrawText("Press TAB to return to Menu",
             GetCenteredTextX("Press TAB to return to Menu", 20), 130, 20,
             LIGHTGRAY);
    for (int col = 0; col < 5; ++col) {
      DrawRectangle(startX + col * colW, startY, colW, rowH, DARKGRAY);
      DrawRectangleLines(startX + col * colW, startY, colW, rowH, GRAY);
      DrawText(headers[col], startX + col * colW + 15, startY + 15, 20, YELLOW);
    }

    for (size_t i = 0; i < stats.size(); ++i) {
      int y = startY + static_cast<int>(i + 1) * rowH;
      std::string rowData[5] = {
          stats[i].displayName, std::to_string(stats[i].played),
          std::to_string(stats[i].wins), std::to_string(stats[i].bestScore),
          std::to_string(stats[i].lastScore)};

      for (int col = 0; col < 5; ++col) {
        int x = startX + col * colW;
        DrawRectangleLines(x, y, colW, rowH, GRAY);
        DrawText(rowData[col].c_str(), x + 15, y + 15, 20, WHITE);
      }
    }
  }
}

const std::vector<GameStats> &ScoreManager::GetStats() const { return stats; }

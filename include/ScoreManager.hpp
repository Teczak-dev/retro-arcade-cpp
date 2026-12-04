#pragma once

#include <string>
#include <vector>

struct GameStats {
  std::string gameId;      // ex. "tic_tac_toe"
  std::string displayName; // ex. "Tic Tac Toe"
  int played = 0;
  int wins = 0;
  int bestScore = 0;
  int lastScore = 0;
};

class ScoreManager {
public:
  ScoreManager(const std::string &path = "data/scores.csv");
  ~ScoreManager();

  bool LoadFromFile();
  bool SaveToFile() const;
  void RecordResult(const std::string &gameId, bool won, int score,
                    bool lowerIsBetter = false);

  void DrawTable();
  const std::vector<GameStats> &GetStats() const;

private:
  std::string filePath = "data/scores.csv";
  std::vector<GameStats> stats;
  bool saveError = false;
};

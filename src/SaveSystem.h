#pragma once

#include <string>

struct SaveSnapshot {
    int width = 0;
    int height = 0;

    int headX = 0;
    int headY = 0;

    int fruitX = 0;
    int fruitY = 0;

    int score = 0;
    int highScore = 0;
    int direction = 0;
    int gameState = 0;

    int nTail = 0;
    int tailX[100] = {0};
    int tailY[100] = {0};
};

class SaveSystem {
public:
    static bool SaveToTextFile(const std::string& path, const SaveSnapshot& snapshot);
    static bool LoadFromTextFile(const std::string& path, SaveSnapshot& snapshot);
    static bool SaveHighScore(const std::string& path, int highScore);
    static bool LoadHighScore(const std::string& path, int& highScore);
};

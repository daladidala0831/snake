#pragma once

#include <string>

extern bool isGameOver;
extern const int mWidth;
extern const int mHeight;
extern int headX, headY, fruitX, fruitY, mScore;
extern int mHighScore;

enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
enum eGameState { GAME_START = 0, GAME_RUNNING, GAME_PAUSED, GAME_ENDED };

extern eDirection dir;
extern eGameState gameState;
extern std::string statusText;
extern const std::string kSaveFilePath;
extern int tailX[100], tailY[100];
extern int nTail;

void Initial();
const char* GetStateText();
void SaveGame();
void LoadGame();
void Logic();
void GameRun();

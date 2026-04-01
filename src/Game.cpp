#include "Game.h"

#include <chrono>
#include <cstdlib>
#include <thread>

#include "Food.h"
#include "Input.h"
#include "Renderer.h"
#include "SaveSystem.h"
#include "Snake.h"

bool isGameOver;
const int mWidth = 20;
const int mHeight = 20;
int headX, headY, fruitX, fruitY, mScore;
int mHighScore = 0;
eDirection dir;
eGameState gameState;
std::string statusText;
const std::string kSaveFilePath = "snake_save.txt";
const std::string kHighScoreFilePath = "snake_highscore.txt";
int tailX[100], tailY[100];
int nTail;

void Initial()
{
    isGameOver = false;
    dir = STOP;
    gameState = GAME_START;
    statusText = "按 WASD 开始，P 暂停/继续，K 存档，L 读档，R 死亡后重开，X 退出";
    headX = mWidth / 2;
    headY = mHeight / 2;
    fruitX = rand() % (mWidth - 2) + 1;
    fruitY = rand() % (mHeight - 2) + 1;
    mScore = 0;
    if (mHighScore < 0)
    {
        mHighScore = 0;
    }
    nTail = 1;
    for (int i = 0; i < 100; i++)
    {
        tailX[i] = 0;
        tailY[i] = 0;
    }
}

const char* GetStateText()
{
    switch (gameState)
    {
        case GAME_START:
            return "开始";
        case GAME_RUNNING:
            return "运行中";
        case GAME_PAUSED:
            return "已暂停";
        case GAME_ENDED:
            return "已结束";
        default:
            return "未知";
    }
}

void SaveGame()
{
    SaveSnapshot snapshot;
    snapshot.width = mWidth;
    snapshot.height = mHeight;
    snapshot.headX = headX;
    snapshot.headY = headY;
    snapshot.fruitX = fruitX;
    snapshot.fruitY = fruitY;
    snapshot.score = mScore;
    snapshot.highScore = mHighScore;
    snapshot.direction = static_cast<int>(dir);
    snapshot.gameState = static_cast<int>(gameState);
    snapshot.nTail = nTail;

    for (int i = 0; i < nTail; i++)
    {
        snapshot.tailX[i] = tailX[i];
        snapshot.tailY[i] = tailY[i];
    }

    if (SaveSystem::SaveToTextFile(kSaveFilePath, snapshot))
    {
        statusText = "存档成功：snake_save.txt";
    }
    else
    {
        statusText = "存档失败";
    }
}

void LoadGame()
{
    SaveSnapshot snapshot;
    if (!SaveSystem::LoadFromTextFile(kSaveFilePath, snapshot))
    {
        statusText = "读档失败";
        return;
    }

    if (snapshot.width != mWidth || snapshot.height != mHeight)
    {
        statusText = "读档失败：地图尺寸不匹配";
        return;
    }

    headX = snapshot.headX;
    headY = snapshot.headY;
    fruitX = snapshot.fruitX;
    fruitY = snapshot.fruitY;
    mScore = snapshot.score;
    mHighScore = snapshot.highScore;
    if (mHighScore < mScore)
    {
        mHighScore = mScore;
    }
    SaveSystem::SaveHighScore(kHighScoreFilePath, mHighScore);
    dir = static_cast<eDirection>(snapshot.direction);

    if (snapshot.gameState < GAME_START || snapshot.gameState > GAME_ENDED)
    {
        gameState = GAME_START;
    }
    else
    {
        gameState = static_cast<eGameState>(snapshot.gameState);
    }

    nTail = snapshot.nTail;
    for (int i = 0; i < nTail; i++)
    {
        tailX[i] = snapshot.tailX[i];
        tailY[i] = snapshot.tailY[i];
    }

    statusText = "读档成功：snake_save.txt";
}

void Logic()
{
    if (gameState == GAME_PAUSED || gameState == GAME_ENDED)
    {
        return;
    }

    if (gameState == GAME_START || dir == STOP)
    {
        return;
    }

    int oldHeadX = headX;
    int oldHeadY = headY;

    switch (dir)
    {
        case LEFT:
            headX--;
            break;
        case RIGHT:
            headX++;
            break;
        case UP:
            headY--;
            break;
        case DOWN:
            headY++;
            break;
        default:
            break;
    }

    if (headX <= 0 || headX >= mWidth - 1 || headY < 0 || headY >= mHeight)
    {
        if (headX < 0)
        {
            headX = 0;
        }
        else if (headX >= mWidth)
        {
            headX = mWidth - 1;
        }

        if (headY < 0)
        {
            headY = 0;
        }
        else if (headY >= mHeight)
        {
            headY = mHeight - 1;
        }

        gameState = GAME_ENDED;
        statusText = "游戏结束：撞墙";
        return;
    }

    int previousHighScore = mHighScore;
    FoodHandleEat();
    if (mHighScore > previousHighScore)
    {
        SaveSystem::SaveHighScore(kHighScoreFilePath, mHighScore);
    }
    SnakeMoveBody(oldHeadX, oldHeadY);
    SnakeCheckSelfCollision();
}

void GameRun()
{
    int loadedHighScore = 0;
    if (SaveSystem::LoadHighScore(kHighScoreFilePath, loadedHighScore))
    {
        mHighScore = loadedHighScore;
    }

    Initial();
#ifdef _WIN32
    InitDoubleBuffer();
#endif
    const int frameDelayMs = 150;
    while (!isGameOver)
    {
        Draw();
        Input();
        Logic();
        std::this_thread::sleep_for(std::chrono::milliseconds(frameDelayMs));
    }

    system("pause");
#ifdef _WIN32
    ShutdownDoubleBuffer();
#endif
}

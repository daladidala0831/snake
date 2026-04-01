#include "Snake.h"

#include "Game.h"

void SnakeMoveBody(int oldHeadX, int oldHeadY)
{
    int prevX = oldHeadX;
    int prevY = oldHeadY;
    int prev2X, prev2Y;
    for (int i = 0; i < nTail; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
}

void SnakeCheckSelfCollision()
{
    for (int i = 0; i < nTail; i++)
    {
        if (headX == tailX[i] && headY == tailY[i])
        {
            gameState = GAME_ENDED;
            statusText = "游戏结束：撞到自己";
            break;
        }
    }
}

#include "Input.h"

#include <conio.h>

#include "Game.h"

void Input()
{
    if (_kbhit())
    {
        switch (_getch())
        {
            case 'a':
                if (gameState == GAME_START)
                    gameState = GAME_RUNNING;
                dir = LEFT;
                break;
            case 'd':
                if (gameState == GAME_START)
                    gameState = GAME_RUNNING;
                dir = RIGHT;
                break;
            case 'w':
                if (gameState == GAME_START)
                    gameState = GAME_RUNNING;
                dir = UP;
                break;
            case 's':
                if (gameState == GAME_START)
                    gameState = GAME_RUNNING;
                dir = DOWN;
                break;
            case 'p':
            case 'P':
                if (gameState == GAME_RUNNING)
                {
                    gameState = GAME_PAUSED;
                    statusText = "已暂停";
                }
                else if (gameState == GAME_PAUSED)
                {
                    gameState = GAME_RUNNING;
                    statusText = "继续游戏";
                }
                break;
            case 'k':
            case 'K':
                SaveGame();
                break;
            case 'l':
            case 'L':
                LoadGame();
                break;
            case 'r':
            case 'R':
                if (gameState == GAME_ENDED)
                {
                    Initial();
                    statusText = "已重新开始";
                }
                break;
            case 'x':
                isGameOver = true;
                break;
            default:
                break;
        }
    }
}

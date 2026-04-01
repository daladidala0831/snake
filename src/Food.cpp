#include "Food.h"

#include <cstdlib>

#include "Game.h"

void FoodResetRandom()
{
    fruitX = rand() % (mWidth - 2) + 1;
    fruitY = rand() % (mHeight - 2) + 1;
}

void FoodHandleEat()
{
    if (headX == fruitX && headY == fruitY)
    {
        mScore += 10;
        if (mScore > mHighScore)
        {
            mHighScore = mScore;
        }
        FoodResetRandom();
        nTail++;
    }
}

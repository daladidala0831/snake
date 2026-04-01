#include "SaveSystem.h"

#include <fstream>

bool SaveSystem::SaveToTextFile(const std::string& path, const SaveSnapshot& snapshot)
{
    std::ofstream out(path);
    if (!out)
    {
        return false;
    }

    out << "SIZE " << snapshot.width << " " << snapshot.height << "\n";
    out << "HEAD " << snapshot.headX << " " << snapshot.headY << "\n";
    out << "FRUIT " << snapshot.fruitX << " " << snapshot.fruitY << "\n";
    out << "SCORE " << snapshot.score << "\n";
    out << "HIGHSCORE " << snapshot.highScore << "\n";
    out << "DIR " << snapshot.direction << "\n";
    out << "STATE " << snapshot.gameState << "\n";
    out << "TAIL " << snapshot.nTail << "\n";

    for (int i = 0; i < snapshot.nTail; i++)
    {
        out << snapshot.tailX[i] << " " << snapshot.tailY[i] << "\n";
    }

    return true;
}

bool SaveSystem::LoadFromTextFile(const std::string& path, SaveSnapshot& snapshot)
{
    std::ifstream in(path);
    if (!in)
    {
        return false;
    }

    SaveSnapshot loaded;
    std::string tag;

    if (!(in >> tag >> loaded.width >> loaded.height) || tag != "SIZE")
    {
        return false;
    }

    if (!(in >> tag >> loaded.headX >> loaded.headY) || tag != "HEAD")
    {
        return false;
    }

    if (!(in >> tag >> loaded.fruitX >> loaded.fruitY) || tag != "FRUIT")
    {
        return false;
    }

    if (!(in >> tag >> loaded.score) || tag != "SCORE")
    {
        return false;
    }

    if (!(in >> tag))
    {
        return false;
    }

    if (tag == "HIGHSCORE")
    {
        if (!(in >> loaded.highScore))
        {
            return false;
        }

        if (!(in >> tag >> loaded.direction) || tag != "DIR")
        {
            return false;
        }
    }
    else if (tag == "DIR")
    {
        if (!(in >> loaded.direction))
        {
            return false;
        }
        loaded.highScore = loaded.score;
    }
    else
    {
        return false;
    }

    if (!(in >> tag >> loaded.gameState) || tag != "STATE")
    {
        return false;
    }

    if (!(in >> tag >> loaded.nTail) || tag != "TAIL")
    {
        return false;
    }

    if (loaded.nTail < 0 || loaded.nTail > 100)
    {
        return false;
    }

    for (int i = 0; i < loaded.nTail; i++)
    {
        if (!(in >> loaded.tailX[i] >> loaded.tailY[i]))
        {
            return false;
        }
    }

    if (loaded.highScore < loaded.score)
    {
        loaded.highScore = loaded.score;
    }

    snapshot = loaded;
    return true;
}

bool SaveSystem::SaveHighScore(const std::string& path, int highScore)
{
    std::ofstream out(path);
    if (!out)
    {
        return false;
    }

    out << "HIGHSCORE " << highScore << "\n";
    return true;
}

bool SaveSystem::LoadHighScore(const std::string& path, int& highScore)
{
    std::ifstream in(path);
    if (!in)
    {
        return false;
    }

    std::string tag;
    int value = 0;
    if (!(in >> tag >> value) || tag != "HIGHSCORE")
    {
        return false;
    }

    if (value < 0)
    {
        value = 0;
    }

    highScore = value;
    return true;
}

#include "Renderer.h"

#include <iostream>
#include <string>
#include <vector>

#include "Game.h"

#ifdef _WIN32
#include <windows.h>

HANDLE gOriginalConsole = INVALID_HANDLE_VALUE;
HANDLE gConsoleBuffers[2] = { INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE };
int gActiveBufferIndex = 0;
const WORD kDefaultColor = 0x86;
const WORD kHeadColor = 0x8A;
const WORD kFruitColor = 0x84;

void InitDoubleBuffer()
{
    gOriginalConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    for (int i = 0; i < 2; i++)
    {
        gConsoleBuffers[i] = CreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            CONSOLE_TEXTMODE_BUFFER,
            nullptr
        );

        CONSOLE_CURSOR_INFO cursorInfo;
        cursorInfo.dwSize = 1;
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(gConsoleBuffers[i], &cursorInfo);
    }

    SetConsoleActiveScreenBuffer(gConsoleBuffers[gActiveBufferIndex]);
}

void ShutdownDoubleBuffer()
{
    if (gOriginalConsole != INVALID_HANDLE_VALUE)
    {
        SetConsoleActiveScreenBuffer(gOriginalConsole);
    }

    for (int i = 0; i < 2; i++)
    {
        if (gConsoleBuffers[i] != INVALID_HANDLE_VALUE)
        {
            CloseHandle(gConsoleBuffers[i]);
            gConsoleBuffers[i] = INVALID_HANDLE_VALUE;
        }
    }
}

void PresentFrame(const std::wstring& frame)
{
    int backBufferIndex = 1 - gActiveBufferIndex;
    HANDLE backBuffer = gConsoleBuffers[backBufferIndex];

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(backBuffer, &csbi);
    COORD origin = { 0, 0 };
    DWORD written = 0;
    DWORD cellCount = static_cast<DWORD>(csbi.dwSize.X) * static_cast<DWORD>(csbi.dwSize.Y);

    FillConsoleOutputCharacterW(backBuffer, L' ', cellCount, origin, &written);
    FillConsoleOutputAttribute(backBuffer, kDefaultColor, cellCount, origin, &written);

    SetConsoleCursorPosition(backBuffer, origin);
    WriteConsoleW(backBuffer, frame.c_str(), static_cast<DWORD>(frame.size()), &written, nullptr);

    SHORT x = 0;
    SHORT y = 0;
    for (wchar_t ch : frame)
    {
        if (ch == L'\n')
        {
            x = 0;
            y++;
            continue;
        }

        WORD color = kDefaultColor;
        if (ch == L'Ｏ')
        {
            color = kHeadColor;
        }
        else if (ch == L'Ｆ')
        {
            color = kFruitColor;
        }

        const SHORT cellWidth = (ch > 0xFF) ? 2 : 1;
        COORD pos = { x, y };
        FillConsoleOutputAttribute(backBuffer, color, cellWidth, pos, &written);
        x += cellWidth;
    }

    SetConsoleActiveScreenBuffer(backBuffer);
    gActiveBufferIndex = backBufferIndex;
}
#endif

static std::wstring ToWide(const std::string& text)
{
#ifdef _WIN32
    if (text.empty())
    {
        return L"";
    }

    int wideLen = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    if (wideLen <= 0)
    {
        return L"";
    }

    std::wstring result(static_cast<size_t>(wideLen - 1), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, &result[0], wideLen);
    return result;
#else
    std::wstring result;
    result.reserve(text.size());
    for (unsigned char ch : text)
    {
        result.push_back(static_cast<wchar_t>(ch));
    }
    return result;
#endif
}

void Draw()
{
    auto CharWidth = [](wchar_t ch) {
        return (ch > 0xFF) ? 2 : 1;
    };

    auto DisplayWidth = [&](const std::wstring& text) {
        int width = 0;
        for (wchar_t ch : text)
        {
            width += CharWidth(ch);
        }
        return width;
    };

    auto FitToWidth = [&](const std::wstring& text, int targetWidth) {
        std::wstring out;
        int current = 0;
        for (wchar_t ch : text)
        {
            int w = CharWidth(ch);
            if (current + w > targetWidth)
            {
                break;
            }
            out += ch;
            current += w;
        }

        while (current < targetWidth)
        {
            out += L' ';
            current += 1;
        }
        return out;
    };

    auto Repeat = [](wchar_t ch, int count) {
        return std::wstring(static_cast<size_t>(count), ch);
    };

    std::wstring frame;
    frame.reserve((mWidth + 50) * (mHeight + 4));

    const wchar_t* borderChar = L"＃";
    const wchar_t* headChar = L"Ｏ";
    const wchar_t* fruitChar = L"Ｆ";
    const wchar_t* tailChar = L"ｏ";
    const wchar_t* emptyChar = L"　";
    const std::wstring gap = L"　　";

    int renderHeadX = headX;
    int renderHeadY = headY;
    if (renderHeadX < 0)
    {
        renderHeadX = 0;
    }
    else if (renderHeadX >= mWidth)
    {
        renderHeadX = mWidth - 1;
    }
    if (renderHeadY < 0)
    {
        renderHeadY = 0;
    }
    else if (renderHeadY >= mHeight)
    {
        renderHeadY = mHeight - 1;
    }

    std::vector<std::wstring> boardLines;
    boardLines.reserve(static_cast<size_t>(mHeight + 2));

    std::wstring topBottom;
    for (int i = 0; i < mWidth; i++)
    {
        topBottom += borderChar;
    }
    boardLines.push_back(topBottom);

    for (int i = 0; i < mHeight; i++)
    {
        std::wstring row;
        for (int j = 0; j < mWidth; j++)
        {
            if (i == renderHeadY && j == renderHeadX)
            {
                row += headChar;
            }
            else if (j == 0 || j == mWidth - 1)
            {
                row += borderChar;
            }
            else if (i == fruitY && j == fruitX)
            {
                row += fruitChar;
            }
            else
            {
                bool hasTail = false;
                for (int k = 0; k < nTail; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        hasTail = true;
                        break;
                    }
                }
                row += (hasTail ? tailChar : emptyChar);
            }
        }
        boardLines.push_back(row);
    }
    boardLines.push_back(topBottom);

    const int panelWidth = 42;
    const int panelInnerWidth = panelWidth - 4;
    std::vector<std::wstring> panelLines;
    panelLines.reserve(static_cast<size_t>(mHeight + 2));

    panelLines.push_back(L"┏" + Repeat(L'━', panelWidth - 2) + L"┓");
    panelLines.push_back(L"┃ " + FitToWidth(L"贪吃蛇信息面板", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┣" + Repeat(L'━', panelWidth - 2) + L"┫");
    panelLines.push_back(L"┃ " + FitToWidth(ToWide("分数：" + std::to_string(mScore)), panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(ToWide("历史最高：" + std::to_string(mHighScore)), panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(ToWide(std::string("状态：") + GetStateText()), panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"操作说明", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"W/A/S/D：移动", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"P：暂停 / 继续", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"K：存档", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"L：读档", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"R：死亡后重开", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"X：退出", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(L"", panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┃ " + FitToWidth(ToWide("提示：" + statusText), panelInnerWidth) + L" ┃");
    panelLines.push_back(L"┗" + Repeat(L'━', panelWidth - 2) + L"┛");

    const size_t totalLines = (boardLines.size() > panelLines.size()) ? boardLines.size() : panelLines.size();
    for (size_t i = 0; i < totalLines; i++)
    {
        if (i < boardLines.size())
        {
            frame += boardLines[i];
        }
        else
        {
            frame += Repeat(L' ', mWidth);
        }

        frame += gap;

        if (i < panelLines.size())
        {
            frame += panelLines[i];
        }

        frame += L"\n";
    }

#ifdef _WIN32
    PresentFrame(frame);
#else
    std::wcout << frame;
#endif
}

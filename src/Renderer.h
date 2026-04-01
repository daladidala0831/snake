#pragma once

#include <string>

#ifdef _WIN32
void InitDoubleBuffer();
void ShutdownDoubleBuffer();
void PresentFrame(const std::wstring& frame);
#endif

void Draw();

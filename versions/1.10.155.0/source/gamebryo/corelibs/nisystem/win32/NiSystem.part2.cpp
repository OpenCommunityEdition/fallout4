#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x142971790
// NiGetCurrentTimeInSec   nisystem.cpp:34
namespace f4m_1429717a0 {
extern bool bFirst;
extern LARGE_INTEGER freq;
extern LARGE_INTEGER initial;

// Seconds since the first call (the counter's start is taken then).
float NiGetCurrentTimeInSec()
{
    if (bFirst) {
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&initial);
        bFirst = false;
    }
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return static_cast<float>(static_cast<double>(now.QuadPart - initial.QuadPart) / static_cast<double>(freq.QuadPart));
}
}   // namespace f4m_1429717a0

// @f4 0x142971800
// NiStandardizeFilePath   nisystem.cpp:56
namespace f4m_142971810 {
void NiStandardizeFilePath(char* path)
{
    if (path)
    {
        size_t length = strlen(path);
        size_t out = 0;
        bool previousSlash = false;
        for (size_t index = 0; index < length; ++index)
        {
            char current = path[index];
            char separator = current == '/' ? '\\' : current;
            bool isSlash = separator == '\\';
            if (!isSlash || !previousSlash || index <= 1)
            {
                path[out++] = separator;
                previousSlash = isSlash;
            }
        }
        path[out] = 0;
    }
}
}   // namespace f4m_142971810

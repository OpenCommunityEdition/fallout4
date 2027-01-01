#include <string.h>
#include <windows.h>

extern bool bFirst;
extern _LARGE_INTEGER freq;
extern _LARGE_INTEGER initial;

float NiGetCurrentTimeInSec() {
    if (bFirst) {
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&initial);
        bFirst = false;
    }
    _LARGE_INTEGER k_LARGE_INTEGER;
    QueryPerformanceCounter(&k_LARGE_INTEGER);
    return static_cast<float>(static_cast<double>(k_LARGE_INTEGER.QuadPart - initial.QuadPart) / static_cast<double>(freq.QuadPart));
}

void NiStandardizeFilePath(char *pcTempPath) {
    if (pcTempPath) {
        unsigned __int64 uiWrite = strlen(pcTempPath);
        unsigned __int64 uiLen = 0;
        bool bLastCharWasSlash = false;
        for (unsigned __int64 uiRead = 0; uiRead < uiWrite; ++uiRead) {
            char c = pcTempPath[uiRead];
            char separator = c == '/' ? '\\' : c;
            bool bThisCharIsSlash = separator == '\\';
            if (!bThisCharIsSlash || !bLastCharWasSlash || uiRead <= 1) {
                pcTempPath[uiLen++] = separator;
                bLastCharWasSlash = bThisCharIsSlash;
            }
        }
        pcTempPath[uiLen] = '\0';
    }
}

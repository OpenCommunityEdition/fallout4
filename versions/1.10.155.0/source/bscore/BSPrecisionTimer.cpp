#include <windows.h>
#include "bscore/bsprecisiontimer.h"

void BSPrecisionTimer::Initialize() {
    _LARGE_INTEGER k_LARGE_INTEGER;
    QueryPerformanceFrequency(&k_LARGE_INTEGER);
    fFrequencyMS = static_cast<float>(k_LARGE_INTEGER.QuadPart) * 0.001f;
    fFrequencyMSRecip = 1.0f / (static_cast<float>(k_LARGE_INTEGER.QuadPart) * 0.001f);
}

__int64 BSPrecisionTimer::GetTimer() {
    _LARGE_INTEGER k_LARGE_INTEGER;
    k_LARGE_INTEGER.QuadPart = 0;
    QueryPerformanceCounter(&k_LARGE_INTEGER);
    return k_LARGE_INTEGER.QuadPart;
}

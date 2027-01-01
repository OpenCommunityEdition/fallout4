#include <windows.h>
#include "bscore/bstimer.h"

__int64 BSTimer::GetHighPrecisionTime() const {
    _LARGE_INTEGER k_LARGE_INTEGER;
    k_LARGE_INTEGER.QuadPart = 0;
    QueryPerformanceCounter(&k_LARGE_INTEGER);
    return k_LARGE_INTEGER.QuadPart;
}

#pragma once
#include <intrin.h>
#include <windows.h>

namespace hkbInternal {

double hks_calculateFrequency();

inline unsigned __int64 hks_getPerfCounter() {
    LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    return count.QuadPart;
}

inline double hks_getPerfCounterFreq() {
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    return static_cast<double>(frequency.QuadPart);
}

inline unsigned __int64 hks_getCycles() { return __rdtsc(); }
inline double hks_getFrequencyInKilohertz() { return hks_calculateFrequency(); }

}  // namespace hkbInternal

#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x141b15890
// BSPrecisionTimer::Initialize   bsprecisiontimer.cpp:27
namespace f4m_141b158a0 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(int64_t* frequency);

extern float BSPrecisionTimer_fFrequencyMS;
extern float BSPrecisionTimer_fFrequencyMSRecip;

void BSPrecisionTimer_Initialize()
{
    int64_t frequency;
    QueryPerformanceFrequency(&frequency);
    const float ticksPerMillisecond = static_cast<float>(frequency) * 0.001f;
    const float millisecondsPerTick = 1.0f / ticksPerMillisecond;
    BSPrecisionTimer_fFrequencyMS = ticksPerMillisecond;
    BSPrecisionTimer_fFrequencyMSRecip = millisecondsPerTick;
}
}   // namespace f4m_141b158a0

// @f4 0x141b158e0
// BSPrecisionTimer::GetTimer   bsprecisiontimer.cpp:44
namespace f4m_141b158f0 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* count);

// src: Windows import (QueryPerformanceCounter); the current performance counter. Name unknown.
long long BSPrecisionTimer_GetTimer()
{
    long long count = 0;
    QueryPerformanceCounter(&count);
    return count;
}
}   // namespace f4m_141b158f0

// @f4 0x141b15910
// BSPrecisionTimerInitializer::BSPrecisionTimerInitializer   bsprecisiontimer.cpp:59
namespace f4m_141b15920 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* freq);
extern "C" float DAT_142c48d60;
extern "C" float DAT_142c4b194;
extern "C" float BSPrecisionTimer_fFrequencyMS;
extern "C" float BSPrecisionTimer_fFrequencyMSRecip;

extern "C" void* BSPrecisionTimerInitializer_ctor(void* self)
{
    long long freq;
    QueryPerformanceFrequency(&freq);
    float xmm1 = static_cast<float>(freq);
    xmm1 = xmm1 * DAT_142c4b194;
    float xmm0 = DAT_142c48d60 / xmm1;
    BSPrecisionTimer_fFrequencyMS = xmm1;
    BSPrecisionTimer_fFrequencyMSRecip = xmm0;
    return self;
}
}   // namespace f4m_141b15920

// @f4 0x142aecdb0
// `dynamic initializer for 'PrecisionTimerInitializer''   bsprecisiontimer.cpp:62
namespace f4m_142aecdc0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float DAT_142c48d60;
extern float DAT_142c4b194;
extern float BSPrecisionTimer_fFrequencyMS;
extern float BSPrecisionTimer_fFrequencyMSRecip;

void init_PrecisionTimerInitializer()
{
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    float ticks = (float)frequency.QuadPart * DAT_142c4b194;
    float value = DAT_142c48d60 / ticks;
    BSPrecisionTimer_fFrequencyMS = ticks;
    BSPrecisionTimer_fFrequencyMSRecip = value;
}
}   // namespace f4m_142aecdc0

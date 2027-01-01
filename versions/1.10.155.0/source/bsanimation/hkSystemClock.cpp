#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a8d940
// hkSystemClock::getTickCounter   hkwindowssystemclock.h:22
namespace f4m_141a8d950 {
uint64_t hkSystemClock_getTickCounter(void)
{
    return __rdtsc();
}
}   // namespace f4m_141a8d950

// @f4 0x141a8d950
// hkSystemClock::getTicksPerSecond   hkwindowssystemclock.h:54
namespace f4m_141a8d960 {
// Cached clock rate, in counter units per second.
extern unsigned __int64 freq;

extern "C" __declspec(dllimport) int QueryPerformanceCounter(__int64* count);
extern "C" __declspec(dllimport) int QueryPerformanceFrequency(__int64* frequency);

namespace hkSystemClock
{
unsigned __int64 getTickCounter();

// The delay loop's accumulator has to be re-read from memory every pass.
struct DelayLoop
{
    volatile int x; // src: reasoned
};

unsigned __int64 getTicksPerSecond()
{
    unsigned __int64 result = freq;
    if ( result == 0 )
    {
        double sum = 0.0;
        for ( __int64 i = 100; i != 0; --i )
        {
            unsigned __int64 before = getTickCounter();
            __int64 qticks;
            QueryPerformanceCounter(&qticks);

            DelayLoop delay;
            delay.x = 1;
            for ( __int64 j = 50000; j != 0; --j )
                delay.x = delay.x * delay.x + delay.x;

            unsigned __int64 after = getTickCounter();
            __int64 qticks2;
            QueryPerformanceCounter(&qticks2);
            QueryPerformanceFrequency((__int64*)&freq);

            sum = sum + (double)(after - before) / (double)(unsigned __int64)(qticks2 - qticks);
        }

        result = (unsigned __int64)(sum * 0.01 * (double)freq);
        freq = result;
    }
    return result;
}
}
}   // namespace f4m_141a8d960

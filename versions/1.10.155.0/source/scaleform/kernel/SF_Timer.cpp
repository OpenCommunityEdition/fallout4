#include <windows.h>
#include "scaleform/kernel/sf_timer.h"

extern Scaleform::Timer::TimerOverride *TimerOverrideInstance;

namespace Scaleform {

unsigned __int64 Timer::GetTicks() {
    return GetTickCount64() * 1000;
}

unsigned long Timer::GetTicksMs() {
    return GetTickCount64();
}

void Timer::initializeTimerSystem() {}

void Timer::shutdownTimerSystem() {}

unsigned __int64 Timer::GetRawTicks() {
    _LARGE_INTEGER k_LARGE_INTEGER;
    QueryPerformanceCounter(&k_LARGE_INTEGER);
    if (TimerOverrideInstance)
        return TimerOverrideInstance->GetRawTicks(k_LARGE_INTEGER.QuadPart);
    return k_LARGE_INTEGER.QuadPart;
}

void Timer::SetTimerOverride(Timer::TimerOverride *apTimerOverride) {
    TimerOverrideInstance = apTimerOverride;
}

Timer::TimerOverride *Timer::GetTimerOverride() {
    return TimerOverrideInstance;
}

}  // namespace Scaleform

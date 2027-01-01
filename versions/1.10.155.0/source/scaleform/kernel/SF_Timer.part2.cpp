#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421227f0
// Scaleform::Timer::GetProfileSeconds   sf_timer.cpp:57
namespace f4m_142122800 {
extern uint64_t StartTime;
extern uint32_t DAT_14657d380;
extern double DAT_142c68f10;

uint64_t Scaleform_Timer_GetProfileTicks();

double Scaleform_Timer_GetProfileSeconds()
{
    if ((DAT_14657d380 & 1) == 0)
    {
        DAT_14657d380 |= 1;
        StartTime = Scaleform_Timer_GetProfileTicks();
    }
    uint64_t elapsed = Scaleform_Timer_GetProfileTicks() - StartTime;
    return (double)elapsed * DAT_142c68f10;
}
}   // namespace f4m_142122800

// @f4 0x142122840
// Scaleform::Timer::GetProfileTicks   sf_timer.cpp:53
namespace f4m_142122850 {
struct CounterTarget_142122930;

struct TimerProvider_142122850
{
    virtual void unk00();
    virtual void unk08();
    virtual uint64_t unk10(uint64_t counter);   
    virtual uint64_t unk18(uint64_t frequency); 
};

extern CounterTarget_142122930* TimerOverrideInstance;
extern uint64_t perfFreq;

uint64_t Scaleform_Timer_GetProfileTicks()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    TimerProvider_142122850* provider = (*reinterpret_cast<TimerProvider_142122850**>(&TimerOverrideInstance));
    uint64_t ticks;
    if (provider != 0)
    {
        ticks = provider->unk10(counter.QuadPart);
        provider = (*reinterpret_cast<TimerProvider_142122850**>(&TimerOverrideInstance));
    }
    else
    {
        ticks = counter.QuadPart;
    }

    uint64_t frequency = perfFreq;
    if (frequency == 0)
    {
        LARGE_INTEGER freq;
        QueryPerformanceFrequency(&freq);
        frequency = freq.QuadPart;
        provider = (*reinterpret_cast<TimerProvider_142122850**>(&TimerOverrideInstance));
        perfFreq = frequency;
    }

    if (provider != 0)
        frequency = provider->unk18(frequency);

    return ticks * 1000000 / frequency;
}
}   // namespace f4m_142122850

// @f4 0x1421228d0
// Scaleform::Timer::GetRawFrequency   sf_timer.cpp:175
namespace f4m_1421228e0 {
struct LARGE_INTEGER_1421228e0
{
    int64_t QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER_1421228e0* lpFrequency);

namespace Scaleform
{
class Timer
{
public:
    class TimerOverride
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual uint64_t GetRawFrequency(uint64_t frequency);
    };

    static uint64_t GetRawFrequency();
};
}

extern Scaleform::Timer::TimerOverride* TimerOverrideInstance;
extern uint64_t perfFreq;

// src: PC_PDB_2019 0x1421228e0
uint64_t Scaleform::Timer::GetRawFrequency()
{
    LARGE_INTEGER_1421228e0 freq;
    if (!perfFreq)
    {
        QueryPerformanceFrequency(&freq);
        perfFreq = freq.QuadPart;
    }
    if (TimerOverrideInstance)
        return TimerOverrideInstance->GetRawFrequency(perfFreq);
    return perfFreq;
}
}   // namespace f4m_1421228e0

// @f4 0x142122920
// Scaleform::Timer::GetRawTicks   sf_timer.cpp:166
namespace f4m_142122930 {
struct CounterTarget_142122930
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual uint64_t unk10(uint64_t counter) = 0;
};

extern CounterTarget_142122930* TimerOverrideInstance;

uint64_t Scaleform_Timer_GetRawTicks()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    CounterTarget_142122930* target = TimerOverrideInstance;
    if (target != 0)
        return target->unk10(counter.QuadPart);

    return counter.QuadPart;
}
}   // namespace f4m_142122930

// @f4 0x142122960
// Scaleform::Timer::GetTicks   sf_timer.cpp:71
namespace f4m_142122970 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

namespace Scaleform
{

class Timer
{
public:
    static unsigned __int64 GetTicks();
};

// src: PC_PDB_2019 0x142122970
unsigned __int64 Timer::GetTicks()
{
    return GetTickCount64() * 1000;
}

}
}   // namespace f4m_142122970

// @f4 0x142122980
// Scaleform::Timer::GetTicksMs   sf_timer.cpp:76
namespace f4m_142122990 {
extern void (*imp_GetTickCount64)(void);

void Scaleform_Timer_GetTicksMs(void)
{
    imp_GetTickCount64();
    return;
}
}   // namespace f4m_142122990

// @f4 0x142122990
// Scaleform::Timer::GetTimerOverride   sf_timer.cpp:365
namespace f4m_1421229a0 {
extern void* TimerOverrideInstance;

void* Scaleform_Timer_GetTimerOverride()
{
    return TimerOverrideInstance;
}
}   // namespace f4m_1421229a0

// @f4 0x1421229a0
// Scaleform::Timer::SetTimerOverride   sf_timer.cpp:360
namespace f4m_1421229b0 {
extern void* TimerOverrideInstance;

void Scaleform_Timer_SetTimerOverride(void* apArg1)
{
    TimerOverrideInstance = apArg1;
}
}   // namespace f4m_1421229b0

// @f4 0x1421229b0
// Scaleform::Timer::TicksToSeconds   sf_timer.h:83
namespace f4m_1421229c0 {
// src: PC_PDB_2019 0x1421229c0
// Scaleform::Timer::TicksToSeconds

namespace Scaleform {

class Timer
{
public:
    static double TicksToSeconds(unsigned __int64 ticks);
};

double Timer::TicksToSeconds(unsigned __int64 ticks)
{
    return static_cast<double>(ticks) * 1.0e-6;
}

} // namespace Scaleform
}   // namespace f4m_1421229c0

// @f4 0x1421229d0
// Scaleform::Timer::initializeTimerSystem   sf_timer.cpp:81
namespace f4m_1421229e0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Timer_initializeTimerSystem() {
}
}   // namespace f4m_1421229e0

// @f4 0x1421229e0
// Scaleform::Timer::shutdownTimerSystem   sf_timer.cpp:84
namespace f4m_1421229f0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Timer_shutdownTimerSystem() {
}
}   // namespace f4m_1421229f0

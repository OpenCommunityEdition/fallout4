#pragma once

namespace Scaleform {

class Timer {
public:
    class TimerOverride {
    public:
        virtual ~TimerOverride();
        virtual unsigned long GetTicksMs(unsigned long) = 0;
        virtual unsigned __int64 GetRawTicks(unsigned __int64) = 0;
        virtual unsigned __int64 GetRawFrequency(unsigned __int64) = 0;
    };
    static unsigned long GetTicksMs();
    static unsigned __int64 GetTicks();
    static unsigned __int64 GetProfileTicks();
    static double GetProfileSeconds();
    static unsigned __int64 GetRawTicks();
    static unsigned __int64 GetRawFrequency();
    static double TicksToSeconds(unsigned __int64);
    static double RawTicksToSeconds(unsigned __int64, unsigned __int64);
    static void SetTimerOverride(Scaleform::Timer::TimerOverride *);
    static Scaleform::Timer::TimerOverride * GetTimerOverride();
private:
    static void initializeTimerSystem();
    static void shutdownTimerSystem();
};

}  // namespace Scaleform

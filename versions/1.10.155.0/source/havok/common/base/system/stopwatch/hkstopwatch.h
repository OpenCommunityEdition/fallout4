#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkStopwatch {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static unsigned __int64 getTickCounter();
    static unsigned __int64 getTicksPerSecond();
    static float secondsFromTicks(unsigned __int64);
    hkStopwatch(const char *);
    void start();
    void stop();
    void reset();
    hkBool isRunning() const;
    const char * getName() const;
    float getElapsedSeconds() const;
    float getSplitSeconds();
    unsigned __int64 getElapsedTicks() const;
    unsigned __int64 getSplitTicks();
    int getNumTimings() const;
    void resume();
protected:
    static float divide64(unsigned __int64, unsigned __int64);
    unsigned __int64 m_ticks_at_start;  // 0x0
    unsigned __int64 m_ticks_total;  // 0x8
    unsigned __int64 m_ticks_at_split;  // 0x10
    unsigned __int64 m_split_total;  // 0x18
    hkBool m_running_flag;  // 0x20
    int m_num_timings;  // 0x24
    const char * m_name;  // 0x28
};

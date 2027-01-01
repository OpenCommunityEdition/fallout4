#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkStopwatch {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStopwatch);
    static unsigned __int64 getTickCounter();
    static unsigned __int64 getTicksPerSecond();
    static float secondsFromTicks(unsigned __int64);
    hkStopwatch(const char *);
    void start();
    void stop();
    void reset() {
        m_ticks_at_start = 0;
        m_ticks_total = 0;
        m_ticks_at_split = 0;
        m_split_total = 0;
        m_running_flag = false;
        m_num_timings = 0;
    }
    hkBool isRunning() const { return m_running_flag; }
    const char *getName() const;
    float getElapsedSeconds() const;
    float getSplitSeconds();
    unsigned __int64 getElapsedTicks() const;
    unsigned __int64 getSplitTicks();
    int getNumTimings() const;
    void resume();
protected:
    static float divide64(unsigned __int64, unsigned __int64);
    unsigned __int64 m_ticks_at_start;
    unsigned __int64 m_ticks_total;
    unsigned __int64 m_ticks_at_split;
    unsigned __int64 m_split_total;
    hkBool m_running_flag;
    int m_num_timings;
    const char *m_name;
};

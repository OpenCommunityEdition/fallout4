#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkStopwatch {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStopwatch);
    static unsigned __int64 getTickCounter();
    static unsigned __int64 getTicksPerSecond();
    static float secondsFromTicks(unsigned __int64);
    hkStopwatch(const char *name) : m_name(name) { reset(); }
    void start() {
        m_running_flag = true;
        unsigned __int64 uiTickCounter = getTickCounter();
        m_ticks_at_start = uiTickCounter;
        m_ticks_at_split = uiTickCounter;
    }
    void stop() {
        const unsigned __int64 now = getTickCounter();
        m_running_flag = false;
        m_ticks_total += now - m_ticks_at_start;
        m_split_total += now - m_ticks_at_split;
        m_num_timings++;
    }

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
    float getElapsedSeconds() const {
        unsigned __int64 uiTicks_total = m_ticks_total;
        unsigned __int64 uiValue = uiTicks_total;
        if (m_running_flag) {
            unsigned __int64 uiTickCounter = getTickCounter();
            uiValue = uiTicks_total + (uiTickCounter - m_ticks_at_start);
        }
        unsigned __int64 uiTicksPerSecond = getTicksPerSecond();
        float fDivide64 = divide64(uiValue, uiTicksPerSecond);
        return fDivide64;
    }
    float getSplitSeconds();
    unsigned __int64 getElapsedTicks() const {
        unsigned __int64 ticks = m_ticks_total;
        if (m_running_flag) {
            ticks += getTickCounter() - m_ticks_at_start;
        }
        return ticks;
    }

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

#pragma once
#include <windows.h>

class NiBSStopWatch {
public:
    NiBSStopWatch();
    void Start();
    void Stop();
    void StopAndDiscard();
    void Hold();
    void UnHold();
    void Reset();
    _LARGE_INTEGER GetTime();
    _LARGE_INTEGER GetTotalTime();
    unsigned int GetCallCount();
    float GetTimeMs();
    float GetAvgTime();
    float GetAvgTimeMs();
    void GetFullDebugString(char *);
    void GetShortDebugString(char *);
    void OutputTime(const char *);
private:
    unsigned int uiTotStop;  // 0x0
    unsigned int uiNesting;  // 0x4
    _LARGE_INTEGER liLastStartTime;  // 0x8
    _LARGE_INTEGER liHoldTime;  // 0x10
    _LARGE_INTEGER liTotTime;  // 0x18
    _LARGE_INTEGER liLastTime;  // 0x20
    bool bHold;  // 0x28
};

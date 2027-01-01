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
    unsigned int uiTotStop;
    unsigned int uiNesting;
    _LARGE_INTEGER liLastStartTime;
    _LARGE_INTEGER liHoldTime;
    _LARGE_INTEGER liTotTime;
    _LARGE_INTEGER liLastTime;
    bool bHold;
};

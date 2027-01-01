#pragma once
#include <windows.h>

class BSCriticalSection {
public:
    BSCriticalSection(bool);
    ~BSCriticalSection();
    void Enter(const char * apName);
    void Leave();
    void Lock(const char *);
    void Unlock();
    bool TryLock();
    void Wait();
    static void OutputTrackingInfo();
    void InitWithSpinCount(unsigned long);
protected:
    _RTL_CRITICAL_SECTION CriticalSection;  // 0x0
};

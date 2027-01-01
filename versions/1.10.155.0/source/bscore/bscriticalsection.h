#pragma once
#include "bscore/bscoretypes.h"
#include <windows.h>

class BSCriticalSection {
public:
    BSCriticalSection(bool abTrack = true);
    ~BSCriticalSection();

    void Enter(const char *apName = nullptr) { Lock(apName); }
    void Leave() { Unlock(); }

    void Lock(const char *apName = nullptr);
    void Unlock();
    bool TryLock();
    void Wait();
#ifdef BETAVERSION
    unsigned int QCurrentLockCount() const { return uiLockCount; }
#endif

    static void OutputTrackingInfo();
    void InitWithSpinCount(unsigned long auiSpinCount);

protected:
    CRITICAL_SECTION CriticalSection;
#ifdef BETAVERSION
    unsigned long ulThreadOwner;
    unsigned long ulPrevOwner;
    unsigned int uiLockCount;
#endif
};

#include "bscore/win32/bscriticalsection_win32.inl"

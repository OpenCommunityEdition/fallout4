#pragma once
#include "bscore/bscriticalsection.h"

// The beta knows which thread is inside.
inline BSCriticalSection::BSCriticalSection(bool)
#ifdef BETAVERSION
    : ulThreadOwner(0), uiLockCount(0)
#endif
{
    InitializeCriticalSection(&CriticalSection);
}

inline BSCriticalSection::~BSCriticalSection() { DeleteCriticalSection(&CriticalSection); }

inline void BSCriticalSection::Lock(const char *) {
    EnterCriticalSection(&CriticalSection);
#ifdef BETAVERSION
    ulThreadOwner = GetCurrentThreadId();
    ++uiLockCount;
#endif
}

inline bool BSCriticalSection::TryLock() {
    bool bLocked = TryEnterCriticalSection(&CriticalSection) != 0;
#ifdef BETAVERSION
    if (bLocked) {
        ulThreadOwner = GetCurrentThreadId();
        ++uiLockCount;
    }
#endif
    return bLocked;
}

inline void BSCriticalSection::Unlock() {
#ifdef BETAVERSION
    if (--uiLockCount == 0)
        ulThreadOwner = 0;
#endif
    LeaveCriticalSection(&CriticalSection);
}

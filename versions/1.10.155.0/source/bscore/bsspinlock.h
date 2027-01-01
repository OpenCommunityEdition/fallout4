#pragma once
#include "bscore/bsassert.h"
#include "bscore/bssafesleep.h"
#include <intrin.h>

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSSpinLock.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A lock that spins, for short sections. The thread that owns it can lock it again.
class BSSpinLock {
protected:
    BSSpinLock(const BSSpinLock &);

public:
    BSSpinLock() : OwningThread(0), uiLockCount(0) {}

    bool TryLock() {
        unsigned int uiThread = GetCurrentThreadId();
        if (OwningThread == uiThread) {
            _InterlockedIncrement((volatile long *)&uiLockCount);
            return true;
        }
        bool bLocked = _InterlockedCompareExchange((volatile long *)&uiLockCount, 1, 0) == 0;
        if (bLocked) {
            OwningThread = uiThread;
            _mm_mfence();
        }
        return bLocked;
    }

    void Lock(const char *apName = nullptr) {
        unsigned int uiThread = GetCurrentThreadId();
        if (OwningThread == uiThread) {
            _InterlockedIncrement((volatile long *)&uiLockCount);
        } else {
            BSSafeSleep sleeper;
            while (_InterlockedCompareExchange((volatile long *)&uiLockCount, 1, 0) != 0)
                sleeper.Sleep();
            OwningThread = uiThread;
            _mm_mfence();
        }
    }

    // Waits until nobody has the lock, without taking it.
    void Wait() {
        BSSafeSleep sleeper;
        while (uiLockCount)
            sleeper.Sleep();
        _mm_mfence();
    }

    void Unlock() {
        unsigned int uiCount = uiLockCount;
        unsigned int uiNewCount = uiCount - 1;
        BSASSERT(129, uiCount, "Invalid lock count");
        BSASSERT(131, OwningThread == GetCurrentThreadId(), "Thread does not own spinlock");
        if (uiNewCount == 0) {
            OwningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((volatile long *)&uiLockCount, 0, uiCount);
        } else {
            _InterlockedDecrement((volatile long *)&uiLockCount);
        }
    }

    void UnlockUnconditional();

    bool IsLocked() const { return uiLockCount != 0; }
    bool IsLockedByUs() const { return OwningThread == GetCurrentThreadId(); }
    unsigned int QLockCount() const { return uiLockCount; }

protected:
    BSSpinLock &operator=(const BSSpinLock &);

    unsigned int OwningThread;
    volatile unsigned int uiLockCount;
};

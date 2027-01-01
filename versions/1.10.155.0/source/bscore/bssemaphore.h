#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"

class BSSemaphoreBase {
protected:
    BSSemaphoreBase(int aiCount, int aiMaxCount);
    ~BSSemaphoreBase();

    int Signal();
    int Signal(int aCount);
    int Wait(int aTimeoutMs = NO_TIMEOUT);
    bool Test();

    static const int NO_TIMEOUT = -1;

    void *hSemaphore;
};

class BSSemaphore : protected BSSemaphoreBase {
public:
    BSSemaphore() : BSSemaphoreBase(0, 1) {}
    BSSemaphore(int aiCount, int aiMaxCount) : BSSemaphoreBase(aiCount, aiMaxCount) {}

    int Signal() { return BSSemaphoreBase::Signal(); }
    int Signal(int aCount) { return BSSemaphoreBase::Signal(aCount); }
    int Wait(int aTimeoutMs = NO_TIMEOUT) { return BSSemaphoreBase::Wait(aTimeoutMs); }
    bool Test() { return BSSemaphoreBase::Test(); }
};

// A semaphore that knows its count.
class BSCountedSemaphore : protected BSSemaphoreBase {
public:
    BSCountedSemaphore();
    BSCountedSemaphore(int aiCount, int aiMaxCount);

    int QCount();
    int QMaxCount();
    int Signal();
    int Signal(int aCount);
    int Wait();
    bool Test();

protected:
    volatile int iCount;
    int iMaxCount;
};

#include "bscore/win32/bssemaphore_win32.inl"

#pragma once

class BSSemaphoreBase {
protected:
    BSSemaphoreBase(int aiCount, int aiMaxCount);
    ~BSSemaphoreBase();
    int Signal(int aCount);
    int Signal();
    int Wait(int aTimeoutMs);
    bool Test();
    static const int NO_TIMEOUT;
    void * hSemaphore;  // 0x0
};

class BSSemaphore : protected BSSemaphoreBase {
public:
    BSSemaphore(int aiCount, int aiMaxCount);
    BSSemaphore();
    int Signal(int aCount);
    int Signal();
    int Wait(int aTimeoutMs);
    bool Test();
};

class BSCountedSemaphore : protected BSSemaphoreBase {
public:
    BSCountedSemaphore(int aiCount, int aiMaxCount);
    BSCountedSemaphore();
    int QCount() { return iCount; }
    int QMaxCount();
    int Signal(int);
    int Signal();
    int Wait();
    bool Test();
protected:
    volatile int iCount;  // 0x8
    int iMaxCount;  // 0xc
};

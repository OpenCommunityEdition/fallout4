#pragma once
#include "bscore/bssemaphore.h"
#include <windows.h>

inline BSSemaphoreBase::BSSemaphoreBase(int aiCount, int aiMaxCount) { hSemaphore = CreateSemaphoreA(nullptr, aiCount, aiMaxCount, nullptr); }
inline BSSemaphoreBase::~BSSemaphoreBase() { CloseHandle(hSemaphore); }

inline int BSSemaphoreBase::Signal() { return ReleaseSemaphore(hSemaphore, 1, nullptr); }
inline int BSSemaphoreBase::Signal(int aCount) { return ReleaseSemaphore(hSemaphore, aCount, nullptr); }

inline int BSSemaphoreBase::Wait(int aTimeoutMs) {
    return WaitForSingleObject(hSemaphore, aTimeoutMs != NO_TIMEOUT ? aTimeoutMs : INFINITE);
}

// Returns whether a wait would block.
inline bool BSSemaphoreBase::Test() { return WaitForSingleObject(hSemaphore, 0) == WAIT_TIMEOUT; }

inline BSCountedSemaphore::BSCountedSemaphore() : BSSemaphoreBase(0, 1), iCount(0), iMaxCount(1) {}

inline BSCountedSemaphore::BSCountedSemaphore(int aiCount, int aiMaxCount)
    : BSSemaphoreBase(aiCount, aiMaxCount), iCount(aiCount), iMaxCount(aiMaxCount) {}

inline int BSCountedSemaphore::Signal() {
    int iResult = BSSemaphoreBase::Signal();
    if (iResult)
        BSAtomicIncrement(iCount);
    return iResult;
}

inline int BSCountedSemaphore::Signal(int aCount) {
    int iResult = BSSemaphoreBase::Signal(aCount);
    if (iResult)
        BSAtomicAdd(&iCount, aCount);
    return iResult;
}

inline int BSCountedSemaphore::Wait() {
    int iResult = BSSemaphoreBase::Wait(NO_TIMEOUT);
    if (iResult == WAIT_OBJECT_0)
        BSAtomicDecrement(iCount);
    return iResult;
}

inline int BSCountedSemaphore::QCount() { return iCount; }
inline int BSCountedSemaphore::QMaxCount() { return iMaxCount; }

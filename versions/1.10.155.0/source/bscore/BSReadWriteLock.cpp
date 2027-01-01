#include <intrin.h>
#include <windows.h>
#include "bscore/bscoremath.h"
#include "bscore/bsreadwritelock.h"

BSReadWriteLock::BSReadWriteLock() : uiWriterThread(0), uiLock(0) {}

void BSReadWriteLock::UnlockRead() {
    BSAtomicDecrement(uiLock);
}

void BSReadWriteLock::UnlockWrite() {
    if (uiLock - 1 == 0x80000000) {
        uiWriterThread = 0;
        _mm_mfence();
        BSAtomicAssign(uiLock, 0);
    } else {
        BSAtomicDecrement(uiLock);
    }
}

bool BSReadWriteLock::IsWritingThread() {
    return GetCurrentThreadId() == uiWriterThread;
}

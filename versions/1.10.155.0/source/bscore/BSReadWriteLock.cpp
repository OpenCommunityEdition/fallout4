#include <windows.h>
#include "bscore/bsreadwritelock.h"

BSReadWriteLock::BSReadWriteLock() : uiWriterThread(0), uiLock(0) {}

bool BSReadWriteLock::IsWritingThread() {
    return GetCurrentThreadId() == uiWriterThread;
}

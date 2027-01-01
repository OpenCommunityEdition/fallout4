#pragma once
#include "bscore/bscoretypes.h"

class BSReadWriteLock {
public:
    BSReadWriteLock();
    void LockForRead();
    void LockForWrite();
    void LockForReadAndWrite();
    void StartWriteLock();
    bool TryLockForRead();
    bool TryLockForWrite();
    void UnlockRead();
    void UnlockWrite();
    bool IsWritingThread();
    bool QLocked() { return (uiLock & k_uiWriteMask) != 0; }
private:
    static const unsigned int k_uiWriteFlag;
    static const unsigned int k_uiWriteMask = 0x0FFFFFFF;
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoReadAndWriteLock {
protected:
    BSAutoReadAndWriteLock(const BSAutoReadAndWriteLock &arLock);
public:
    BSAutoReadAndWriteLock(BSReadWriteLock &arLock);
    ~BSAutoReadAndWriteLock();
    void StartWriteLock() { rLock.StartWriteLock(); }
protected:
    BSAutoReadAndWriteLock &operator=(const BSAutoReadAndWriteLock &);
    BSReadWriteLock &rLock;
};

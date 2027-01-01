#pragma once

class BSAutoReadAndWriteLock;
class BSReadWriteLock;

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
    bool QLocked() { return (uiLock & 0xFFFFFFF) != 0; }
private:
    static const unsigned int k_uiWriteFlag;
    static const unsigned int k_uiWriteMask;
    unsigned int uiWriterThread;  // 0x0
    volatile unsigned int uiLock;  // 0x4
};

class BSAutoReadAndWriteLock {
protected:
    BSAutoReadAndWriteLock(const BSAutoReadAndWriteLock & arLock);
public:
    BSAutoReadAndWriteLock(BSReadWriteLock & arLock);
    ~BSAutoReadAndWriteLock();
    void StartWriteLock();
protected:
    BSAutoReadAndWriteLock & operator=(const BSAutoReadAndWriteLock &);
    BSReadWriteLock & rLock;  // 0x0
};

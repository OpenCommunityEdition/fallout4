#pragma once

class BSSpinLock;

class BSSpinLock {
protected:
    BSSpinLock(const BSSpinLock &);
public:
    BSSpinLock();
    void Lock(const char *);
    bool TryLock();
    void Unlock();
    void UnlockUnconditional();
    bool IsLocked() const;
    bool IsLockedByUs() const;
    void Wait();
    unsigned int QLockCount() const;
protected:
    BSSpinLock & operator=(const BSSpinLock &);
    unsigned int OwningThread;  // 0x0
    volatile unsigned int uiLockCount;  // 0x4
};

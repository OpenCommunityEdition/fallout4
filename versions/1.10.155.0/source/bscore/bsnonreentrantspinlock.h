#pragma once

class BSNonReentrantSpinLock;

class BSNonReentrantSpinLock {
    BSNonReentrantSpinLock(const BSNonReentrantSpinLock &);
public:
    BSNonReentrantSpinLock();
    ~BSNonReentrantSpinLock();
    void Lock();
    bool TryLock();
    void Unlock();
private:
    BSNonReentrantSpinLock & operator=(const BSNonReentrantSpinLock &);
    unsigned int uiLock;  // 0x0
};

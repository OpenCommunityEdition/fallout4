#pragma once
#include "bscore/bscoretypes.h"

// How a BSAutoLock locks: exclusively, or for reading or writing with a BSReadWriteLock.
template <class T>
struct BSAutoLockDefaultPolicy {
    static void Lock(T &aLock) { aLock.Lock(); }
    static void Unlock(T &aLock) { aLock.Unlock(); }

private:
    BSAutoLockDefaultPolicy(const BSAutoLockDefaultPolicy<T> &);

protected:
    BSAutoLockDefaultPolicy() {}
    ~BSAutoLockDefaultPolicy() {}

private:
    const BSAutoLockDefaultPolicy<T> &operator=(const BSAutoLockDefaultPolicy<T> &);
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T &aLock) { aLock.LockForRead(); }
    static void Unlock(T &aLock) { aLock.UnlockRead(); }

private:
    BSAutoLockReadLockPolicy(const BSAutoLockReadLockPolicy<T> &);

protected:
    BSAutoLockReadLockPolicy() {}
    ~BSAutoLockReadLockPolicy() {}

private:
    const BSAutoLockReadLockPolicy<T> &operator=(const BSAutoLockReadLockPolicy<T> &);
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T &aLock) { aLock.LockForWrite(); }
    static void Unlock(T &aLock) { aLock.UnlockWrite(); }

private:
    BSAutoLockWriteLockPolicy(const BSAutoLockWriteLockPolicy<T> &);

protected:
    BSAutoLockWriteLockPolicy() {}
    ~BSAutoLockWriteLockPolicy() {}

private:
    const BSAutoLockWriteLockPolicy<T> &operator=(const BSAutoLockWriteLockPolicy<T> &);
};

// Holds a lock for a scope.
template <class T, template <class> class LockPolicy = BSAutoLockDefaultPolicy>
class BSAutoLock : private LockPolicy<T> {
    BSAutoLock();

public:
    BSAutoLock(T &arLock) : pLock(&arLock) { LockPolicy<T>::Lock(*pLock); }

    BSAutoLock(T *apLock) : pLock(apLock) {
        if (pLock)
            LockPolicy<T>::Lock(*pLock);
    }

    BSAutoLock(BSAutoLock<T, LockPolicy> &&arLock) : pLock(arLock.pLock) { arLock.pLock = nullptr; }

    BSAutoLock<T, LockPolicy> &operator=(T &arLock) {
        if (&arLock != pLock) {
            LockPolicy<T>::Lock(arLock);
            if (pLock)
                LockPolicy<T>::Unlock(*pLock);
            pLock = &arLock;
        }
        return *this;
    }

    BSAutoLock<T, LockPolicy> &operator=(BSAutoLock<T, LockPolicy> &&arRhs) {
        if (arRhs.pLock != pLock) {
            T *pOldLock = pLock;
            pLock = arRhs.pLock;
            arRhs.pLock = pOldLock;
        }
        return *this;
    }

    ~BSAutoLock() {
        if (pLock)
            LockPolicy<T>::Unlock(*pLock);
    }

private:
    T *pLock;
};

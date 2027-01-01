#pragma once

template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockDefaultPolicy;
template <class T> struct BSAutoLockReadLockPolicy;
template <class T> struct BSAutoLockWriteLockPolicy;

template <class T>
struct BSAutoLockDefaultPolicy {
    static void Lock(T & aLock);
    static void Unlock(T & aLock);
private:
    BSAutoLockDefaultPolicy(const BSAutoLockDefaultPolicy<T> &);
protected:
    BSAutoLockDefaultPolicy();
    ~BSAutoLockDefaultPolicy();
private:
    const BSAutoLockDefaultPolicy<T> & operator=(const BSAutoLockDefaultPolicy<T> &);
};

template <class T>
struct BSAutoLockReadLockPolicy {
    // TODO Lock: void Lock(DEPENDENT &)
    // TODO Unlock: void Unlock(DEPENDENT &)
private:
    BSAutoLockReadLockPolicy(const BSAutoLockReadLockPolicy<T> &);
protected:
    BSAutoLockReadLockPolicy();
    ~BSAutoLockReadLockPolicy();
private:
    const BSAutoLockReadLockPolicy<T> & operator=(const BSAutoLockReadLockPolicy<T> &);
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    // TODO Lock: void Lock(DEPENDENT &)
    // TODO Unlock: void Unlock(DEPENDENT &)
private:
    BSAutoLockWriteLockPolicy(const BSAutoLockWriteLockPolicy<T> &);
protected:
    BSAutoLockWriteLockPolicy();
    ~BSAutoLockWriteLockPolicy();
private:
    const BSAutoLockWriteLockPolicy<T> & operator=(const BSAutoLockWriteLockPolicy<T> &);
};

template <class T, template <class> class U>
class BSAutoLock : private U<T> {
    BSAutoLock();
public:
    BSAutoLock(BSAutoLock<T, U> && arLock);
    // TODO BSAutoLock: void BSAutoLock(DEPENDENT *)
    // TODO BSAutoLock: void BSAutoLock(DEPENDENT &)
    BSAutoLock<T, U> & operator=(BSAutoLock<T, U> && arRhs);
    // TODO operator=: BSAutoLock<T, U> & operator=(DEPENDENT &)
    ~BSAutoLock();
    // TODO pLock: its type differs between instantiations, such as ?
};

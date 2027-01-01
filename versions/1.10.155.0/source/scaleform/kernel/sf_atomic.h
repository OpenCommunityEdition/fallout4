#pragma once
#include <windows.h>
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {

class Lock;
class LockSafe;

// The interlocked operations of the platform. On x64 all of them are full barriers, so that the sync objects are empty.
struct AtomicOpsRawBase {
    struct FullSync {
        inline FullSync() { }
    };
    struct AcquireSync {
        inline AcquireSync() { }
    };
    struct ReleaseSync {
        inline ReleaseSync() { }
    };
};

struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase {
    typedef long T;
    typedef volatile long *InterlockTPtr;
    typedef long ET;
    typedef volatile long *InterlockETPtr;

    static T Exchange_NoSync(volatile T *p, T val) { return InterlockedExchange((InterlockETPtr)p, val); }
    static T ExchangeAdd_NoSync(volatile T *p, T val) { return InterlockedExchangeAdd((InterlockETPtr)p, val); }
    static bool CompareAndSet_NoSync(volatile T *p, T c, T val) {
        return InterlockedCompareExchange((InterlockETPtr)p, (ET)val, (ET)c) == (ET)c;
    }
};

struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase {
    typedef __int64 T;
    typedef volatile __int64 *InterlockTPtr;

    static T Exchange_NoSync(volatile T *p, T val) { return InterlockedExchange64((InterlockTPtr)p, val); }
    static T ExchangeAdd_NoSync(volatile T *p, T val) { return InterlockedExchangeAdd64((InterlockTPtr)p, val); }
    static bool CompareAndSet_NoSync(volatile T *p, T c, T val) { return InterlockedCompareExchange64((InterlockTPtr)p, val, c) == c; }
};

// Adds the forms with barriers to the implementation O.
template <class O>
struct AtomicOpsRaw_DefImpl : public O {
    typedef typename O::T O_T;
    typedef typename O::FullSync O_FullSync;
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;

    static O_T Exchange_Sync(volatile O_T *p, O_T val) { O_FullSync sync; SF_UNUSED(sync); return O::Exchange_NoSync(p, val); }
    static O_T Exchange_Release(volatile O_T *p, O_T val) { O_ReleaseSync sync; SF_UNUSED(sync); return O::Exchange_NoSync(p, val); }
    static O_T Exchange_Acquire(volatile O_T *p, O_T val) { O_AcquireSync sync; SF_UNUSED(sync); return O::Exchange_NoSync(p, val); }
    static O_T ExchangeAdd_Sync(volatile O_T *p, O_T val) { O_FullSync sync; SF_UNUSED(sync); return O::ExchangeAdd_NoSync(p, val); }
    static O_T ExchangeAdd_Release(volatile O_T *p, O_T val) { O_ReleaseSync sync; SF_UNUSED(sync); return O::ExchangeAdd_NoSync(p, val); }
    static O_T ExchangeAdd_Acquire(volatile O_T *p, O_T val) { O_AcquireSync sync; SF_UNUSED(sync); return O::ExchangeAdd_NoSync(p, val); }
    static bool CompareAndSet_Sync(volatile O_T *p, O_T c, O_T val) {
        O_FullSync sync;
        SF_UNUSED(sync);
        return O::CompareAndSet_NoSync(p, c, val);
    }
    static bool CompareAndSet_Release(volatile O_T *p, O_T c, O_T val) {
        O_ReleaseSync sync;
        SF_UNUSED(sync);
        return O::CompareAndSet_NoSync(p, c, val);
    }
    static bool CompareAndSet_Acquire(volatile O_T *p, O_T c, O_T val) {
        O_AcquireSync sync;
        SF_UNUSED(sync);
        return O::CompareAndSet_NoSync(p, c, val);
    }

    // Loads and stores of volatile variables have acquire and release semantics in this compiler.
    static void Store_Release(volatile O_T *p, O_T val) { *p = val; }
    static O_T Load_Acquire(const volatile O_T *p) { return *p; }
};

// The implementation for variables of a size in bytes.
template <int size>
struct AtomicOpsRaw {
    AtomicOpsRaw() { }
};

template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl> {
    AtomicOpsRaw();
};

template <>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl> {
    AtomicOpsRaw();
};

// The operations for any type of 4 or 8 bytes. NoSync gives no order to other memory, Acquire keeps later and Release earlier
// accesses on their side, and Sync does both.
template <class C>
class AtomicOps {
public:
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile typename Ops::T *PT;

    // Passes the bits of one type as the other.
    union C2T_union {
        C c;
        T t;
    };

    static C Exchange_NoSync(volatile C *p, C val) { C2T_union u; u.c = val; u.t = Ops::Exchange_NoSync((PT)p, u.t); return u.c; }
    static C ExchangeAdd_Sync(volatile C *p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Sync((PT)p, u.t); return u.c; }
    static C ExchangeAdd_Release(volatile C *p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Release((PT)p, u.t); return u.c; }
    static C ExchangeAdd_Acquire(volatile C *p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Acquire((PT)p, u.t); return u.c; }
    static C ExchangeAdd_NoSync(volatile C *p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
    static C Exchange_Sync(volatile C *p, C val) { C2T_union u; u.c = val; u.t = Ops::Exchange_Sync((PT)p, u.t); return u.c; }
    static C Exchange_Release(volatile C *p, C val) { C2T_union u; u.c = val; u.t = Ops::Exchange_Release((PT)p, u.t); return u.c; }
    static C Exchange_Acquire(volatile C *p, C val) { C2T_union u; u.c = val; u.t = Ops::Exchange_Acquire((PT)p, u.t); return u.c; }

    static bool CompareAndSet_Sync(volatile C *p, C c, C val) {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_Sync((PT)p, cu.t, u.t);
    }
    static bool CompareAndSet_Release(volatile C *p, C c, C val) {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_Release((PT)p, cu.t, u.t);
    }
    static bool CompareAndSet_Acquire(volatile C *p, C c, C val) {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_Acquire((PT)p, cu.t, u.t);
    }
    static bool CompareAndSet_NoSync(volatile C *p, C c, C val) {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_NoSync((PT)p, cu.t, u.t);
    }

    static void Store_Release(volatile C *p, C val) { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
    static C Load_Acquire(const volatile C *p) { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};

// A variable that is changed with AtomicOps.
template <class T>
class AtomicValueBase {
protected:
    typedef AtomicOps<T> Ops;

public:
    volatile T Value;

    inline AtomicValueBase() { }
    explicit inline AtomicValueBase(T val) { Ops::Store_Release(&Value, val); }

    inline operator T() const { return Value; }

    inline T Exchange_Sync(T val) { return Ops::Exchange_Sync(&Value, val); }
    inline T Exchange_Release(T val) { return Ops::Exchange_Release(&Value, val); }
    inline T Exchange_Acquire(T val) { return Ops::Exchange_Acquire(&Value, val); }
    inline T Exchange_NoSync(T val) { return Ops::Exchange_NoSync(&Value, val); }
    inline bool CompareAndSet_Sync(T c, T val) { return Ops::CompareAndSet_Sync(&Value, c, val); }
    inline bool CompareAndSet_Release(T c, T val) { return Ops::CompareAndSet_Release(&Value, c, val); }
    inline bool CompareAndSet_Acquire(T c, T val) { return Ops::CompareAndSet_Acquire(&Value, c, val); }
    inline bool CompareAndSet_NoSync(T c, T val) { return Ops::CompareAndSet_NoSync(&Value, c, val); }
    inline void Store_Release(T val) { Ops::Store_Release(&Value, val); }
    inline T Load_Acquire() const { return Ops::Load_Acquire(&Value); }
};

template <class T>
class AtomicPtr : public AtomicValueBase<T *> {
    typedef typename AtomicValueBase<T *>::Ops Ops;

public:
    inline AtomicPtr() : AtomicValueBase<T *>() { this->Value = 0; }
    inline AtomicPtr(T *val) : AtomicValueBase<T *>(val) { }

    inline T *operator->() const { return this->Value; }
    inline operator T *() const { return this->Value; }

    inline T *operator++(int) { return Ops::ExchangeAdd_Sync(&this->Value, sizeof(T)); }
    inline T *operator++() { return Ops::ExchangeAdd_Sync(&this->Value, sizeof(T)) + 1; }
    inline T *operator--(int) { return Ops::ExchangeAdd_Sync(&this->Value, -(SPInt)sizeof(T)); }
    inline T *operator--() { return Ops::ExchangeAdd_Sync(&this->Value, -(SPInt)sizeof(T)) - 1; }

    inline T *operator=(T *val) {
        this->Value = val;
        return val;
    }
};

template <class T>
class AtomicInt : public AtomicValueBase<T> {
    typedef typename AtomicValueBase<T>::Ops Ops;

public:
    inline AtomicInt() : AtomicValueBase<T>() { }
    explicit inline AtomicInt(T val) : AtomicValueBase<T>(val) { }

    inline T ExchangeAdd_Sync(T val) { return Ops::ExchangeAdd_Sync(&this->Value, val); }
    inline T ExchangeAdd_Release(T val) { return Ops::ExchangeAdd_Release(&this->Value, val); }
    inline T ExchangeAdd_Acquire(T val) { return Ops::ExchangeAdd_Acquire(&this->Value, val); }
    inline T ExchangeAdd_NoSync(T val) { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
    inline void Increment_Sync() { ExchangeAdd_Sync((T)1); }
    inline void Increment_Release() { ExchangeAdd_Release((T)1); }
    inline void Increment_Acquire() { ExchangeAdd_Acquire((T)1); }
    inline void Increment_NoSync() { ExchangeAdd_NoSync((T)1); }

    inline T operator=(T val) {
        this->Value = val;
        return val;
    }
    inline T operator+=(T val) { return ExchangeAdd_Sync(val) + val; }
    inline T operator-=(T val) { return ExchangeAdd_Sync((T)0 - val) - val; }

    inline T operator++(int) { return ExchangeAdd_Sync((T)1); }
    inline T operator++() { return ExchangeAdd_Sync((T)1) + 1; }
    inline T operator--(int) { return ExchangeAdd_Sync(((T)0) - 1); }
    inline T operator--() { return ExchangeAdd_Sync(((T)0) - 1) - 1; }

    T operator&=(T arg) {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp & arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator|=(T arg) {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp | arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator^=(T arg) {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp ^ arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator*=(T arg) {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp * arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator/=(T arg) {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp / arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator>>=(unsigned bits) {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp >> bits;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }

    T operator<<=(unsigned bits) {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp << bits;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
};

// A recursive lock for threads of this process.
class Lock {
    CRITICAL_SECTION cs;

    // Locks are members of other objects.
    void operator delete(void *) { }

public:
    Lock(unsigned spinCount = 0);
    ~Lock();

    inline void DoLock() { ::EnterCriticalSection(&cs); }
    inline void Unlock() { ::LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Lock *pLock;

        inline Locker(Lock *plock) {
            pLock = plock;
            pLock->DoLock();
        }
        inline ~Locker() { pLock->Unlock(); }
    };
};

// A lock that debug builds check for use by the thread that holds it.
class LockSafe {
    Lock mLock;

public:
    LockSafe(unsigned spinCount = 0) : mLock(spinCount) { }

    inline void DoLock() { mLock.DoLock(); }
    inline void Unlock() { mLock.Unlock(); }

    class Locker {
    public:
        LockSafe *pLock;

        Locker(LockSafe *plock) {
            pLock = plock;
            pLock->DoLock();
        }
        ~Locker() { pLock->Unlock(); }
    };

    // Opens the lock for the life of the object.
    class TmpUnlocker {
    public:
        LockSafe *pLock;

        TmpUnlocker(LockSafe *plock) {
            pLock = plock;
            pLock->Unlock();
        }
        ~TmpUnlocker() { pLock->DoLock(); }
    };
};

}  // namespace Scaleform

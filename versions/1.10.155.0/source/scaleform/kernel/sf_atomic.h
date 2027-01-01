#pragma once
#include <windows.h>

namespace Scaleform { class Lock; class LockSafe; template <class T> class AtomicOps; }

namespace Scaleform {

struct AtomicOpsRawBase {
    struct FullSync {
        FullSync();
    };
    struct AcquireSync {
        AcquireSync();
    };
    struct ReleaseSync {
        ReleaseSync();
    };
};

struct AtomicOpsRaw_4ByteImpl : public Scaleform::AtomicOpsRawBase {
    typedef long T;
    typedef volatile long * InterlockTPtr;
    typedef long ET;
    typedef volatile long * InterlockETPtr;
    static long Exchange_NoSync(volatile long *, long);
    static long ExchangeAdd_NoSync(volatile long * p, long val);
    static bool CompareAndSet_NoSync(volatile long *, long, long);
};

struct AtomicOpsRaw_8ByteImpl : public Scaleform::AtomicOpsRawBase {
    typedef __int64 T;
    typedef volatile __int64 * InterlockTPtr;
    static __int64 Exchange_NoSync(volatile __int64 *, __int64);
    static __int64 ExchangeAdd_NoSync(volatile __int64 *, __int64);
    static bool CompareAndSet_NoSync(volatile __int64 *, __int64, __int64);
};

template <class T>
struct AtomicOpsRaw_DefImpl : public T {
    typedef typename T::T O_T;
    typedef Scaleform::AtomicOpsRawBase::FullSync O_FullSync;
    typedef Scaleform::AtomicOpsRawBase::AcquireSync O_AcquireSync;
    typedef Scaleform::AtomicOpsRawBase::ReleaseSync O_ReleaseSync;
    static typename T::T Exchange_Sync(volatile typename T::T *, typename T::T);
    static typename T::T Exchange_Release(volatile typename T::T *, typename T::T);
    static typename T::T Exchange_Acquire(volatile typename T::T *, typename T::T);
    static typename T::T ExchangeAdd_Sync(volatile typename T::T *, typename T::T);
    static typename T::T ExchangeAdd_Release(volatile typename T::T *, typename T::T);
    static typename T::T ExchangeAdd_Acquire(volatile typename T::T *, typename T::T);
    static bool CompareAndSet_Sync(volatile typename T::T *, typename T::T, typename T::T);
    static bool CompareAndSet_Release(volatile typename T::T *, typename T::T, typename T::T);
    static bool CompareAndSet_Acquire(volatile typename T::T *, typename T::T, typename T::T);
    static void Store_Release(volatile typename T::T *, typename T::T);
    static typename T::T Load_Acquire(const volatile typename T::T *);
};

template <int T>
struct AtomicOpsRaw : public Scaleform::AtomicOpsRaw_DefImpl<DEPENDENT> {
    AtomicOpsRaw();
};

template <class T>
class AtomicOps {
public:
    union C2T_union {
        // TODO t: its type differs between instantiations, such as long
        T c;
    };
    // TODO typedef Scaleform::AtomicOpsRaw<DEPENDENT> Ops
    // TODO typedef DEPENDENT T
    // TODO typedef volatile DEPENDENT * PT
    static T Exchange_Sync(volatile T *, T);
    static T Exchange_Release(volatile T *, T);
    static T Exchange_Acquire(volatile T *, T);
    static T Exchange_NoSync(volatile T *, T);
    static T ExchangeAdd_Sync(volatile T *, T);
    static T ExchangeAdd_Release(volatile T *, T);
    static T ExchangeAdd_Acquire(volatile T *, T);
    static T ExchangeAdd_NoSync(volatile T * p, T val);
    static bool CompareAndSet_Sync(volatile T *, T, T);
    static bool CompareAndSet_Release(volatile T *, T, T);
    static bool CompareAndSet_Acquire(volatile T *, T, T);
    static bool CompareAndSet_NoSync(volatile T *, T, T);
    static void Store_Release(volatile T *, T);
    // TODO Load_Acquire: T Load_Acquire(DEPENDENT *)
};

template <class T>
class AtomicValueBase {
public:
    typedef Scaleform::AtomicOps<T> Ops;
    AtomicValueBase(T);
    AtomicValueBase();
    operator T() const;
    T Exchange_Sync(T);
    T Exchange_Release(T);
    T Exchange_Acquire(T);
    T Exchange_NoSync(T);
    bool CompareAndSet_Sync(T, T);
    bool CompareAndSet_Release(T, T);
    bool CompareAndSet_Acquire(T, T);
    bool CompareAndSet_NoSync(T, T);
    void Store_Release(T);
    T Load_Acquire() const;
    volatile T Value;
};

template <class T>
class AtomicPtr : public Scaleform::AtomicValueBase<T *> {
public:
    typedef Scaleform::AtomicOps<T *> Ops;
    AtomicPtr(T *);
    AtomicPtr();
    T * operator->() const;
    operator T *() const;
    T * operator++(int);
    T * operator++();
    T * operator--(int);
    T * operator--();
};

template <class T>
class AtomicInt : public Scaleform::AtomicValueBase<T> {
public:
    typedef Scaleform::AtomicOps<T> Ops;
    AtomicInt(T);
    AtomicInt();
    T ExchangeAdd_Sync(T);
    T ExchangeAdd_Release(T);
    T ExchangeAdd_Acquire(T);
    T ExchangeAdd_NoSync(T val);
    void Increment_Sync();
    void Increment_Release();
    void Increment_Acquire();
    void Increment_NoSync();
    T operator+=(T);
    T operator-=(T);
    T operator++(int);
    T operator++();
    T operator--(int);
    T operator--();
    T operator&=(T);
    T operator|=(T);
    T operator^=(T);
    T operator*=(T);
    T operator/=(T);
    T operator>>=(unsigned int);
    T operator<<=(unsigned int);
};

class Lock {
public:
    class Locker {
    public:
        Locker(Scaleform::Lock *);
        ~Locker();
        Scaleform::Lock * pLock;  // 0x0
    };
private:
    static void operator delete(void *);
public:
    Lock(unsigned int);
    ~Lock();
    void DoLock();
    void Unlock();
private:
    _RTL_CRITICAL_SECTION cs;  // 0x0
};

class LockSafe {
public:
    class Locker {
    public:
        Locker(Scaleform::LockSafe *);
        ~Locker();
        Scaleform::LockSafe * pLock;  // 0x0
    };
    class TmpUnlocker {
    public:
        TmpUnlocker(Scaleform::LockSafe *);
        ~TmpUnlocker();
        Scaleform::LockSafe * pLock;  // 0x0
    };
    LockSafe(unsigned int);
    void DoLock();
    void Unlock();
private:
    Scaleform::Lock mLock;  // 0x0
};

}  // namespace Scaleform

#pragma once
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform {

class RefCountWeakSupportImpl;
class WeakPtrProxy;

// The counter of RefCountBase, changed with interlocked operations.
class RefCountImplCore {
protected:
    volatile int RefCount;

public:
    RefCountImplCore() { RefCount = 1; }
    RefCountImplCore(const RefCountImplCore &) { RefCount = 1; }
    virtual ~RefCountImplCore();

    int GetRefCount() const { return RefCount; }

    // Catches the deletion of an object that still has references. Does nothing in release builds.
    static void checkInvalidDelete(RefCountImplCore *pmem);

    // A copied object keeps its own references.
    void operator=(const RefCountImplCore &) { }
};

// The counter for objects that only one thread uses.
class RefCountNTSImplCore {
protected:
    mutable int RefCount;

public:
    RefCountNTSImplCore() { RefCount = 1; }
    virtual ~RefCountNTSImplCore();

    int GetRefCount() const { return RefCount; }

    static void checkInvalidDelete(RefCountNTSImplCore *pmem);

    void operator=(const RefCountNTSImplCore &) { }
};

class RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

class RefCountVImpl : public RefCountImplCore {
public:
    virtual void AddRef();
    virtual void Release();
};

class RefCountNTSImpl : public RefCountNTSImplCore {
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

// Lets WeakPtr know when the object dies.
class RefCountWeakSupportImpl : public RefCountNTSImpl {
protected:
    mutable WeakPtrProxy *pWeakProxy;

public:
    RefCountWeakSupportImpl() : pWeakProxy(0) { }
    virtual ~RefCountWeakSupportImpl();

    WeakPtrProxy *CreateWeakProxy() const;
};

// Adds the memory statistic of the class to a counter.
template <class Base, int StatType>
class RefCountBaseStatImpl : public Base {
public:
    RefCountBaseStatImpl() { }

    SF_MEMORY_REDEFINE_NEW(RefCountBaseStatImpl, StatType)
};

// Base classes for objects with a counter: RefCountBase for any thread, V with virtual AddRef and Release, NTS for one thread,
// WeakSupport for one thread with weak pointers. C is the class itself and keeps the bases of different classes apart.
template <class C, int StatType>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType> {
public:
    RefCountBase() { }
};

template <class C, int StatType>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, StatType> {
public:
    RefCountBaseV() { }
};

template <class C, int StatType>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType> {
public:
    RefCountBaseNTS() { }
};

template <class C, int StatType>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatType> {
public:
    RefCountBaseWeakSupport() { }
};

enum PickType {
    PickValue,
};

// A pointer whose reference goes to the Ptr that takes it.
template <typename T>
class Pickable {
public:
    Pickable() : pV(0) { }
    explicit Pickable(T *p) : pV(p) { }
    Pickable(T *p, PickType) : pV(p) {
        if (pV)
            pV->AddRef();
    }

    template <typename OT>
    Pickable(const Pickable<OT> &other) : pV(other.GetPtr()) { }

    Pickable &operator=(const Pickable &other) {
        pV = other.pV;
        return *this;
    }

    T *GetPtr() const { return pV; }
    T *operator->() const { return pV; }
    T &operator*() const { return *pV; }

private:
    T *pV;
};

template <typename T>
Pickable<T> MakePickable(T *p) {
    return Pickable<T>(p);
}

// Holds a reference to an object. Assignment of a pointer adds a reference, of an object (*new T) takes over the one it has.
template <class C>
class Ptr {
protected:
    C *pObject;

public:
    Ptr() : pObject(0) { }
    Ptr(C &robj) : pObject(&robj) { }
    Ptr(Pickable<C> v) : pObject(v.GetPtr()) { }
    Ptr(Ptr<C> &other, PickType) : pObject(other.pObject) { other.pObject = 0; }
    Ptr(C *pobj) {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C> &src) {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }

    template <class R>
    Ptr(Ptr<R> &src) {
        if (src)
            src->AddRef();
        pObject = src;
    }

    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

    bool operator==(const Ptr &other) const { return pObject == other.pObject; }
    bool operator!=(const Ptr &other) const { return pObject != other.pObject; }
    bool operator==(C *pother) const { return pObject == pother; }
    bool operator!=(C *pother) const { return pObject != pother; }
    bool operator<(const Ptr &other) const { return pObject < other.pObject; }

    template <class R>
    const Ptr<C> &operator=(const Ptr<R> &src) {
        if (src)
            src->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src;
        return *this;
    }

    const Ptr<C> &operator=(const Ptr<C> &src) {
        if (src)
            src->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src;
        return *this;
    }

    const Ptr<C> &operator=(C *psrc) {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }

    const Ptr<C> &operator=(C &src) {
        if (pObject)
            pObject->Release();
        pObject = &src;
        return *this;
    }

    Ptr<C> &operator=(Pickable<C> src) { return Pick(src); }

    Ptr<C> &SetPtr(const Ptr<C> &src) {
        *this = src;
        return *this;
    }
    Ptr<C> &SetPtr(C *psrc) {
        *this = psrc;
        return *this;
    }
    Ptr<C> &SetPtr(C &src) {
        *this = src;
        return *this;
    }
    Ptr<C> &SetPtr(Pickable<C> src) { return Pick(src); }

    void NullWithoutRelease() { pObject = 0; }

    void Clear() {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }

    C *&GetRawRef() { return pObject; }

    C *GetPtr() const { return pObject; }
    C &operator*() const { return *pObject; }
    C *operator->() const { return pObject; }
    operator C *() const { return pObject; }

    // Takes over the reference of the source.
    Ptr<C> &Pick(Ptr<C> &src) {
        if (&src != this) {
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            src.pObject = 0;
        }
        return *this;
    }
    Ptr<C> &Pick(Pickable<C> src) {
        if (src.GetPtr() != pObject) {
            if (pObject)
                pObject->Release();
            pObject = src.GetPtr();
        }
        return *this;
    }
    Ptr<C> &Pick(C *p) {
        if (p != pObject) {
            if (pObject)
                pObject->Release();
            pObject = p;
        }
        return *this;
    }
};

// A Ptr that can be made from a pointer to const.
template <class C>
class ConstPtr : public Ptr<C> {
public:
    ConstPtr() { }
    ConstPtr(const C &robj) : Ptr<C>(const_cast<C &>(robj)) { }
    ConstPtr(const C *pobj) : Ptr<C>(const_cast<C *>(pobj)) { }
    ConstPtr(const Ptr<C> &src) : Ptr<C>(src) { }
    ConstPtr(const ConstPtr<C> &src) : Ptr<C>(src) { }
};

// Stands between weak pointers and their object, and outlives it.
class WeakPtrProxy : public NewOverrideBase<2> {
public:
    WeakPtrProxy(RefCountWeakSupportImpl *pobject) : RefCount(1), pObject(pobject) { }

    bool IsAlive() const { return pObject != 0; }
    void NotifyObjectDied() { pObject = 0; }

    RefCountWeakSupportImpl *GetObjectA() const { return pObject; }

    void AddRef() { RefCount++; }
    void Release() {
        if (--RefCount == 0)
            delete this;
    }

private:
    WeakPtrProxy(const WeakPtrProxy &) { }
    void operator=(const WeakPtrProxy &) { }

    int RefCount;
    RefCountWeakSupportImpl *pObject;
};

// Refers to an object of a class with RefCountBaseWeakSupport without keeping it alive.
template <class C>
class WeakPtr {
public:
    WeakPtr() { }
    WeakPtr(C *ptr) : pProxy(*(ptr ? ptr->CreateWeakProxy() : (WeakPtrProxy *)0)) { }
    WeakPtr(const Ptr<C> &ptr) : pProxy(*(ptr.GetPtr() ? ptr->CreateWeakProxy() : (WeakPtrProxy *)0)) { }

    void operator=(C *ptr) {
        if (ptr)
            pProxy = *ptr->CreateWeakProxy();
        else
            pProxy.Clear();
    }
    void operator=(const Ptr<C> &ptr) { operator=(ptr.GetPtr()); }

    operator Ptr<C>() const { return Ptr<C>(GetObjectThroughProxy()); }

    bool operator==(C *ptr) { return GetObjectThroughProxy() == ptr; }
    bool operator==(const Ptr<C> &ptr) { return GetObjectThroughProxy() == ptr.GetPtr(); }

private:
    // The object, or null and no proxy when it is dead. An object in its destructor counts as dead.
    C *GetObjectThroughProxy() const {
        C *obj = 0;
        if (pProxy) {
            if (pProxy->IsAlive()) {
                obj = static_cast<C *>(pProxy->GetObjectA());
                if (obj->GetRefCount() == 0)
                    obj = 0;
            } else
                pProxy.Clear();
        }
        return obj;
    }

    mutable Ptr<WeakPtrProxy> pProxy;
};

}  // namespace Scaleform

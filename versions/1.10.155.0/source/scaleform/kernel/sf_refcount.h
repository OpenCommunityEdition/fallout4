#pragma once
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform { class MemoryHeap; class RefCountImpl; class RefCountImplCore; class RefCountNTSImpl; class RefCountNTSImplCore; class RefCountVImpl; class RefCountWeakSupportImpl; class WeakPtrProxy; struct MemAddressStub; template <class T> class ConstPtr; template <class T> class Pickable; template <class T> class Ptr; }

namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    RefCountImplCore(const Scaleform::RefCountImplCore &);
    RefCountImplCore();
    int GetRefCount() const;
    static void checkInvalidDelete(Scaleform::RefCountImplCore *);
    void operator=(const Scaleform::RefCountImplCore &);
protected:
    volatile int RefCount;  // 0x8
};

class RefCountNTSImplCore {
public:
    virtual ~RefCountNTSImplCore();
    RefCountNTSImplCore();
    int GetRefCount() const;
    static void checkInvalidDelete(Scaleform::RefCountNTSImplCore *);
    void operator=(const Scaleform::RefCountNTSImplCore &);
protected:
    int RefCount;  // 0x8
};

class RefCountImpl : public Scaleform::RefCountImplCore {
public:
    void AddRef();
    void Release();
};

class RefCountVImpl : public Scaleform::RefCountImplCore {
public:
    virtual void AddRef();
    virtual void Release();
};

class RefCountNTSImpl : public Scaleform::RefCountNTSImplCore {
public:
    void AddRef() const;
    void Release() const;
};

class RefCountWeakSupportImpl : public Scaleform::RefCountNTSImpl {
public:
    RefCountWeakSupportImpl();
    virtual ~RefCountWeakSupportImpl();
    Scaleform::WeakPtrProxy * CreateWeakProxy() const;
protected:
    Scaleform::WeakPtrProxy * pWeakProxy;  // 0x10
};

template <class T, int U>
class RefCountBaseStatImpl : public T {
public:
    RefCountBaseStatImpl();
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64 sz);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void * p);
};

template <class T, int U>
class RefCountBase : public Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, U> {
public:
    RefCountBase();
};

template <class T, int U>
class RefCountBaseV : public Scaleform::RefCountBaseStatImpl<Scaleform::RefCountVImpl, U> {
    // TODO RefCountBaseV: DEPENDENT RefCountBaseV()
};

template <class T, int U>
class RefCountBaseNTS : public Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, U> {
public:
    RefCountBaseNTS();
};

template <class T, int U>
class RefCountBaseWeakSupport : public Scaleform::RefCountBaseStatImpl<Scaleform::RefCountWeakSupportImpl, U> {
    // TODO RefCountBaseWeakSupport: DEPENDENT RefCountBaseWeakSupport()
};

enum PickType {
    PickValue,
};

template <class T>
class Pickable {
public:
    Pickable(T *, Scaleform::PickType);
    Pickable(T *);
    Pickable();
    Scaleform::Pickable<T> & operator=(const Scaleform::Pickable<T> &);
    T * GetPtr() const;
    T * operator->() const;
    T & operator*() const;
private:
    T * pV;
};

template <class T>
class Ptr {
public:
    Ptr(const Scaleform::Ptr<T> & pobj);
    Ptr(T * pobj);
    Ptr(Scaleform::Ptr<T> &, Scaleform::PickType);
    Ptr(Scaleform::Pickable<T> pobj);
    Ptr(T & pobj);
    Ptr();
    ~Ptr();
    bool operator==(T * pother) const;
    bool operator==(const Scaleform::Ptr<T> & pother) const;
    bool operator!=(T * pother) const;
    bool operator!=(const Scaleform::Ptr<T> & pother) const;
    bool operator<(const Scaleform::Ptr<T> &) const;
    Scaleform::Ptr<T> & operator=(Scaleform::Pickable<T> src);
    const Scaleform::Ptr<T> & operator=(T & src);
    const Scaleform::Ptr<T> & operator=(T * src);
    const Scaleform::Ptr<T> & operator=(const Scaleform::Ptr<T> & src);
    Scaleform::Ptr<T> & SetPtr(Scaleform::Pickable<T>);
    Scaleform::Ptr<T> & SetPtr(T &);
    Scaleform::Ptr<T> & SetPtr(T *);
    Scaleform::Ptr<T> & SetPtr(const Scaleform::Ptr<T> &);
    void NullWithoutRelease();
    void Clear();
    T *& GetRawRef();
    T * GetPtr() const;
    T & operator*() const;
    T * operator->() const;
    operator T *() const;
    Scaleform::Ptr<T> & Pick(T *);
    Scaleform::Ptr<T> & Pick(Scaleform::Pickable<T>);
    Scaleform::Ptr<T> & Pick(Scaleform::Ptr<T> &);
protected:
    T * pObject;
};

template <class T>
class ConstPtr : public Scaleform::Ptr<T> {
public:
    ConstPtr(const Scaleform::ConstPtr<T> &);
    ConstPtr(const Scaleform::Ptr<T> &);
    ConstPtr(const T *);
    ConstPtr(const T &);
    ConstPtr();
};

class WeakPtrProxy : public Scaleform::NewOverrideBase<2> {
    WeakPtrProxy(const Scaleform::WeakPtrProxy &);
public:
    WeakPtrProxy(Scaleform::RefCountWeakSupportImpl *);
    bool IsAlive() const;
    void NotifyObjectDied();
    Scaleform::RefCountWeakSupportImpl * GetObjectA() const;
    void AddRef();
    void Release();
private:
    void operator=(const Scaleform::WeakPtrProxy &);
    int RefCount;  // 0x0
    Scaleform::RefCountWeakSupportImpl * pObject;  // 0x8
};

template <class T>
class WeakPtr {
public:
    WeakPtr(const Scaleform::Ptr<T> &);
    WeakPtr(T *);
    WeakPtr();
    void operator=(const Scaleform::Ptr<T> &);
    void operator=(T *);
    operator Scaleform::Ptr<T>() const;
    bool operator==(const Scaleform::Ptr<T> &);
    bool operator==(T *);
private:
    T * GetObjectThroughProxy() const;
    Scaleform::Ptr<Scaleform::WeakPtrProxy> pProxy;
};

}  // namespace Scaleform

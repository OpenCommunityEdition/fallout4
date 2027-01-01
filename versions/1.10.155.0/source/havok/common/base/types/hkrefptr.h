#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"

template <class T> class hkRefLoan;
template <class T> class hkRefNew;
template <class T> class hkRefPtr;

// Hands over a reference that the receiver keeps.
template <class T>
class hkRefNew {
    hkRefNew();
public:
    hkRefNew(T *ptr) : m_pntr(ptr) {}
    T *stealOwnership() {
        T *p = m_pntr;
        m_pntr = 0;
        return p;
    }
private:
    void operator=(const hkRefNew<T> &);
    T *m_pntr;
};

// A pointer whose reference belongs to somebody else.
template <class T>
class hkRefLoan {
    hkRefLoan();
public:
    hkRefLoan(T *ptr) : m_pntr(ptr) {}
    operator T *() const { return m_pntr; }
private:
    void operator=(const hkRefLoan<T> &);
    T *m_pntr;
};

template <class T>
class hkRefPtr {
public:
    typedef hkRefPtr<T> ThisType;
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkRefPtr(T *e);
    hkRefPtr(hkFinishLoadedObjectFlag e);
    hkRefPtr(hkRefNew<T> e);
    hkRefPtr(hkRefLoan<T> e);
    hkRefPtr(const hkRefPtr<T> &e);
    hkRefPtr();
    ~hkRefPtr();
    void operator=(T *e);
    void operator=(hkRefNew<T> e);
    void operator=(hkRefLoan<T> e);
    void operator=(const hkRefPtr<T> &e);
    T *val() const;
    T *operator->() const;
    void setAndDontIncrementRefCount(T *e);
    void unsetAndDontDecrementRefCount();
    operator T *() const;
private:
    T *m_pntr;
};

#include "havok/common/base/types/hkrefptr.inl"

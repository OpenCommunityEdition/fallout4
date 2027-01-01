#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

template <class T, class INT, int MASK> class hkPtrAndInt;

template <class T, class INT, int MASK>
class hkPtrAndInt {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkPtrAndInt(const hkPtrAndInt<T, INT, MASK> &);
    hkPtrAndInt(T *pntr, INT i);
    hkPtrAndInt();
    void operator=(const hkPtrAndInt<T, INT, MASK> &);
    T *operator->() const;
    operator T *() const;
    T *getPtr() const;
    INT getInt() const;
    void setPtr(T *e);
    void setInt(INT);
private:
    unsigned __int64 m_ptrAndInt;
};

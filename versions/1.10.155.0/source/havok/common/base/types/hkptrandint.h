#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

// A pointer with a small number in the bits that its alignment leaves free.
template <class T, class INT, int MASK>
class hkPtrAndInt {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkPtrAndInt();
    hkPtrAndInt(T *pntr, INT i);
    hkPtrAndInt(const hkPtrAndInt<T, INT, MASK> &other);
    void operator=(const hkPtrAndInt<T, INT, MASK> &other);
    T *getPtr() const;
    T *operator->() const;
    operator T *() const;
    INT getInt() const;
    void setPtr(T *e);
    void setInt(INT i);

private:
    unsigned __int64 m_ptrAndInt;
};

#include "havok/common/base/types/hkptrandint.inl"

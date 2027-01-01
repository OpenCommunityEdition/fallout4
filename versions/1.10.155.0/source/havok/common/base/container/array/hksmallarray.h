#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

// As hkArray, in 16 bytes.
template <class T>
class hkSmallArray {
public:
    enum {
        CAPACITY_MASK = 0x3fff,
        LOCKED_FLAG = 0x4000,
        DONT_DEALLOCATE_FLAG = 0x8000,
    };
    typedef T *iterator;
    typedef const T *const_iterator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSmallArray);
    hkSmallArray(hkFinishLoadedObjectFlag) {}
protected:
    hkSmallArray(const hkSmallArray<T> &);
public:
    hkSmallArray(int);
    hkSmallArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkSmallArray();
    int getSize() const;
    int getCapacity() const;
    hkBool isEmpty() const;
    hkBool isLocked();
    T &expandOne();
    void insertAt(int, const T &);
    void insertAt(int, const T *, int);
    void removeAt(int);
    void removeAtAndCopy(int);
    const T &operator[](int i) const;
    T &operator[](int i);
    int indexOf(const T &t) const;
    void popBack(int);
    void pushBack(const T &);
    const T &back() const;
    T &back();
    void removeAllAndCopy(const T &);
    const T *begin() const;
    T *begin();
    const T *end() const;
    T *end();
    void reserve(int);
    static void copyBackwards(T *, const T *, int);
    void clearAndDeallocate();
protected:
    void operator=(const hkSmallArray<T> &);
    void releaseMemory();
    T *m_data;
    unsigned short m_size;
    unsigned short m_capacityAndFlags;
};

#include "havok/common/base/container/array/hksmallarray.inl"

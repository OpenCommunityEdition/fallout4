#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkFinishLoadedObjectFlag;
template <class T> class hkSmallArray;

template <class T>
class hkSmallArray {
public:
    typedef T *iterator;
    typedef const T *const_iterator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSmallArray);
    hkSmallArray(hkFinishLoadedObjectFlag);
protected:
    hkSmallArray(const hkSmallArray<T> &);
public:
    hkSmallArray(int);
    hkSmallArray();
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

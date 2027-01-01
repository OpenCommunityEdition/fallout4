#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

template <class T>
class hkFixedArray {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    // TODO operator[]: const DEPENDENT & operator[](int)
    // TODO operator[]: DEPENDENT & operator[](int)
    // TODO begin: const DEPENDENT * begin()
    // TODO begin: DEPENDENT * begin()
protected:
    hkFixedArray();
    // TODO hkFixedArray: void hkFixedArray(DEPENDENT *, int)
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkLocalBuffer(int capacity, const char * what);
    ~hkLocalBuffer();
    int getSize() const;
};

#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
template <class T, int U, class V> class hkInplaceArray;
template <class T> class hkArrayBase;

template <class T, int U, class V>
class hkInplaceArray : public hkArray<T, V> {
public:
    typedef hkInplaceArray<T, U, V> mytype;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkInplaceArray(hkFinishLoadedObjectFlag size);
    hkInplaceArray(const hkInplaceArray<T, U, V> & size);
    hkInplaceArray(int size);
    ~hkInplaceArray();
    hkArray<T, V> & operator=(const hkInplaceArray<T, U, V> &);
    hkArray<T, V> & operator=(const hkArrayBase<T> &);
    void optimizeCapacity(int, unsigned int);
    hkBool wasReallocated() const;
    int stillInplaceUsingMask() const;
    T m_storage[U];
};

template <class T, int U, class V>
class hkInplaceArrayAligned16 : public hkArray<T, V> {
public:
    typedef hkInplaceArray<T, U, hkContainerHeapAllocator> mytype;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkInplaceArrayAligned16(hkFinishLoadedObjectFlag size);
    hkInplaceArrayAligned16(int size);
    ~hkInplaceArrayAligned16();
    // TODO operator=: its parameters differ between instantiations
    // TODO operator=: its parameters differ between instantiations
    hkBool wasReallocated() const;
    int stillInplaceUsingMask() const;
    const T & getStorage(int) const;
    T & getStorage(int);
    // TODO m_storage: its type differs between instantiations, such as unsigned char[192]
    int m_padding;
};

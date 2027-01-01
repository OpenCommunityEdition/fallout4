#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class Dummy;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkIntRealPair;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U, class V> class hkSet;
template <class T> struct hkMapOperations;
namespace hkTrait { template <int T> struct TraitBool; }

template <class T, class U, class V>
class hkSet {
public:
    typedef hkSet<T, hkContainerTempAllocator, V> Temp;
    typedef hkSet<T, hkContainerDebugAllocator, V> Debug;
    typedef hkSet<T, hkContainerHeapAllocator, V> Heap;
    typedef Dummy * Iterator;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSet(void *, int);
    hkSet(hkFinishLoadedObjectFlag);
    hkSet();
    unsigned int contains(T) const;
    unsigned int insert(T);
    unsigned int tryInsert(T, hkResult &);
    hkResult remove(T);
    void remove(Dummy *);
    int getSize() const;
    int getCapacity() const;
    bool shouldResize() const;
    Dummy * getIterator() const;
    Dummy * findElement(T) const;
    T getElement(Dummy *) const;
    void updateElement(Dummy *, const T &);
    Dummy * getNext(Dummy *) const;
    unsigned int isValid(Dummy *) const;
    void clear();
    hkResult reserve(int);
    int getHashMod() const;
    void optimizeCapacity(int);
    static int getSizeInBytesFor(int);
    static int getCapacityFor(int);
protected:
    hkResult resizeTable(int);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkArray<T, hkContainerHeapAllocator> m_elem;
    int m_numElems;
};

class hkSetUint32 : public hkSet<unsigned int, hkContainerHeapAllocator, hkMapOperations<unsigned int> > {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSetUint32(hkFinishLoadedObjectFlag);
    hkSetUint32();
    static const hkInternalClassMember Members[0];
};

class hkSetUint64 : public hkSet<unsigned __int64, hkContainerHeapAllocator, hkMapOperations<unsigned __int64> > {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSetUint64(hkFinishLoadedObjectFlag);
    hkSetUint64();
    static const hkInternalClassMember Members[0];
};

struct hkIntRealPair {
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkIntRealPair(hkFinishLoadedObjectFlag);
    hkIntRealPair(int, float);
    hkIntRealPair();
    static const hkInternalClassMember Members[0];
    int m_key;  // 0x0
    float m_value;  // 0x4
};

class hkSetIntFloatPair : public hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair> > {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSetIntFloatPair(hkFinishLoadedObjectFlag);
    hkSetIntFloatPair();
    static const hkInternalClassMember Members[0];
};

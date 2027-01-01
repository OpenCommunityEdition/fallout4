#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class Dummy;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkIntRealPair;
struct hkInternalClassMember;
struct hkResult;
template <class KEY, class Allocator, class OPS> class hkSet;
template <class KEY> struct hkMapOperations;

template <class KEY, class Allocator, class OPS>
class hkSet {
public:
    typedef hkSet<KEY, hkContainerTempAllocator, OPS> Temp;
    typedef hkSet<KEY, hkContainerDebugAllocator, OPS> Debug;
    typedef hkSet<KEY, hkContainerHeapAllocator, OPS> Heap;
    typedef Dummy *Iterator;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSet);
    hkSet(void *, int);
    hkSet(hkFinishLoadedObjectFlag);
    hkSet();
    unsigned int contains(KEY) const;
    unsigned int insert(KEY);
    unsigned int tryInsert(KEY, hkResult &);
    hkResult remove(KEY);
    void remove(Dummy *);
    int getSize() const;
    int getCapacity() const;
    bool shouldResize() const;
    Dummy *getIterator() const;
    Dummy *findElement(KEY) const;
    KEY getElement(Dummy *) const;
    void updateElement(Dummy *, const KEY &);
    Dummy *getNext(Dummy *) const;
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
    static const hkInternalClassMember Members[];
protected:
    hkArray<KEY, hkContainerHeapAllocator> m_elem;
    int m_numElems;
};

class hkSetUint32 : public hkSet<unsigned int, hkContainerHeapAllocator, hkMapOperations<unsigned int> > {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSetUint32);
    hkSetUint32(hkFinishLoadedObjectFlag);
    hkSetUint32();
    static const hkInternalClassMember Members[];
};

class hkSetUint64 : public hkSet<unsigned __int64, hkContainerHeapAllocator, hkMapOperations<unsigned __int64> > {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSetUint64);
    hkSetUint64(hkFinishLoadedObjectFlag);
    hkSetUint64();
    static const hkInternalClassMember Members[];
};

struct hkIntRealPair {
    HK_DECLARE_POD_TYPE();
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkIntRealPair);
    hkIntRealPair(hkFinishLoadedObjectFlag);
    hkIntRealPair(int, float);
    hkIntRealPair();
    static const hkInternalClassMember Members[];
    int m_key;
    float m_value;
};

class hkSetIntFloatPair : public hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair> > {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSetIntFloatPair);
    hkSetIntFloatPair(hkFinishLoadedObjectFlag);
    hkSetIntFloatPair();
    static const hkInternalClassMember Members[];
};

#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hktrait.h"

class hkClass;
struct hkInternalClassMember;

// A hash table with keys only. Its array has as many elements as the table has places.
template <class KEY, class Allocator = hkContainerHeapAllocator, class OPS = hkMapOperations<KEY> >
class hkSet {
public:
    typedef hkSet<KEY, hkContainerTempAllocator, OPS> Temp;
    typedef hkSet<KEY, hkContainerDebugAllocator, OPS> Debug;
    typedef hkSet<KEY, hkContainerHeapAllocator, OPS> Heap;
    typedef Dummy *Iterator;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSet);
    hkSet() : m_numElems(0) {}
    hkSet(void *ptr, int sizeInBytes);
    hkSet(hkFinishLoadedObjectFlag f) : m_elem(f) {}
    unsigned int contains(KEY key) const { return isValid(findElement(key)); }
    unsigned int insert(KEY key);
    unsigned int tryInsert(KEY key, hkResult &res);
    hkResult remove(KEY key);
    void remove(Dummy *it);
    int getSize() const { return m_numElems; }
    int getCapacity() const { return m_elem.getSize(); }
    bool shouldResize() const { return 2 * m_numElems > getHashMod(); }
    Dummy *getIterator() const;
    Dummy *findElement(KEY key) const;
    KEY getElement(Dummy *it) const { return m_elem[static_cast<int>(reinterpret_cast<__int64>(it))]; }
    void updateElement(Dummy *it, const KEY &key) { m_elem[static_cast<int>(reinterpret_cast<__int64>(it))] = key; }
    Dummy *getNext(Dummy *it) const;
    unsigned int isValid(Dummy *it) const { return static_cast<int>(reinterpret_cast<__int64>(it)) < m_elem.getSize(); }
    void clear();
    hkResult reserve(int numElements);
    int getHashMod() const { return m_elem.getSize() - 1; }
    void optimizeCapacity(int numFreeElemsLeft);
    static int getSizeInBytesFor(int numOfKeys) { return getCapacityFor(numOfKeys) * static_cast<int>(sizeof(KEY)); }
    static int getCapacityFor(int numOfKeys);
protected:
    hkResult resizeTable(int newcap);
public:
    static const hkInternalClassMember Members[];
protected:
    hkArray<KEY, Allocator> m_elem;
    int m_numElems;
};

class hkSetUint32 : public hkSet<unsigned int> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSetUint32);
    hkSetUint32() {}
    hkSetUint32(hkFinishLoadedObjectFlag f) : hkSet<unsigned int>(f) {}
    static const hkInternalClassMember Members[];
};

class hkSetUint64 : public hkSet<unsigned __int64> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSetUint64);
    hkSetUint64() {}
    hkSetUint64(hkFinishLoadedObjectFlag f) : hkSet<unsigned __int64>(f) {}
    static const hkInternalClassMember Members[];
};

struct hkIntRealPair {
    HK_DECLARE_POD_TYPE();
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkIntRealPair);
    hkIntRealPair() {}
    hkIntRealPair(int key, float value) : m_key(key), m_value(value) {}
    hkIntRealPair(hkFinishLoadedObjectFlag) {}
    static const hkInternalClassMember Members[];
    int m_key;
    float m_value;
};

class hkSetIntFloatPair : public hkSet<hkIntRealPair> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSetIntFloatPair);
    hkSetIntFloatPair() {}
    hkSetIntFloatPair(hkFinishLoadedObjectFlag f) : hkSet<hkIntRealPair>(f) {}
    static const hkInternalClassMember Members[];
};

#pragma once
#include "havok/common/base/container/pointermultimap/hkmultimap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class Dummy;
class hkBool;
struct hkContainerHeapAllocator;
struct hkMultiMapIntegralOperations;
struct hkResult;
template <class KEY, class VAL> class hkPointerMultiMap;
template <class KEY> struct hkMultiMapOperations;

template <int SIZE>
struct hkPointerMultiMapStorage {
    typedef unsigned __int64 Type;
};

template <class T>
struct hkPointerMultiMapSelectOperations {
    typedef hkMultiMapIntegralOperations Operations;
};

template <class KEY, class VAL>
class hkPointerMultiMap {
public:
    typedef hkPointerMultiMap<KEY, VAL> ThisType;
    typedef unsigned __int64 Storage;
    typedef Dummy *Iterator;
    typedef hkMultiMapOperations<unsigned __int64> Operations;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPointerMultiMap);
private:
    hkPointerMultiMap(const hkPointerMultiMap<KEY, VAL> &);
public:
    hkPointerMultiMap(void *, int);
    hkPointerMultiMap();
    void insert(KEY, VAL);
    hkResult tryInsert(KEY, VAL);
    Dummy *findKey(KEY) const;
    Dummy *findKeyWithValue(KEY, VAL) const;
    Dummy *findOrInsertKey(KEY, VAL);
    hkBool hasKey(KEY) const;
    VAL getWithDefault(KEY, VAL) const;
    hkResult get(KEY, VAL *) const;
    hkResult remove(KEY, VAL);
    hkResult remove(KEY);
    void remove(Dummy *);
    int removeAll(KEY);
    int getSize() const;
    int getCapacity() const;
    int getMemSize() const;
    void *getMemStart() const;
    hkBool isOk() const;
    Dummy *getIterator() const;
    KEY getKey(Dummy *) const;
    VAL getValue(Dummy *) const;
    void setValue(Dummy *, VAL);
    Dummy *getNext(Dummy *, KEY) const;
    Dummy *getNext(Dummy *) const;
    int findNumEntries(KEY, VAL) const;
    int findNumEntries(KEY) const;
    hkBool isValid(Dummy *) const;
    void clear();
    void reserve(int);
    void swap(hkPointerMultiMap<KEY, VAL> &);
    hkBool wasReallocated() const;
    static int getSizeInBytesFor(int);
private:
    void operator=(const hkPointerMultiMap<KEY, VAL> &);
protected:
    hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> m_map;
};

#pragma once
#include "havok/source/common/base/container/pointermultimap/hkmultimap.h"

class Dummy;
class hkBool;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkPointerMultiMap;
template <class T> struct hkMultiMapOperations;

template <class T, class U>
class hkPointerMultiMap {
public:
    typedef hkPointerMultiMap<T, U> ThisType;
    typedef unsigned __int64 Storage;
    typedef Dummy * Iterator;
    typedef hkMultiMapOperations<unsigned __int64> Operations;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hkPointerMultiMap(const hkPointerMultiMap<T, U> &);
public:
    hkPointerMultiMap(void *, int);
    hkPointerMultiMap();
    void insert(T, U);
    hkResult tryInsert(T, U);
    Dummy * findKey(T) const;
    Dummy * findKeyWithValue(T, U) const;
    Dummy * findOrInsertKey(T, U);
    hkBool hasKey(T) const;
    U getWithDefault(T, U) const;
    hkResult get(T, U *) const;
    hkResult remove(T, U);
    hkResult remove(T);
    void remove(Dummy *);
    int removeAll(T);
    int getSize() const;
    int getCapacity() const;
    int getMemSize() const;
    void * getMemStart() const;
    hkBool isOk() const;
    Dummy * getIterator() const;
    T getKey(Dummy *) const;
    U getValue(Dummy *) const;
    void setValue(Dummy *, U);
    Dummy * getNext(Dummy *, T) const;
    Dummy * getNext(Dummy *) const;
    int findNumEntries(T, U) const;
    int findNumEntries(T) const;
    hkBool isValid(Dummy *) const;
    void clear();
    void reserve(int);
    void swap(hkPointerMultiMap<T, U> &);
    hkBool wasReallocated() const;
    static int getSizeInBytesFor(int);
private:
    void operator=(const hkPointerMultiMap<T, U> &);
protected:
    hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> m_map;
};

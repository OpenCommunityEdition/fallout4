#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"

class Dummy;
class hkBool;
struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkResult;
template <class T, class U, class V> class hkPointerMap;
template <class T> struct hkMapOperations;

template <class T, class U>
struct hkPointerMapCast {
    // TODO StoreCast: unsigned __int64 StoreCast(DEPENDENT)
    // TODO LoadCast: DEPENDENT LoadCast(unsigned __int64)
};

template <class T, class U, class V>
class hkPointerMap {
public:
    enum InternalInitializer {
        UNINITIALIZED,
    };
    typedef unsigned __int64 Storage;
    typedef Dummy * Iterator;
    typedef hkPointerMap<T, U, hkContainerTempAllocator> Temp;
    typedef hkPointerMap<T, U, hkContainerDebugAllocator> Debug;
    typedef hkPointerMap<T, U, hkContainerHeapAllocator> Heap;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hkPointerMap(const hkPointerMap<T, U, hkContainerHeapAllocator> &);
protected:
    hkPointerMap(typename hkPointerMap<T, U, V>::InternalInitializer);
public:
    hkPointerMap(void *, int);
    hkPointerMap();
    ~hkPointerMap();
    void init(void *, int);
    unsigned int insert(T key, U val);
    unsigned int tryInsert(T, U, hkResult &);
    Dummy * findKey(T key) const;
    Dummy * findOrInsertKey(T, U);
    hkBool hasKey(T key) const;
    U getWithDefault(T key, U def) const;
    hkResult get(T key, U * out) const;
    hkResult remove(T key);
    void remove(Dummy * key);
    int getSize() const;
    int getCapacity() const;
    int getMemSize() const;
    void * getMemStart() const;
    hkBool isOk() const;
    Dummy * getIterator() const;
    T getKey(Dummy * i) const;
    U getValue(Dummy * i) const;
    void setValue(Dummy *, U);
    Dummy * getNext(Dummy * i) const;
    hkBool isValid(Dummy * i) const;
    void clear();
    void reserve(int numElements);
    void swap(hkPointerMap<T, U, V> &);
    hkBool wasReallocated() const;
    void setOwnedData(void *, int, int);
    static int getSizeInBytesFor(int);
    // TODO operator=: its parameters differ between instantiations
protected:
    hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, V> m_map;
};

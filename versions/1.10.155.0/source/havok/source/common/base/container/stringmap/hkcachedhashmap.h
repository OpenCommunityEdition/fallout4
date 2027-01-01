#pragma once
#include "havok/source/common/base/container/stringmap/hkstringmap.h"

class Dummy;
class hkBool;
struct hkResult;
template <class T, class U> class hkCachedHashMap;

template <class T, class U>
class hkCachedHashMap {
public:
    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };
    typedef hkCachedHashMap<hkStringMapOperations, U> ThisType;
    typedef Dummy * Iterator;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkCachedHashMap(hkStringMapOperations);
    ~hkCachedHashMap();
    Dummy * getIterator() const;
    unsigned __int64 getKey(Dummy *) const;
    unsigned __int64 getValue(Dummy *) const;
    void setValue(Dummy *, unsigned __int64);
    Dummy * getNext(Dummy *) const;
    hkBool isValid(Dummy *) const;
    void insert(unsigned __int64, unsigned __int64);
    Dummy * findKey(unsigned __int64) const;
    Dummy * findOrInsertKey(unsigned __int64, unsigned __int64);
    hkBool hasKey(unsigned __int64) const;
    unsigned __int64 getOrInsert(unsigned __int64, unsigned __int64);
    unsigned __int64 getWithDefault(unsigned __int64, unsigned __int64) const;
    hkResult get(unsigned __int64, unsigned __int64 *) const;
    hkResult remove(unsigned __int64);
    void remove(Dummy *);
    int getSize() const;
    hkBool isOk() const;
    void clear();
    void swap(hkCachedHashMap<hkStringMapOperations, U> &);
    void merge(const hkCachedHashMap<hkStringMapOperations, U> &);
    int getCapacity() const;
    void reserve(int);
protected:
    void resizeTable(int);
    typename hkCachedHashMap<hkStringMapOperations, U>::Elem * m_elem;
    int m_numElems;
    int m_hashMod;
    hkStringMapOperations m_ops;
};

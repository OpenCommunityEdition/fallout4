#pragma once
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"

class Dummy;
class hkBool;
struct hkResult;
struct hkStringMapOperations;
template <class T, class U> class hkStringMap;

template <class T, class U>
class hkStringMap {
public:
    typedef hkCompileError::StaticAssertTest<1> hkStaticAssertTypedef37;
    typedef Dummy * Iterator;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStringMap();
    // TODO insert: void insert(const char *, DEPENDENT)
    Dummy * findKey(const char *) const;
    // TODO findOrInsertKey: Dummy * findOrInsertKey(const char *, DEPENDENT)
    hkBool hasKey(const char *) const;
    // TODO getOrInsert: DEPENDENT getOrInsert(const char *, DEPENDENT)
    // TODO getWithDefault: DEPENDENT getWithDefault(const char *, DEPENDENT)
    // TODO get: hkResult get(const char *, DEPENDENT *)
    hkResult remove(const char *);
    void remove(Dummy *);
    int getSize() const;
    hkBool isOk() const;
    Dummy * getIterator() const;
    const char * getKey(Dummy *) const;
    // TODO getValue: DEPENDENT getValue(Dummy *)
    // TODO setValue: void setValue(Dummy *, DEPENDENT)
    Dummy * getNext(Dummy *) const;
    hkBool isValid(Dummy *) const;
    void clear();
    void reset();
    void swap(hkStringMap<T, U> &);
    void merge(const hkStringMap<T, U> &);
    int getCapacity() const;
    void reserve(int);
protected:
    hkCachedHashMap<hkStringMapOperations, U> m_map;
};

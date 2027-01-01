#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"

class Dummy;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkStorageStringMap;

template <class T, class U>
class hkStorageStringMap : public hkStringMap<T, hkContainerHeapAllocator> {
public:
    typedef Dummy * Iterator;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ~hkStorageStringMap();
    const char * insert(const char *, T);
    T getOrInsert(const char *, T);
    hkResult remove(const char *);
    void remove(Dummy *);
    void clear();
    void swap(hkStorageStringMap<T, hkContainerHeapAllocator> &);
    void merge(const hkStringMap<T, hkContainerHeapAllocator> &);
};

#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"

class ScrapHeap;
template <class T, class U, class V> struct BSTHashMapTraits;
template <class T, class U, template <class, class> class V, class W, class X, int Y> struct BSTScatterTableTraits;
template <class T, class U, template <class, class> class V> struct BSTScatterTableEntry;
template <class T, class U> class BSTDefaultScrapScatterTable;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTScatterTableDefaultKVStorage;
template <class T> class BSTScatterTableScrapAllocator;
template <class T> struct BSTScatterTableDefaultHashPolicy;

template <class T>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator();
    ~BSTScatterTableScrapAllocator();
    T * Allocate(unsigned int auiCount) const;
    void Deallocate(T * apBlock) const;
    static const bool bAllocatorFreeMemoryOnClearC;
private:
    ScrapHeap * pThreadScrapHeap;
};

template <class T, class U>
class BSTDefaultScrapScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<T, U, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<T>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<T, U, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<T, U, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<T>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<T, U, BSTScatterTableDefaultKVStorage> >, 8> > BaseType;
protected:
    BSTDefaultScrapScatterTable(unsigned int auiSize);
    BSTDefaultScrapScatterTable();
};

template <class T, class U>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<T, U, BSTDefaultScrapScatterTable<T, U> > > {
public:
    typedef BSTHashMapBase<BSTHashMapTraits<T, U, BSTDefaultScrapScatterTable<T, U> > > BaseType;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 auiBytes);
    static void operator delete(void *, void *);
    static void operator delete(void * apMem);
    BSTScrapHashMap(const BSTScrapHashMap<T, U> & auiBaseSize);
    BSTScrapHashMap(unsigned int auiBaseSize);
    BSTScrapHashMap();
    ~BSTScrapHashMap();
private:
    const BSTScrapHashMap<T, U> & operator=(const BSTScrapHashMap<T, U> &);
};

#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"

template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy;

template <class T, int U>
struct StaticAllocator {
    T * Allocate(unsigned int auiCount) const;
    void Deallocate(T * apBlock) const;
    static const bool bAllocatorFreeMemoryOnClearC;
    // TODO Buffer: its type differs between instantiations, such as char[384]
};

template <class T, class U, int V, template <class> class W>
struct BSTStaticHashMapBase {
    template <class X>
    struct Allocator : public StaticAllocator<X, DEPENDENT> {
    };
    template <class X, class Y>
    struct ScatterTableType : public BSTScatterTable<T, U, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, typename BSTStaticHashMapBase<T, U, V, BSTScatterTableDefaultHashPolicy>::Allocator, DEPENDENT> {
    };
    typedef BSTHashMap<T, U, typename BSTStaticHashMapBase<T, U, V, BSTScatterTableDefaultHashPolicy>::ScatterTableType> HashMapType;
};

template <class T, class U, int V, template <class> class W>
class BSTStaticHashMap : public BSTHashMap<T, U, typename BSTStaticHashMapBase<T, U, V, BSTScatterTableDefaultHashPolicy>::ScatterTableType> {
};

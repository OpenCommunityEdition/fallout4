#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"

// Maps the IDs of shader techniques to shaders. A shader knows its ID, so that the table has no keys.
namespace BSShaderTechniqueIDMap {

template <class T>
struct HashPolicy {
    static T Hash(const T aKey) { return aKey; }
};

template <class T, class U>
struct StoragePolicy {
    typedef const T KeyArgType;
    typedef const T KeyRetType;
    typedef const U ValueArgType;
    typedef const U ValueRetType;

    StoragePolicy(T, U aValue) : Value(aValue) {}
    StoragePolicy(const StoragePolicy<T, U> &aValue) : Value(aValue.Value) {}

    T QKey() const { return Value->uiID; }
    U QValue() const { return Value; }
    void SetValue(U aValue) { Value = aValue; }
    void Set(const StoragePolicy<T, U> &aValue) { Value = aValue.Value; }
    void Set(T, U aValue) { Value = aValue; }

    U Value;
};

template <class T, class U>
struct Traits {
    typedef T KeyType;
    typedef U ValueType;
    typedef BSTScatterTableEntry<T, U, StoragePolicy> EntryType;
    typedef HashPolicy<T> HashType;
    typedef BSTScatterTableHeapAllocator<EntryType> AllocType;
    enum { DefaultSize = 8 };
    static const bool bFreeMemoryOnClearC = AllocType::bAllocatorFreeMemoryOnClearC;
};

template <class T, class U>
struct MapPolicy : public BSTScatterTableBase<Traits<T, U> > {
    typedef BSTScatterTableBase<Traits<T, U> > BaseType;

    MapPolicy() {}
    MapPolicy(unsigned int auiSize) : BaseType(auiSize) {}
};

template <class T>
struct MapType : public BSTHashMap<unsigned int, T, MapPolicy> {};

}  // namespace BSShaderTechniqueIDMap

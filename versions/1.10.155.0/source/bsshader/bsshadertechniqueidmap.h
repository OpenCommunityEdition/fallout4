#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"

namespace BSShaderTechniqueIDMap { template <class T, class U> struct MapPolicy; template <class T, class U> struct StoragePolicy; template <class T, class U> struct Traits; template <class T> struct HashPolicy; }

namespace BSShaderTechniqueIDMap {

template <class T>
struct HashPolicy {
    static T Hash(const T aKey);
};

template <class T, class U>
struct StoragePolicy {
    typedef const unsigned int KeyArgType;
    typedef const unsigned int KeyRetType;
    typedef const U ValueArgType;
    typedef const U ValueRetType;
    StoragePolicy(const BSShaderTechniqueIDMap::StoragePolicy<unsigned int, U> & aValue);
    StoragePolicy(unsigned int, U);
    unsigned int QKey() const;
    U QValue() const;
    void SetValue(U aValue);
    void Set(const BSShaderTechniqueIDMap::StoragePolicy<unsigned int, U> &);
    void Set(unsigned int, U);
    U Value;
};

template <class T, class U>
struct Traits {
    typedef unsigned int KeyType;
    typedef U ValueType;
    // TODO typedef BSTScatterTableEntry<unsigned int, U, DEPENDENT> EntryType
    typedef BSShaderTechniqueIDMap::HashPolicy<unsigned int> HashType;
    // TODO typedef BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, U, DEPENDENT> > AllocType
    static const bool bFreeMemoryOnClearC;
};

template <class T, class U>
struct MapPolicy : public BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, U> > {
    typedef BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, U> > BaseType;
    MapPolicy(unsigned int);
    MapPolicy();
};

template <class T>
struct MapType : public BSTHashMap<unsigned int, T, BSShaderTechniqueIDMap::MapPolicy> {
};

}  // namespace BSShaderTechniqueIDMap

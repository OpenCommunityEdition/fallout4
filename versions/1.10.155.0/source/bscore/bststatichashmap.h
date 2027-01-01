#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"

#ifdef BETAVERSION
namespace BSCoreMessage {
void Error(const char *pFormat, ...);
}
#endif

// The memory of one table, in the map itself.
template <class T, int uiSize>
struct StaticAllocator {
    T *Allocate(unsigned int auiCount) const {
#ifdef BETAVERSION
        if (auiCount > uiSize)
            BSCoreMessage::Error("FixedSizeScatterTableAllocator: Not enough static memory for map");
#endif
        return reinterpret_cast<T *>(const_cast<char *>(Buffer));
    }

    void Deallocate(T *) const {}

    static const bool bAllocatorFreeMemoryOnClearC = true;

private:
    char Buffer[sizeof(T) * uiSize];
};

// The smallest size of a scatter table, a power of 2 from 8 on, with place for uiCount entries.
template <int uiCount, int uiSize = 8, bool bEnough = (uiSize >= uiCount)>
struct BSTStaticHashMapSize {
    enum { Size = BSTStaticHashMapSize<uiCount, uiSize * 2>::Size };
};

template <int uiCount, int uiSize>
struct BSTStaticHashMapSize<uiCount, uiSize, true> {
    enum { Size = uiSize };
};

template <class Key, class Value, int uiMaxEntries, template <class> class HashPolicy>
struct BSTStaticHashMapBase {
    enum { eEffectiveSize = BSTStaticHashMapSize<uiMaxEntries>::Size };

    template <class T>
    struct Allocator : public StaticAllocator<T, eEffectiveSize> {};

    template <class T, class U>
    struct ScatterTableType : public BSTScatterTable<T, U, BSTScatterTableDefaultKVStorage, HashPolicy, Allocator, eEffectiveSize> {};

    typedef BSTHashMap<Key, Value, ScatterTableType> HashMapType;
};

// A map that never allocates, for up to uiMaxEntries entries.
template <class Key, class Value, int uiMaxEntries, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTStaticHashMap : public BSTStaticHashMapBase<Key, Value, uiMaxEntries, HashPolicy>::HashMapType {};

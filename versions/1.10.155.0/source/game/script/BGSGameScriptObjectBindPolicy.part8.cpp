#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "NiObject.h"
#include <atomic>

// @f4 0x1413258a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:236
namespace f4m_1413258b0 {
namespace GameScript {
namespace ObjectBindPolicy {
// src: PC_PDB_2019 (GameScript::ObjectBindPolicy::QueuedObject)
struct QueuedObject;
}
}

// src: PC_PDB_2019 (BSTSmallSharedArray<T>): a count and either one inline element or a shared buffer.
template <class T>
class BSTSmallSharedArray
{
public:
    uint32_t uiSize;
    T*       pBuffer;
    void*    pInline[2];
};

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V, Storage>)
template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K                     key;
    V                     value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<K>)
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<...>)
template <class K, class V, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy HashPolicyType;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::Entry Entry;

    Entry* GetNewEntry(Entry* apTable);

    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0c
    Entry*   pTerminator;  // 10
};

// src: PC_PDB_2019 0x1413258b0
template <class Traits>
typename BSTScatterTableKernel<Traits>::Entry* BSTScatterTableKernel<Traits>::GetNewEntry(Entry* apTable)
{
    Entry* pEntry = 0;
    if (uiFree > 0)
    {
        const uint32_t uiMask = uiSize - 1;
        do
        {
            Entry* pCandidate = &apTable[uiLastFree = (uiLastFree - 1) & uiMask];
            if (!pCandidate->pNext)
                pEntry = pCandidate;
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}

typedef BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> QueuedObjectArray;
template class BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage> >, 8> >;
}   // namespace f4m_1413258b0

#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <memory>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x1427b3300
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1058
namespace f4m_1427b3310 {
struct HashPolicy;
struct EqualityPolicy;

struct HashEntry
{
    uintptr_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* result, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uintptr_t& key,
                   const HashPolicy* hashPolicy, const EqualityPolicy* equalityPolicy);
void BSTScatterTableBase_Rehash_2(HashTable* table);

void BSTScatterTableBase_SetAtImpl(HashTable* table, const uintptr_t& key, const HashPolicy* hashPolicy,
                   const EqualityPolicy* equalityPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, hashPolicy, equalityPolicy))
        BSTScatterTableBase_Rehash_2(table);
}
}   // namespace f4m_1427b3310

// @f4 0x1427b5910
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:148
namespace f4m_1427b5920 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1427b5920

// @f4 0x1427b5da0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:691
namespace f4m_1427b5db0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1427b5db0

// @f4 0x1427b60d0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1077
namespace f4m_1427b60e0 {
struct HashMap_1427b60e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1427b60e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1427b60e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1427b60e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1427b60e0

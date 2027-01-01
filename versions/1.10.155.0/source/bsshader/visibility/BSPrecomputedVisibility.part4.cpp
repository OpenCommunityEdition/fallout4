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

// @f4 0x1427b4fd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1427b4fe0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427b4fe0

// @f4 0x1427b5380
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1427b5390 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1427b5390

// @f4 0x1427b5740
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:171
namespace f4m_1427b5750 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1427b5750 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1427b5750(const Entry_1427b5750* a_it, const Entry_1427b5750* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1427b5750* BSTScatterTableKernel_GetOccupied(Entry_1427b5750* a_begin, Entry_1427b5750* a_end)
{
    while (IsEmpty_1427b5750(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1427b5750

// @f4 0x1427b5770
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:217
namespace f4m_1427b5780 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1427b5780

// @f4 0x1427b5790
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:215
namespace f4m_1427b57a0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1427b57a0

// @f4 0x1427b57b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:213
namespace f4m_1427b57c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1427b57c0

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

// @f4 0x1427b5e10
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1159
namespace f4m_1427b5e20 {
// The owning hash table; its entry block hangs off the object.  src: reasoned name
struct HashTableOwner {
    uint8_t unknown00[0x20];
    void* entries;   // 0x20
};

// The tag the removal helper takes but does not use.  src: reasoned name
struct RemoveTag {
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashTableOwner* owner, void* entries, uint32_t hash, const uint64_t* key, const RemoveTag& tag);

// Hashes the key and erases its entry.  src: reasoned name
void eraseEntry(HashTableOwner* owner, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    RemoveTag tag;
    BSTScatterTableKernel_ConditionalRemoveAt(owner, owner->entries, hash, key, tag);
}
}   // namespace f4m_1427b5e20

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

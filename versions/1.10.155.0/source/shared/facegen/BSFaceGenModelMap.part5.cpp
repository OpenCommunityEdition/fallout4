#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <atomic>
#include "BSTArray.h"
#include <DirectXMath.h>

// @f4 0x140681920
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTDefaultScatterTable<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> > > >::GetAt   bsthashmap.h:211
namespace f4m_140681930 {
struct FaceGenKey;
struct FaceGenResource;

struct FaceGenCacheEntry
{
    const FaceGenKey* key;
    FaceGenResource* resource;
    FaceGenCacheEntry* next;
};

struct FaceGenCacheTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    FaceGenCacheEntry* endOfChain;
    void* allocator;
    FaceGenCacheEntry* entries;
};

struct FaceGenCache
{
    const void* vtable;
    FaceGenCacheTable table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const FaceGenKey* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt(FaceGenCacheTable* table, FaceGenCacheEntry* entries, uint32_t hash,
                   const FaceGenKey* const& key, FaceGenResource** resource);

inline uint32_t HashFaceGenKey(const FaceGenKey* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

bool BSTHashMapBase_GetAt(FaceGenCache* cache, const FaceGenKey* const& key, FaceGenResource** resource)
{
    FaceGenCacheTable& table = cache->table;
    const uint32_t hash = HashFaceGenKey(key);
    return BSTScatterTableKernel_GetAt(&table, table.entries, hash, key, resource);
}
}   // namespace f4m_140681930

// @f4 0x1406819e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1133
namespace f4m_1406819f0 {
// BSTScatterTableBase_GetAtImpl: hash a 64-bit key, then look its owner up in a table.
// Callees: BSCRC32_GenerateCRC (hash), BSTScatterTableKernel_GetAt (table lookup).
struct TargetObj {
    char pad[0x20];
    void* table;
};

extern "C" {
uint32_t BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_GetAt(TargetObj* obj, void* table, uint32_t hash, void* key, void** value);
}

void BSTScatterTableBase_GetAtImpl(TargetObj* self, void* key, void** value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *(uint64_t*)key, 0);
    BSTScatterTableKernel_GetAt(self, self->table, hash, key, value);
}
}   // namespace f4m_1406819f0

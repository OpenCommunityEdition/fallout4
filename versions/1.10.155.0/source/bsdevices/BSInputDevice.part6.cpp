#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <stdio.h>

// @f4 0x141b30920
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,unsigned int>::BSTScatterTableDefaultKVStorage<BSFixedStringCS,unsigned int>   bstscattertable.h:1611
namespace f4m_141b30930 {
void BSFixedStringCS_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedStringCS_ctor(apArg1, apArg2, apArg3);
    int32_t value = *(int32_t*)(apArg3);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_141b30930

// @f4 0x141b30970
// BSTScatterTableEntry<BSFixedStringCS,unsigned int,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedStringCS,unsigned int,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141b30980 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor(Object*, unsigned __int64);

Object* BSTScatterTableEntry_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3)
{
	BSFixedStringCS_ctor(apThis, auiArg2);
	apThis->u8 = apArg3->u0;
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_141b30980

// @f4 0x141b30ba0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:209
namespace f4m_141b30bb0 {
uint64_t BSFixedStringCS_ctor(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSFixedStringCS_ctor(arg1, arg3);
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value371;
    }
}
}   // namespace f4m_141b30bb0

// @f4 0x141b30cc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSInputDevice::InputButton *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_141b30cd0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_141b30cd0

// @f4 0x141b30d50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_141b30d60 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_2(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_141b30d60

// @f4 0x141b31470
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSInputDevice::InputButton *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_141b31480 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141b31480
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141b31480* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_141b31480* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_141b31480* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_141b31480

// @f4 0x141b31500
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_141b31510 {
struct HashMap_141b31510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141b31510* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141b31510* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_141b31510* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141b31510

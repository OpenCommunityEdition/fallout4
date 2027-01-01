#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include <windows.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1401581d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,TESForm *,BSTDefaultScatterTable<BSFixedString,TESForm *> > >::GetAt   bsthashmap.h:211
namespace f4m_1401581e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1401581e0

// @f4 0x140158370
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:1133
namespace f4m_140158380 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140158380
{
    uint64_t key;
    uint64_t value;
    HashEntry_140158380* next;
};

struct HashMap_140158380
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140158380* sentinel;
    uint64_t unk18;
    HashEntry_140158380* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_140158380* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_140158380* found = nullptr;
    if (map->entries) {
        HashEntry_140158380* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140158380

// @f4 0x140158c90
// BSTHashMapBase<BSTHashMapTraits<unsigned int,TESForm *,BSTDefaultScatterTable<unsigned int,TESForm *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140158ca0 {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeSearchIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct RemovedValue
{
    void** destination;
};

struct EntryMap
{
    void* owner;
    EntryTable table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(EntryTable* table, Entry* entries, uint32_t hash,
    const uint32_t* key, RemovedValue* removed);

bool BSTHashMapBase_RemoveAt(EntryMap* map, const uint32_t* key, void** value)
{
    EntryTable* table = &map->table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    RemovedValue removed = { value };
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_140158ca0

// @f4 0x140158cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:681
namespace f4m_140158d00 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140158d00

// @f4 0x140158d20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1150
namespace f4m_140158d30 {
struct Result {
    unsigned int value;
};

struct Owner {
    char field_00[0x20];
    void* table;
};

void BSCRC32_GenerateCRC(Result* out, unsigned int key, int flag);
void BSTScatterTableKernel_ConditionalRemoveAt(Owner* owner, void* table, unsigned int hash, unsigned int* key, void** value);

// Hashes the key, then forwards the owner's table, key and value to a lookup.
void BSTScatterTableBase_RemoveAtImpl(Owner* owner, unsigned int* key, void* value) {
    Result hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    void* argument = value;
    BSTScatterTableKernel_ConditionalRemoveAt(owner, owner->table, hash.value, key, &argument);
}
}   // namespace f4m_140158d30

// @f4 0x140159370
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1077
namespace f4m_140159380 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct MapEntry
{
    uint32_t key;
    void* value;
    MapEntry* next;
};

struct InsertHint
{
};

// Hash map keyed by a 32-bit id.
struct IdMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const MapEntry* sentinel;
    void* unk18;
    MapEntry* entries;

    bool BSTScatterTableKernel_SetAt(MapEntry* table, uint32_t hash, const uint32_t& key, void* const& value, InsertHint& hint);
    void BSTScatterTableBase_Rehash_2();
    void BSTScatterTableBase_SetAtImpl_3(const uint32_t& key, void* const& value);
};

// Inserts the pair, growing the table until the insert succeeds.
void IdMap::BSTScatterTableBase_SetAtImpl_3(const uint32_t& key, void* const& value)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    uint32_t hash = crc;
    InsertHint hint;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, hint))
        BSTScatterTableBase_Rehash_2();
}
}   // namespace f4m_140159380

// @f4 0x140159400
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,TE   bstscattertable.h:1077
namespace f4m_140159410 {
struct HashMap_140159410
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140159410* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_140159410* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140159410* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_140159410

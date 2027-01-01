#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include <atomic>
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x1410c1cd0
// BSTScatterTableDefaultKVStorage<BSFixedString,CombatBehaviorResource *>::BSTScatterTableDefaultKVStorage<BSFixedString,CombatBehaviorResource *>   bstscattertable.h:1611
namespace f4m_1410c1ce0 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1410c1ce0

// @f4 0x1410c1d20
// BSTScatterTableEntry<BSFixedString,CombatBehaviorResource *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,CombatBehaviorResource *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1410c1d30 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1410c1d30

// @f4 0x1410c2580
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorResource *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:209
namespace f4m_1410c2590 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_1410c2590

// @f4 0x1410c2790
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatBehaviorThread *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:1133
namespace f4m_1410c27a0 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_1410c27a0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_1410c27a0* next;
};

struct HashMap_1410c27a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_1410c27a0* sentinel;
    uint64_t unk18;
    HashMapEntry_1410c27a0* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_1410c27a0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_1410c27a0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_1410c27a0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_1410c27a0

// @f4 0x1410c2820
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorResource *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1133
namespace f4m_1410c2830 {
struct Key;
struct Value;

struct Entry
{
    const Key* key;
    Value* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    void Find(Entry*& found, Entry* buckets, uint32_t hash, const Key* const& key) const
    {
        found = 0;
        if (buckets)
        {
            Entry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
    }
};

void BSCRC32_GenerateCRC(uint32_t* hash, const Key* key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_2(const EntryTable* table, const Key* const& key, Value*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Entry* entry;
    table->Find(entry, table->entries, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1410c2830

// @f4 0x1410c2ad0
// BSTArray<CombatBehaviorThread *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1410c2ae0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1410c2ae0

// @f4 0x1410c3350
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatBehaviorThread *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_1410c3360 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1410c3360
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1410c3360* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_1410c3360* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_1410c3360* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_1410c3360

// @f4 0x1410c33e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorResource *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1077
namespace f4m_1410c33f0 {
struct HashMap_1410c33f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1410c33f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1410c33f0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1410c33f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1410c33f0

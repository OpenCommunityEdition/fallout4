#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <float.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x1402aaa70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:209
namespace f4m_1402aaa80 {
struct S { void* f0; uint32_t f8; char pc[4]; void* f10; };
void BSTScatterTableKernel_ConstructEntry(S* self, void* b, void* c, uint32_t* d)
{
    if (!self) return;
    self->f0 = *(void**)c;
    self->f8 = *d;
    self->f10 = b;
}
}   // namespace f4m_1402aaa80

// @f4 0x1402aaaf0
// BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *,unsigned int,BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int> > >::GetAt   bsthashmap.h:211
namespace f4m_1402aab00 {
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
}   // namespace f4m_1402aab00

// @f4 0x1402aab60
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1133
namespace f4m_1402aab70 {
// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    void* key;
    uint32_t value;   // 0x08
    uint32_t pad0c;
    MapEntry* next;   // 0x10
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);

// Hash map keyed by pointer with 32-bit values.
struct PointerMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad08[8];
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20

    // Walks the chain for hash looking for key; returns the entry or null.
    MapEntry* FindEntry(uint32_t hash, void* const* key) const
    {
        MapEntry* result = 0;
        if (entries)
        {
            MapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == *key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool BSTScatterTableBase_GetAtImpl(void* const* key, uint32_t* value) const;
};

// Looks key up and copies its value out when present.
bool PointerMap::BSTScatterTableBase_GetAtImpl(void* const* key, uint32_t* value) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    MapEntry* entry = FindEntry(hash, key);
    bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}
}   // namespace f4m_1402aab70

// @f4 0x1402aad80
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1402aad90 {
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
}   // namespace f4m_1402aad90

// @f4 0x1402ab690
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1077
namespace f4m_1402ab6a0 {
struct HashMap_1402ab6a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402ab6a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402ab6a0* map);

void BSTScatterTableBase_SetAtImpl(HashMap_1402ab6a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402ab6a0

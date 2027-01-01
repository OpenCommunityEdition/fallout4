#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <pshpack1.h>
#include <poppack.h>
#include <float.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <math.h>
#include "NiObject.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x14042a610
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:209
namespace f4m_14042a620 {
struct FUN_14042a620_Target
{
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    uint64_t unk08;
};

extern "C" void BSTScatterTableKernel_ConstructEntry(FUN_14042a620_Target* self, uint64_t val_rdx, uint16_t* val_r8, uint8_t* val_r9)
{
    if (self != nullptr)
    {
        uint16_t r8_val = *val_r8;
        self->unk00 = r8_val;
        uint8_t r9_val = *val_r9;
        self->unk08 = val_rdx;
        self->unk02 = r9_val;
    }
}
}   // namespace f4m_14042a620

// @f4 0x14042ada0
// BSTHashMapBase<BSTHashMapTraits<unsigned short,bool,BSTDefaultScatterTable<unsigned short,bool> > >::GetAt   bsthashmap.h:211
namespace f4m_14042adb0 {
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
}   // namespace f4m_14042adb0

// @f4 0x14042adb0
// BSTHashMapBase<BSTHashMapTraits<TESTopic const *,BGSScene *,BSTDefaultScatterTable<TESTopic const *,BGSScene *> > >::GetAt   bsthashmap.h:211
namespace f4m_14042adc0 {
struct FUN_14042adc0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_14042adc0_Entry* next;
};

struct FUN_14042adc0_Table {
    uint8_t base[0xc];
    uint32_t capacity;
    uint8_t reserved[8];
    FUN_14042adc0_Entry* sentinel;
    uint8_t pad[8];
    FUN_14042adc0_Entry* entries;
};

// Looks up the key (hashed by its pointer bits) and copies the found value to the output; false when absent.
bool BSTHashMapBase_GetAt_2(FUN_14042adc0_Table* table, const uint64_t* key, uint64_t* value)
{
    FUN_14042adc0_Entry* result = 0;
    if (table->entries) {
        uint64_t search = *key;
        FUN_14042adc0_Entry* entry = &table->entries[(uint32_t)(search >> 3) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == search) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace f4m_14042adc0

// @f4 0x14042af30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigne   bstscattertable.h:1133
namespace f4m_14042af40 {
// CRC32-style hash used by the engine's keyed lookups.  src: modding community
void BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t seed);

struct LookupKey {
    uint16_t id;
};

struct MapNode {
    uint16_t key;    // +0
    uint8_t  value;  // +2
    uint8_t  pad[5]; // +3
    MapNode* next;   // +8
};

struct KeyedMap {
    uint8_t  pad0[4];    // +0
    uint32_t count;      // +4
    uint8_t  pad8[8];    // +8
    MapNode* end;        // +0x10
    uint8_t  pad18[8];   // +0x18
    MapNode* buckets;    // +0x20
};

// Looks up key->id in the hash table and, on a hit, copies the node's byte.
bool BSTScatterTableBase_GetAtImpl(KeyedMap* self, const LookupKey* key, uint8_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key->id, 0);

    MapNode* found = nullptr;
    MapNode* buckets = self->buckets;
    if (buckets) {
        uint32_t index = hash & (self->count - 1);
        MapNode* node = buckets + index;
        if (node && node->next) {
            do {
                if (node->key == key->id) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != self->end);
        }
    }

    bool hit = (found != nullptr);
    if (hit) {
        *out = found->value;
    }
    return hit;
}
}   // namespace f4m_14042af40

// @f4 0x14042ec30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigne   bstscattertable.h:1077
namespace f4m_14042ec40 {
// BSTScatterTableBase_SetAtImpl_3: inserts a_value under a 16-bit key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC(HashCode* a_out, unsigned int a_key, int a_unk);

struct ShortKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt(ShortKeyMap* a_map, void* a_entries, unsigned int a_hash, unsigned short* a_key,
                   void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash(ShortKeyMap* a_map);

void BSTScatterTableBase_SetAtImpl_3(ShortKeyMap* a_map, unsigned short* a_key, void* a_value)
{
    HashCode hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(a_map, a_map->entries, hashValue, a_key, a_value, &inserted)) {
        BSTScatterTableBase_Rehash(a_map);
    }
}
}   // namespace f4m_14042ec40

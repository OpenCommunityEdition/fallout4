#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include <ctype.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include <windows.h>
#include <cstdlib>
#include <stddef.h>

// @f4 0x14137ceb0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::ErrorLogger *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::ErrorLogger *>   bstscattertable.h:1611
namespace f4m_14137cec0 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14137cec0

// @f4 0x14137cee0
// BSTScatterTableEntry<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_14137cef0 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14137cef0

// @f4 0x141381500
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:209
namespace f4m_141381510 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_3(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_3(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141381510

// @f4 0x141381b40
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::ErrorLogger *,BSTDefaultScatterTable<BSFixedString,BSScript::ErrorLogger *> > >::GetAt   bsthashmap.h:211
namespace f4m_141381b50 {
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
}   // namespace f4m_141381b50

// @f4 0x141381bb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1133
namespace f4m_141381bc0 {
struct ScatterEntry141381bc0 {
    const void* key;
    void* value;
    ScatterEntry141381bc0* next;
};

struct ScatterTable141381bc0 {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ScatterEntry141381bc0* sentinel;
    void* allocator;
    ScatterEntry141381bc0* entries;

    bool Get(const void** key, void** value);
};

extern void BSCRC32_GenerateCRC(unsigned int* hash, const void* key, unsigned int seed);

// src: reasoned name (finds the key in the scatter table and copies out its value)
bool ScatterTable141381bc0::Get(const void** key, void** value)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    ScatterEntry141381bc0* result = 0;
    if (entries) {
        ScatterEntry141381bc0* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace f4m_141381bc0

// @f4 0x141383bf0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1077
namespace f4m_141383c00 {
struct HashMap_141383c00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141383c00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141383c00* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141383c00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141383c00

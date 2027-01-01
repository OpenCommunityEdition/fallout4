#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <atomic>

// @f4 0x1401b1f60
// BSTScatterTableDefaultKVStorage<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &)>::BSTScatterTableDefaultKVStorage<BSFixedString,void (__cdecl*)(BGSKeywordFunc::Keyword   bstscattertable.h:1611
namespace f4m_1401b1f70 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1401b1f70

// @f4 0x1401b1f90
// BSTScatterTableEntry<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &),BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,void (__cdecl*)(BGSKeywordFun   bstscattertable.h:70
namespace f4m_1401b1fa0 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1401b1fa0

// @f4 0x1401b2550
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:209
namespace f4m_1401b2560 {
// A keyword-handler callback. // src: PDB 1.10.155 (BGSKeywordFunc::KeywordFunctionParameters const &)
typedef void (*KeywordFunctionFn)(const class KeywordFunctionParameters& params);

// One entry of the keyword-function scatter table: the string key, the callback value and the next
// entry in the bucket's collision chain (offsets 0x00 / 0x08 / 0x10). // src: PDB 1.10.155
struct KeywordFnEntry {
    BSFixedString Key;
    KeywordFunctionFn Value;
    KeywordFnEntry* pNext;
};

// Copies an interned string handle. // src: PDB 1.10.155 (BSFixedString::BSFixedString)
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

// Builds one entry of the keyword-function scatter table: copies the key into the entry, stores the
// callback and links the entry into the bucket's chain. // src: PDB 1.10.155 BSTScatterTableKernel<...>::ConstructEntry
void BSTScatterTableKernel_ConstructEntry(KeywordFnEntry* apEntry, KeywordFnEntry* apNext, const BSFixedString* aKey,
                   const KeywordFunctionFn& aValue)
{
    if (apEntry != nullptr) {
        BSFixedString_ctor_2(&apEntry->Key, aKey);
        KeywordFunctionFn value = *aValue;
        apEntry->pNext = apNext;
        apEntry->Value = value;
    }
}
}   // namespace f4m_1401b2560

// @f4 0x1401b26b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStrin   bstscattertable.h:1133
namespace f4m_1401b26c0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1401b26c0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1401b26c0* next;
};

struct HashMap_1401b26c0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1401b26c0* sentinel;
    uint64_t unk18;
    HashEntry_1401b26c0* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1401b26c0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1401b26c0* found = nullptr;
    if (map->entries) {
        HashEntry_1401b26c0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1401b26c0

// @f4 0x1401b2bb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStrin   bstscattertable.h:1077
namespace f4m_1401b2bc0 {
struct HashMap_1401b2bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1401b2bc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1401b2bc0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1401b2bc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1401b2bc0

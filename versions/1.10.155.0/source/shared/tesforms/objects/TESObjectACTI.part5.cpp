#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"

// @f4 0x14032aa20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_14032aa30 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14032aa30

// @f4 0x14032ab90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_14032aba0 {
struct FixedStr_1401b4d80 { void* pData; };
extern "C" {
void BSFixedStringCS_ctor(FixedStr_1401b4d80* dst, const FixedStr_1401b4d80* src);
void BSFixedStringCS_op_assign(FixedStr_1401b4d80* dst, const FixedStr_1401b4d80* src);
}

struct ScatterEntry_1401b4d80;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1401b4d80* dst, ScatterEntry_1401b4d80* next, const uint32_t* key, const FixedStr_1401b4d80* value);

struct ScatterEntry_1401b4d80 {
    uint32_t key;
    FixedStr_1401b4d80 value;
    ScatterEntry_1401b4d80* next;
    __forceinline ScatterEntry_1401b4d80(ScatterEntry_1401b4d80* nextEntry, const uint32_t& newKey, const FixedStr_1401b4d80& newValue) {
        key = newKey;
        BSFixedStringCS_ctor(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1401b4d80;
extern ScatterEntry_1401b4d80* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1401b4d80* table, ScatterEntry_1401b4d80* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401b4d80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401b4d80* sentinel;
    bool BSTScatterTableKernel_SetAt_3(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const FixedStr_1401b4d80* value);
};

// src: PC_PDB_2019 0x1401b4d80
bool ScatterTable_1401b4d80::BSTScatterTableKernel_SetAt_3(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const FixedStr_1401b4d80* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401b4d80* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1401b4d80(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401b4d80* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedStringCS_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1401b4d80* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1401b4d80* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401b4d80), entry, sizeof(ScatterEntry_1401b4d80));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14032aba0

// @f4 0x14032ad90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESCondition *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1058
namespace f4m_14032ada0 {
struct FormEntry;
struct FormKeyPolicy;
struct FormInsertPolicy;

struct FormTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FormEntry* chainEnd;
    void* allocator;
    FormEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t formId, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(FormTable* table, FormEntry* entries, uint32_t hash,
                   const uint32_t* formId, const FormKeyPolicy* keyPolicy,
                   const FormInsertPolicy* insertPolicy);
void BSTScatterTableBase_Rehash_2(FormTable* table);

void BSTScatterTableBase_SetAtImpl_2(FormTable* table, const uint32_t* formId,
                   const FormKeyPolicy* keyPolicy, const FormInsertPolicy* insertPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, *formId, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, formId, keyPolicy, insertPolicy))
        BSTScatterTableBase_Rehash_2(table);
}
}   // namespace f4m_14032ada0

// @f4 0x14032ae20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_14032ae30 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_14032ae30

#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"
#include <intrin.h>

// @f4 0x142418e50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_142418e60 {
struct FixedStrW_142418e60 { const void* pData; };
extern "C" {
void BSFixedStringWCS_ctor(FixedStrW_142418e60* dst, const FixedStrW_142418e60* src);
void BSFixedStringWCS_op_assign(FixedStrW_142418e60* dst, const FixedStrW_142418e60* src);
}
struct ScatterEntry_142418e60;
struct ScatterTable_142418e60;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_142418e60* dst, ScatterEntry_142418e60* next, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value);
}
extern ScatterEntry_142418e60* BSTScatterTableKernel_GetNewEntry(ScatterTable_142418e60* table, ScatterEntry_142418e60* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_142418e60 {
    FixedStrW_142418e60 key;
    FixedStrW_142418e60 value;
    ScatterEntry_142418e60* next;

    __forceinline ScatterEntry_142418e60(ScatterEntry_142418e60* nextEntry, const FixedStrW_142418e60& newKey, const FixedStrW_142418e60& newValue) {
        BSFixedStringWCS_ctor(&key, &newKey); BSFixedStringWCS_ctor(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_142418e60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142418e60* sentinel;

    bool SetAt(ScatterEntry_142418e60* entries, uint32_t hash, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value);
};

// src: PC_PDB_2019 0x142418e60
bool ScatterTable_142418e60::SetAt(ScatterEntry_142418e60* entries, uint32_t hash, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142418e60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142418e60(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142418e60* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSFixedStringWCS_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142418e60* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142418e60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142418e60), entry, sizeof(ScatterEntry_142418e60));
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
}   // namespace f4m_142418e60

// @f4 0x142418fc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_142418fd0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_142418fd0

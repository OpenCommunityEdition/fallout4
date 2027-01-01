#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <stdio.h>

// @f4 0x141b30680
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_141b30690 {
struct FixedStr_141b30690 {
    void* pData;
};

extern "C" {
void BSFixedStringCS_ctor(FixedStr_141b30690* dst, const FixedStr_141b30690* src);
}

struct ScatterEntry_141b30690;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141b30690* dst, ScatterEntry_141b30690* next, const FixedStr_141b30690* key, const uint32_t* value);

struct ScatterEntry_141b30690 {
    FixedStr_141b30690 key;
    uint32_t value;
    ScatterEntry_141b30690* next;

    ScatterEntry_141b30690(ScatterEntry_141b30690* nextEntry, const FixedStr_141b30690& newKey, const uint32_t& newValue) {
        BSFixedStringCS_ctor(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_141b30690;
extern ScatterEntry_141b30690* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_141b30690* table, ScatterEntry_141b30690* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141b30690 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141b30690* sentinel;
    bool SetAt(ScatterEntry_141b30690* entries, uint32_t hash, const FixedStr_141b30690* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141b30690
bool ScatterTable_141b30690::SetAt(ScatterEntry_141b30690* entries, uint32_t hash, const FixedStr_141b30690* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141b30690* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141b30690(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141b30690* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141b30690* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141b30690* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141b30690), entry, sizeof(ScatterEntry_141b30690));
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
}   // namespace f4m_141b30690

// @f4 0x141b30880
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_141b30890 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141b30890

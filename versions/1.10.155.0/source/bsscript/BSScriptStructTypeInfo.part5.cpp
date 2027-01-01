#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x14271aca0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_14271acb0 {
struct FixedStr_14271acb0 {
    void* pData;
};

extern "C" {
void BSFixedString_ctor(FixedStr_14271acb0* dst, const FixedStr_14271acb0* src);
}

struct ScatterEntry_14271acb0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14271acb0* dst, ScatterEntry_14271acb0* next, const FixedStr_14271acb0* key, const uint32_t* value);

struct ScatterEntry_14271acb0 {
    FixedStr_14271acb0 key;
    uint32_t value;
    ScatterEntry_14271acb0* next;

    ScatterEntry_14271acb0(ScatterEntry_14271acb0* nextEntry, const FixedStr_14271acb0& newKey, const uint32_t& newValue) {
        BSFixedString_ctor(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14271acb0;
extern ScatterEntry_14271acb0* BSTScatterTableKernel_GetNewEntry(ScatterTable_14271acb0* table, ScatterEntry_14271acb0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14271acb0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14271acb0* sentinel;
    bool SetAt(ScatterEntry_14271acb0* entries, uint32_t hash, const FixedStr_14271acb0* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14271acb0
bool ScatterTable_14271acb0::SetAt(ScatterEntry_14271acb0* entries, uint32_t hash, const FixedStr_14271acb0* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14271acb0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14271acb0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14271acb0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14271acb0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14271acb0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14271acb0), entry, sizeof(ScatterEntry_14271acb0));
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
}   // namespace f4m_14271acb0

// @f4 0x14271ae10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1058
namespace f4m_14271ae20 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_14271ae20

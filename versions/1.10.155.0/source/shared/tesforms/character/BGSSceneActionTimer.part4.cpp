#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <memory>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14059db10
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionTimer const *,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionTimer const *>,BSTScatterTableHeap   bstscattertable.h:438
namespace f4m_14059db20 {
// BSTScatterTable<uint64_t, uint16_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint16_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint16_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint16_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint16_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint16_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14059db20

// @f4 0x14059dc80
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionTimer const *,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionTimer const *>,BSTScatterTableHeapAl   bstscattertable.h:1058
namespace f4m_14059dc90 {
// BSTScatterTableBase<BGSSceneActionTimer const*, unsigned short>::SetAtImpl<NoOpPreviousValueFunctor>  // src: PDB 1.10.155
// Inserts a key into the scatter table, rehashing until the insertion succeeds.

struct SceneActionTimerTable {
    char reserved[0x20];
    void* pTable;  // src: PDB 1.10.155
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* outCrc, uint64_t key, int seed);
extern "C" bool BSTScatterTableKernel_SetAt(SceneActionTimerTable* table, void* pTable,
                              uint32_t crc, const void** aKey, uint16_t* aValue,
                              void* previousValue);
extern "C" void BSTScatterTableBase_Rehash(SceneActionTimerTable* table);

bool BSTScatterTableBase_SetAtImpl(SceneActionTimerTable* table, const void** aKey,
                   uint16_t* aValue, void* previousValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(&crc, (uint64_t)*aKey, 0);
    uint32_t hash = crc;

    bool inserted = BSTScatterTableKernel_SetAt(table, table->pTable, hash, aKey, aValue, previousValue);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash(table);
        inserted = BSTScatterTableKernel_SetAt(table, table->pTable, hash, aKey, aValue, previousValue);
    }
    return inserted;
}
}   // namespace f4m_14059dc90

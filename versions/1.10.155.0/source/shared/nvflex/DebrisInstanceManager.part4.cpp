#include "f4_common.h"
#include <cstdio>
#include <stdio.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x1402645b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:438
namespace f4m_1402645c0 {
struct NiRefObj_1402645c0 {
    virtual ~NiRefObj_1402645c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1402645c0 {
    NiRefObj_1402645c0* ptr;

    __forceinline NiPtr_1402645c0& operator=(const NiPtr_1402645c0& other) {
        NiRefObj_1402645c0* old = ptr;
        NiRefObj_1402645c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1402645c0(const NiPtr_1402645c0& other) : ptr(other.ptr) {
        NiRefObj_1402645c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1402645c0 {
    uint64_t key;
    NiPtr_1402645c0 value;
    ScatterEntry_1402645c0* next;

    ScatterEntry_1402645c0(const uint64_t& newKey, const NiPtr_1402645c0& newValue, ScatterEntry_1402645c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402645c0;
extern ScatterEntry_1402645c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1402645c0* table, ScatterEntry_1402645c0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402645c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402645c0* sentinel;

    bool SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable_1402645c0::SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402645c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402645c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1402645c0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1402645c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402645c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402645c0), entry, sizeof(ScatterEntry_1402645c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402645c0

// @f4 0x140264780
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:1058
namespace f4m_140264790 {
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
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140264790

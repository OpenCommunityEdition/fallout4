#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416abc50
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:438
namespace f4m_1416abc60 {
struct RefObj_1416abc60 {
    virtual ~RefObj_1416abc60();
    volatile long refCount;
};

struct Ptr_1416abc60 {
    RefObj_1416abc60* ptr;

    __forceinline Ptr_1416abc60& operator=(const Ptr_1416abc60& other) {
        RefObj_1416abc60* old = ptr;
        RefObj_1416abc60* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr_1416abc60(const Ptr_1416abc60& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_1416abc60 {
    uint64_t key;
    Ptr_1416abc60 value;
    ScatterEntry_1416abc60* next;
    ScatterEntry_1416abc60(const uint64_t& newKey, const Ptr_1416abc60& newValue, ScatterEntry_1416abc60* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1416abc60;
extern ScatterEntry_1416abc60* BSTScatterTableKernel_GetNewEntry(ScatterTable_1416abc60* table, ScatterEntry_1416abc60* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1416abc60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1416abc60* sentinel;
    bool SetAt(ScatterEntry_1416abc60* entries, uint32_t hash, const uint64_t* key, const Ptr_1416abc60* value);
};

// src: PC_PDB_2019 0x1416abc60
bool ScatterTable_1416abc60::SetAt(ScatterEntry_1416abc60* entries, uint32_t hash, const uint64_t* key, const Ptr_1416abc60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1416abc60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1416abc60(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1416abc60* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1416abc60* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1416abc60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1416abc60(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1416abc60), entry, sizeof(ScatterEntry_1416abc60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1416abc60(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1416abc60

// @f4 0x1416abe20
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:1058
namespace f4m_1416abe30 {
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
}   // namespace f4m_1416abe30

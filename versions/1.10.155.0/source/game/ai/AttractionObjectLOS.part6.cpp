#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140836020
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:438
namespace f4m_140836030 {
struct NiRefObj_140836030 {
    virtual ~NiRefObj_140836030();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140836030 {
    NiRefObj_140836030* ptr;

    __forceinline NiPtr_140836030& operator=(const NiPtr_140836030& other) {
        NiRefObj_140836030* old = ptr;
        NiRefObj_140836030* p = other.ptr;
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

    NiPtr_140836030(const NiPtr_140836030& other) : ptr(other.ptr) {
        NiRefObj_140836030* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140836030 {
    uint64_t key;
    NiPtr_140836030 value;
    ScatterEntry_140836030* next;

    ScatterEntry_140836030(const uint64_t& newKey, const NiPtr_140836030& newValue, ScatterEntry_140836030* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140836030;
extern ScatterEntry_140836030* BSTScatterTableKernel_GetNewEntry(ScatterTable_140836030* table, ScatterEntry_140836030* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140836030 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140836030* sentinel;

    bool SetAt(ScatterEntry_140836030* entries, uint32_t hash, const uint64_t* key, const NiPtr_140836030* value);
};

// src: PC_PDB_2019 0x140836030
bool ScatterTable_140836030::SetAt(ScatterEntry_140836030* entries, uint32_t hash, const uint64_t* key, const NiPtr_140836030* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140836030* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140836030(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140836030* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140836030* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140836030* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140836030(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140836030), entry, sizeof(ScatterEntry_140836030));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140836030(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140836030

// @f4 0x1408361f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatter   bstscattertable.h:1058
namespace f4m_140836200 {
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
}   // namespace f4m_140836200

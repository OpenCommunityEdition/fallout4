#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1407398b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:438
namespace f4m_1407398c0 {
struct NiRefObj_1407398c0 {
    virtual ~NiRefObj_1407398c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1407398c0 {
    NiRefObj_1407398c0* ptr;

    __forceinline NiPtr_1407398c0& operator=(const NiPtr_1407398c0& other) {
        NiRefObj_1407398c0* old = ptr;
        NiRefObj_1407398c0* p = other.ptr;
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

    NiPtr_1407398c0(const NiPtr_1407398c0& other) : ptr(other.ptr) {
        NiRefObj_1407398c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1407398c0 {
    uint64_t key;
    NiPtr_1407398c0 value;
    ScatterEntry_1407398c0* next;

    ScatterEntry_1407398c0(const uint64_t& newKey, const NiPtr_1407398c0& newValue, ScatterEntry_1407398c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1407398c0;
extern ScatterEntry_1407398c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1407398c0* table, ScatterEntry_1407398c0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1407398c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1407398c0* sentinel;

    bool SetAt(ScatterEntry_1407398c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1407398c0* value);
};

// src: PC_PDB_2019 0x1407398c0
bool ScatterTable_1407398c0::SetAt(ScatterEntry_1407398c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1407398c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1407398c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1407398c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1407398c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1407398c0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1407398c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1407398c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1407398c0), entry, sizeof(ScatterEntry_1407398c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1407398c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407398c0

// @f4 0x140739a80
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1058
namespace f4m_140739a90 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140739a90

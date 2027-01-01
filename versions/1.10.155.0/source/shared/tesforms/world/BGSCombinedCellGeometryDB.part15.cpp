#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <atomic>
#include <cstring>
#include <Windows.h>
#include <emmintrin.h>
#include <windows.h>
#include "BSTEventSource.h"
#include <type_traits>

// @f4 0x140361a10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:438
namespace f4m_140361a20 {
struct NiRefObj_140361a20 {
    virtual ~NiRefObj_140361a20();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140361a20 {
    NiRefObj_140361a20* ptr;

    __forceinline NiPtr_140361a20& operator=(const NiPtr_140361a20& other) {
        NiRefObj_140361a20* old = ptr;
        NiRefObj_140361a20* p = other.ptr;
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

    NiPtr_140361a20(const NiPtr_140361a20& other) : ptr(other.ptr) {
        NiRefObj_140361a20* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140361a20 {
    uint32_t key;
    NiPtr_140361a20 value;
    ScatterEntry_140361a20* next;

    ScatterEntry_140361a20(const uint32_t& newKey, const NiPtr_140361a20& newValue, ScatterEntry_140361a20* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140361a20;
extern ScatterEntry_140361a20* BSTScatterTableKernel_GetNewEntry(ScatterTable_140361a20* table, ScatterEntry_140361a20* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140361a20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140361a20* sentinel;

    bool SetAt(ScatterEntry_140361a20* entries, uint32_t hash, const uint32_t* key, const NiPtr_140361a20* value);
};

// src: PC_PDB_2019 0x140361a20
bool ScatterTable_140361a20::SetAt(ScatterEntry_140361a20* entries, uint32_t hash, const uint32_t* key, const NiPtr_140361a20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140361a20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140361a20(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140361a20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140361a20* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140361a20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140361a20(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140361a20), entry, sizeof(ScatterEntry_140361a20));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140361a20(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140361a20

// @f4 0x140361dd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1058
namespace f4m_140361de0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140361de0

// @f4 0x140361e60
// BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1058
namespace f4m_140361e70 {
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
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140361e70

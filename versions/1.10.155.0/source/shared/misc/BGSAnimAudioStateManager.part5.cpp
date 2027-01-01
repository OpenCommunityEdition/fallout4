#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <cstdint>
#include <cstring>

// @f4 0x14016e910
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:438
namespace f4m_14016e920 {
struct FixedStr_14016e920;
extern "C" void BSFixedString_ctor(FixedStr_14016e920* dst, const FixedStr_14016e920* src);

struct FixedStr_14016e920 {
    void* pData;
    __forceinline FixedStr_14016e920(const FixedStr_14016e920& o) { BSFixedString_ctor(this, &o); }
};

struct RefObj_14016e920 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSFixedString_dtor(uint64_t* m);
}

struct SmartPtr_14016e920 {
    RefObj_14016e920* ptr;

    __forceinline SmartPtr_14016e920& operator=(const SmartPtr_14016e920& other) {
        RefObj_14016e920* old = ptr;
        RefObj_14016e920* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSFixedString_dtor(&old->member10);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_14016e920(const SmartPtr_14016e920& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_14016e920;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14016e920* dst, ScatterEntry_14016e920* next, const FixedStr_14016e920* key, const SmartPtr_14016e920* value);

struct ScatterEntry_14016e920 {
    FixedStr_14016e920 key;
    SmartPtr_14016e920 value;
    ScatterEntry_14016e920* next;

    __forceinline ScatterEntry_14016e920(ScatterEntry_14016e920* nextEntry, const FixedStr_14016e920& newKey, const SmartPtr_14016e920& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14016e920;
extern ScatterEntry_14016e920* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_14016e920* table, ScatterEntry_14016e920* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14016e920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14016e920* sentinel;
    bool SetAt(ScatterEntry_14016e920* entries, uint32_t hash, const FixedStr_14016e920* key, const SmartPtr_14016e920* value);
};

// src: PC_PDB_2019 0x14016e920
bool ScatterTable_14016e920::SetAt(ScatterEntry_14016e920* entries, uint32_t hash, const FixedStr_14016e920* key, const SmartPtr_14016e920* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14016e920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14016e920(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14016e920* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14016e920* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14016e920* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14016e920), entry, sizeof(ScatterEntry_14016e920));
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
}   // namespace f4m_14016e920

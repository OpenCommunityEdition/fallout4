#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>

// @f4 0x1413569d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:438
namespace f4m_1413569e0 {
struct RefObj_1413569e0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_dtor(uint64_t* m);
}

struct SmartPtr_1413569e0 {
    RefObj_1413569e0* ptr;

    __forceinline SmartPtr_1413569e0& operator=(const SmartPtr_1413569e0& other) {
        RefObj_1413569e0* old = ptr;
        RefObj_1413569e0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArray_dtor(&old->member08);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1413569e0(const SmartPtr_1413569e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1413569e0 {
    uint32_t key;
    SmartPtr_1413569e0 value;
    ScatterEntry_1413569e0* next;

    ScatterEntry_1413569e0(const uint32_t& newKey, const SmartPtr_1413569e0& newValue, ScatterEntry_1413569e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1413569e0;
extern ScatterEntry_1413569e0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1413569e0* table, ScatterEntry_1413569e0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1413569e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1413569e0* sentinel;

    bool SetAt(ScatterEntry_1413569e0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1413569e0* value);
};

// src: PC_PDB_2019 0x1413569e0
bool ScatterTable_1413569e0::SetAt(ScatterEntry_1413569e0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1413569e0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1413569e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1413569e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1413569e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1413569e0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1413569e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1413569e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1413569e0), entry, sizeof(ScatterEntry_1413569e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1413569e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1413569e0

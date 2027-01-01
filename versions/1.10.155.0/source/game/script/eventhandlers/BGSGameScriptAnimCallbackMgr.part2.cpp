#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>
#include "BSFixedString.h"
#include <string.h>
#include <stddef.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"

// @f4 0x1412ceb10
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:438
namespace f4m_1412ceb20 {
struct RefObj_1412ceb20 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void Internal_AnimationEventCallback_dtor(RefObj_1412ceb20* obj);
}

struct SmartPtr_1412ceb20 {
    RefObj_1412ceb20* ptr;

    __forceinline SmartPtr_1412ceb20& operator=(const SmartPtr_1412ceb20& other) {
        RefObj_1412ceb20* old = ptr;
        RefObj_1412ceb20* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                Internal_AnimationEventCallback_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412ceb20(const SmartPtr_1412ceb20& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412ceb20 {
    uint64_t key;
    SmartPtr_1412ceb20 value;
    ScatterEntry_1412ceb20* next;

    ScatterEntry_1412ceb20(const uint64_t& newKey, const SmartPtr_1412ceb20& newValue, ScatterEntry_1412ceb20* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412ceb20;
extern ScatterEntry_1412ceb20* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1412ceb20* table, ScatterEntry_1412ceb20* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1412ceb20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412ceb20* sentinel;

    bool SetAt(ScatterEntry_1412ceb20* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412ceb20* value);
};

// src: PC_PDB_2019 0x1412ceb20
bool ScatterTable_1412ceb20::SetAt(ScatterEntry_1412ceb20* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412ceb20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412ceb20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412ceb20(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412ceb20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1412ceb20* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1412ceb20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412ceb20(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412ceb20), entry, sizeof(ScatterEntry_1412ceb20));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412ceb20(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ceb20

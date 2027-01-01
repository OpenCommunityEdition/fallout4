#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSExtraData.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <pshpack1.h>
#include <poppack.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include <ctype.h>
#include "NiObject.h"
#include <cstdint>
#include <Windows.h>
#include <type_traits>
#include <float.h>

// @f4 0x1400d01f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:438
namespace f4m_1400d01f0 {
struct FixedStr_1400d01f0;
extern "C" void BSFixedString_ctor_3(FixedStr_1400d01f0* dst, const FixedStr_1400d01f0* src);

struct FixedStr_1400d01f0 {
    void* pData;
    __forceinline FixedStr_1400d01f0(const FixedStr_1400d01f0& o) { BSFixedString_ctor_3(this, &o); }
};

struct RefObj_1400d01f0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSFixedString_dtor(uint64_t* m);
}

struct SmartPtr_1400d01f0 {
    RefObj_1400d01f0* ptr;

    __forceinline SmartPtr_1400d01f0& operator=(const SmartPtr_1400d01f0& other) {
        RefObj_1400d01f0* old = ptr;
        RefObj_1400d01f0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSFixedString_dtor(&old->member08);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_1400d01f0(const SmartPtr_1400d01f0& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_1400d01f0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1400d01f0* dst, ScatterEntry_1400d01f0* next, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value);

struct ScatterEntry_1400d01f0 {
    FixedStr_1400d01f0 key;
    SmartPtr_1400d01f0 value;
    ScatterEntry_1400d01f0* next;

    __forceinline ScatterEntry_1400d01f0(ScatterEntry_1400d01f0* nextEntry, const FixedStr_1400d01f0& newKey, const SmartPtr_1400d01f0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1400d01f0;
extern ScatterEntry_1400d01f0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1400d01f0* table, ScatterEntry_1400d01f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1400d01f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400d01f0* sentinel;
    bool SetAt(ScatterEntry_1400d01f0* entries, uint32_t hash, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value);
};

// src: PC_PDB_2019 0x1400d01f0
bool ScatterTable_1400d01f0::SetAt(ScatterEntry_1400d01f0* entries, uint32_t hash, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1400d01f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1400d01f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1400d01f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1400d01f0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1400d01f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1400d01f0), entry, sizeof(ScatterEntry_1400d01f0));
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
}   // namespace f4m_1400d01f0

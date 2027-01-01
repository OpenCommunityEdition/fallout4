#include "f4_common.h"
#include <cstdint>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include <string.h>
#include <atomic>
#include <stddef.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include <windows.h>

// @f4 0x141d6a410
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSFlattenedBoneRef,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,BSTStaticHashMapBase<NiPoi   bstscattertable.h:438
namespace f4m_141d6a420 {
struct NiObj_141d6a420 {
    virtual ~NiObj_141d6a420();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_141d6a420 {
    NiObj_141d6a420* ptr;

    __forceinline NiPtr_141d6a420(const NiPtr_141d6a420& o) : ptr(o.ptr) {
        NiObj_141d6a420* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }

    __forceinline NiPtr_141d6a420& operator=(const NiPtr_141d6a420& o) {
        NiObj_141d6a420* old = ptr;
        NiObj_141d6a420* p = o.ptr;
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
};

struct BoneRef_141d6a420 {
    NiPtr_141d6a420 obj;
    uint32_t idx;

    __forceinline BoneRef_141d6a420(const BoneRef_141d6a420& o) : obj(o.obj), idx(o.idx) {}
    __forceinline BoneRef_141d6a420& operator=(const BoneRef_141d6a420& o) {
        obj = o.obj;
        idx = o.idx;
        return *this;
    }
};

struct ScatterEntry_141d6a420;
struct ScatterTable_141d6a420;

extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141d6a420* dst, ScatterEntry_141d6a420* next, const NiPtr_141d6a420* key, const BoneRef_141d6a420* value);
extern ScatterEntry_141d6a420* BSTScatterTableKernel_GetNewEntry(ScatterTable_141d6a420* table, ScatterEntry_141d6a420* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_141d6a420 {
    NiPtr_141d6a420 key;
    BoneRef_141d6a420 value;
    ScatterEntry_141d6a420* next;

    __forceinline ScatterEntry_141d6a420(ScatterEntry_141d6a420* nextEntry, const NiPtr_141d6a420& newKey, const BoneRef_141d6a420& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141d6a420 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d6a420* sentinel;

    bool SetAt(ScatterEntry_141d6a420* entries, uint32_t hash, const NiPtr_141d6a420* key, const BoneRef_141d6a420* value);
};

// src: PC_PDB_2019 0x141d6a420
bool ScatterTable_141d6a420::SetAt(ScatterEntry_141d6a420* entries, uint32_t hash, const NiPtr_141d6a420* key, const BoneRef_141d6a420* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141d6a420* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d6a420(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141d6a420* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141d6a420* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_141d6a420* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d6a420), entry, sizeof(ScatterEntry_141d6a420));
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
}   // namespace f4m_141d6a420

#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <ctype.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <emmintrin.h>
#include <cstdint>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <functional>
#include <memory>
#include <stdio.h>
#include <stdarg.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140122bf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:438
namespace f4m_140122c00 {
struct FixedStr_140122c00 {
    const void* pData;
};

struct StreamObj_140122c00 {
    virtual ~StreamObj_140122c00();
    uint32_t totalSize;
    volatile long refFlags;
};

struct StreamPtr_140122c00 {
    StreamObj_140122c00* ptr;

    __forceinline void Assign(const StreamPtr_140122c00& o) {
        StreamObj_140122c00* old = ptr;
        StreamObj_140122c00* np = o.ptr;
        if (np != old) {
            if (np) {
                long cur = np->refFlags;
                long prev;
                do {
                    prev = cur;
                    cur = _InterlockedCompareExchange(&np->refFlags, cur + 0x1000, cur);
                } while (cur != prev);
            }
            ptr = np;
            if (old) {
                long cur = old->refFlags;
                long prev;
                long nextVal;
                do {
                    prev = cur;
                    nextVal = cur - 0x1000;
                    cur = _InterlockedCompareExchange(&old->refFlags, nextVal, cur);
                } while (cur != prev);
                if ((nextVal & 0xFFFFF000) == 0) {
                    delete old;
                }
            }
        }
    }
};

struct ScatterEntry_140122c00;
struct ScatterTable_140122c00;

extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_140122c00* dst, ScatterEntry_140122c00* next, const FixedStr_140122c00* key, const StreamPtr_140122c00* value);
extern ScatterEntry_140122c00* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_140122c00* table, ScatterEntry_140122c00* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_140122c00 {
    FixedStr_140122c00 key;
    StreamPtr_140122c00 value;
    ScatterEntry_140122c00* next;
};

struct ScatterTable_140122c00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140122c00* sentinel;

    bool SetAt(ScatterEntry_140122c00* entries, uint32_t hash, const FixedStr_140122c00* key, const StreamPtr_140122c00* value);
};

// src: PC_PDB_2019 0x140122c00
bool ScatterTable_140122c00::SetAt(ScatterEntry_140122c00* entries, uint32_t hash, const FixedStr_140122c00* key, const StreamPtr_140122c00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140122c00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140122c00* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140122c00* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140122c00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140122c00), entry, sizeof(ScatterEntry_140122c00));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140122c00

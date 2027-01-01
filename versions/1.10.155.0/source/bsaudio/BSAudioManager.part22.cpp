#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <windows.h>
#include "Setting.h"
#include <string.h>

// @f4 0x141adaa90
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:438
namespace f4m_141adaaa0 {
struct Vec3_141adaaa0 {
    float x;
    float y;
    float z;
    Vec3_141adaaa0(const Vec3_141adaaa0& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3_141adaaa0& operator=(const Vec3_141adaaa0& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct ScatterEntry_141adaaa0 {
    const void* key;
    Vec3_141adaaa0 value;
    uint32_t unk14;
    ScatterEntry_141adaaa0* next;

    ScatterEntry_141adaaa0(const void* newKey, const Vec3_141adaaa0& newVal, ScatterEntry_141adaaa0* nextEntry)
        : key(newKey), value(newVal), next(nextEntry) {}
};

struct ScatterTable_141adaaa0;
extern "C" ScatterEntry_141adaaa0* BSTScatterTableKernel_GetNewEntry(ScatterTable_141adaaa0* table, ScatterEntry_141adaaa0* entries);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141adaaa0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141adaaa0* sentinel;

    bool SetAt(ScatterEntry_141adaaa0* entries, uint32_t hash, const void* const* key, const Vec3_141adaaa0* val);
};

// src: PC_PDB_2019 0x141adaaa0
bool ScatterTable_141adaaa0::SetAt(ScatterEntry_141adaaa0* entries, uint32_t hash, const void* const* key, const Vec3_141adaaa0* val) {
    bool result = false;
    if (entries) {
        ScatterEntry_141adaaa0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141adaaa0(*key, *val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141adaaa0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *val;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141adaaa0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, reinterpret_cast<uint64_t>(entry->key), 0);
                    ScatterEntry_141adaaa0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141adaaa0(*key, *val, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141adaaa0), entry, sizeof(ScatterEntry_141adaaa0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141adaaa0(*key, *val, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141adaaa0

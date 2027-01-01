#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include <math.h>
#include <string.h>
#include <new>

// @f4 0x140ccc2c0
// BSTScatterTableKernel<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTabl   bstscattertable.h:438
namespace f4m_140ccc2d0 {
struct ScatterEntry_140ccc2d0 {
    float key;
    uint32_t val;
    ScatterEntry_140ccc2d0* next;
    __forceinline ScatterEntry_140ccc2d0(float k, const uint32_t& v, ScatterEntry_140ccc2d0* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry_140ccc2d0* BSTScatterTableKernel_GetNewEntry(void* table, ScatterEntry_140ccc2d0* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t keyBits, uint32_t seed);
}

struct ScatterTable_140ccc2d0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_140ccc2d0* sentinel;

    // Inserts or updates a float-keyed entry in the scatter table, resolving bucket collisions.
    // src: PC_PDB_2019 0x140ccc2d0
    bool SetAt(ScatterEntry_140ccc2d0* entries, uint32_t hash, const float& key, const uint32_t& val, void* functor);
};

bool ScatterTable_140ccc2d0::SetAt(ScatterEntry_140ccc2d0* entries, uint32_t hash, const float& key, const uint32_t& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_140ccc2d0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_140ccc2d0(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_140ccc2d0* cur = slot;
            float k = key;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_140ccc2d0* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, *reinterpret_cast<const uint32_t*>(&slot->key), 0);
                    ScatterEntry_140ccc2d0* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_140ccc2d0(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_140ccc2d0* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_140ccc2d0), slot, sizeof(ScatterEntry_140ccc2d0));
                        prev->next = spare;
                        new (slot) ScatterEntry_140ccc2d0(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140ccc2d0

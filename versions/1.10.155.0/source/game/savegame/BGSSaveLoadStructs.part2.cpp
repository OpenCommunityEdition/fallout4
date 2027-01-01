#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140d02e50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:438
namespace f4m_140d02e60 {
typedef uint32_t ScatterKey_140d02e60;

struct ScatterSubVal_140d02e60 {
    uint64_t ptr;
    ScatterSubVal_140d02e60() : ptr(0) {}
};

struct ScatterVal_140d02e60 {
    uint32_t flags;
    ScatterSubVal_140d02e60 data;
    ScatterVal_140d02e60() : flags(0), data() {}
    ScatterVal_140d02e60(const ScatterVal_140d02e60& other) : flags(other.flags), data() { data = other.data; }
};

struct ScatterEntry_140d02e60 {
    ScatterKey_140d02e60 key;
    uint32_t pad04;
    ScatterVal_140d02e60 val;
    ScatterEntry_140d02e60* next;
    ScatterEntry_140d02e60(ScatterKey_140d02e60 k, const ScatterVal_140d02e60& v, ScatterEntry_140d02e60* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry_140d02e60* BSTScatterTableKernel_GetNewEntry(void* table, ScatterEntry_140d02e60* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, ScatterKey_140d02e60 key, uint32_t seed);
}

struct ScatterTable_140d02e60 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_140d02e60* sentinel;

    bool SetAt(ScatterEntry_140d02e60* entries, uint32_t hash, const ScatterKey_140d02e60& key, const ScatterVal_140d02e60& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x140d02e60
bool ScatterTable_140d02e60::SetAt(ScatterEntry_140d02e60* entries, uint32_t hash, const ScatterKey_140d02e60& key, const ScatterVal_140d02e60& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_140d02e60* slot = &entries[(capacity - 1) & hash];
        ScatterKey_140d02e60 k = key;
        if (!slot->next) {
            new (slot) ScatterEntry_140d02e60(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_140d02e60* cur = slot;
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
                ScatterEntry_140d02e60* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
                    ScatterEntry_140d02e60* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_140d02e60(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_140d02e60* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_140d02e60), slot, sizeof(ScatterEntry_140d02e60));
                        prev->next = spare;
                        new (slot) ScatterEntry_140d02e60(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140d02e60

// @f4 0x140d03000
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:438
namespace f4m_140d03010 {
struct ValT_140d03010 { uint64_t a, b, c;  };

struct ScatterEntry_140d03010 {
    uint64_t key;
    ValT_140d03010 value;
    ScatterEntry_140d03010* next;
    ScatterEntry_140d03010(const uint64_t& newKey, const ValT_140d03010& newValue, ScatterEntry_140d03010* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140d03010;
extern ScatterEntry_140d03010* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140d03010* table, ScatterEntry_140d03010* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140d03010 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d03010* sentinel;
    bool SetAt(ScatterEntry_140d03010* entries, uint32_t hash, const uint64_t* key, const ValT_140d03010* value);
};

// src: PC_PDB_2019 0x140d03010
bool ScatterTable_140d03010::SetAt(ScatterEntry_140d03010* entries, uint32_t hash, const uint64_t* key, const ValT_140d03010* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d03010* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140d03010(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140d03010* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140d03010* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140d03010* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140d03010(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140d03010), entry, sizeof(ScatterEntry_140d03010));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140d03010(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d03010

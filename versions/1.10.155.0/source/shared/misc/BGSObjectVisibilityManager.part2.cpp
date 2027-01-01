#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1401b9bb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:438
namespace f4m_1401b9bc0 {
struct Val24_1401b9bc0 {
    uint32_t v0, v1, v2, v3, v4, v5;
    __forceinline Val24_1401b9bc0(const Val24_1401b9bc0& o)
        : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3), v4(o.v4), v5(o.v5) {}
};

struct Pair_1401b9bc0 {
    uint32_t first;
    Val24_1401b9bc0 second;
    __forceinline Pair_1401b9bc0(uint32_t k, const Val24_1401b9bc0& v) : first(k), second(v) {}
};

struct ScatterEntry_1401b9bc0 {
    Pair_1401b9bc0 value;
    uint32_t pad1c;
    ScatterEntry_1401b9bc0* next;
    __forceinline ScatterEntry_1401b9bc0(uint32_t k, const Val24_1401b9bc0& v, ScatterEntry_1401b9bc0* n)
        : value(k, v), next(n) {}
};

extern "C" {
    ScatterEntry_1401b9bc0* BSTScatterTableKernel_GetNewEntry(void* table, ScatterEntry_1401b9bc0* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1401b9bc0* dst, ScatterEntry_1401b9bc0* next, const uint32_t* key, const Val24_1401b9bc0* val);
}

struct ScatterTable_1401b9bc0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1401b9bc0* sentinel;

    // Inserts or updates a uint32-keyed 24-byte value entry in the scatter table.
    // src: PC_PDB_2019 0x1401b9bc0
    bool SetAt(ScatterEntry_1401b9bc0* entries, uint32_t hash, const uint32_t& key, const Val24_1401b9bc0& val, void* functor);
};

bool ScatterTable_1401b9bc0::SetAt(ScatterEntry_1401b9bc0* entries, uint32_t hash, const uint32_t& key, const Val24_1401b9bc0& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_1401b9bc0* slot = &entries[(capacity - 1) & hash];
        uint32_t k = key;
        if (!slot->next) {
            new (slot) ScatterEntry_1401b9bc0(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_1401b9bc0* cur = slot;
            bool found = false;
            do {
                if (cur->value.first == k) {
                    cur->value.second = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_1401b9bc0* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->value.first, 0);
                    ScatterEntry_1401b9bc0* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry_1401b9bc0* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_1401b9bc0), slot, sizeof(ScatterEntry_1401b9bc0));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry(slot, sentinel, &key, &val);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1401b9bc0

// @f4 0x1401b9d50
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:438
namespace f4m_1401b9d60 {
typedef uint32_t ScatterKey_1401b9d60;

struct ScatterVal_1401b9d60 {
    uint8_t raw[0x70];
    void operator=(const ScatterVal_1401b9d60& o);
};

struct ScatterEntry_1401b9d60 {
    ScatterKey_1401b9d60 key;
    uint8_t pad04[0x0c];
    ScatterVal_1401b9d60 val;
    ScatterEntry_1401b9d60* next;
    uint64_t pad88;
    ScatterEntry_1401b9d60(const ScatterKey_1401b9d60& k, const ScatterVal_1401b9d60& v, ScatterEntry_1401b9d60* n);
};

extern "C" {
    ScatterEntry_1401b9d60* BSTScatterTableKernel_GetNewEntry_2(void* table, ScatterEntry_1401b9d60* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, ScatterKey_1401b9d60 key, uint32_t seed);
    void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_1401b9d60* dst, ScatterEntry_1401b9d60* next, const ScatterKey_1401b9d60* k, const ScatterVal_1401b9d60* v);
    void BSTTuple_op_assign(ScatterVal_1401b9d60* dst, const ScatterVal_1401b9d60* src);
}

inline ScatterEntry_1401b9d60::ScatterEntry_1401b9d60(const ScatterKey_1401b9d60& k, const ScatterVal_1401b9d60& v, ScatterEntry_1401b9d60* n) {
    BSTScatterTableKernel_ConstructEntry_2(this, n, &k, &v);
}

inline void ScatterVal_1401b9d60::operator=(const ScatterVal_1401b9d60& o) {
    BSTTuple_op_assign(this, &o);
}

struct ScatterTable_1401b9d60 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1401b9d60* sentinel;

    bool SetAt(ScatterEntry_1401b9d60* entries, uint32_t hash, const ScatterKey_1401b9d60& key, const ScatterVal_1401b9d60& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x1401b9d60
bool ScatterTable_1401b9d60::SetAt(ScatterEntry_1401b9d60* entries, uint32_t hash, const ScatterKey_1401b9d60& key, const ScatterVal_1401b9d60& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_1401b9d60* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_1401b9d60(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_1401b9d60* cur = slot;
            bool found = false;
            do {
                if (cur->key == key) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_1401b9d60* spare = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
                    ScatterEntry_1401b9d60* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_1401b9d60(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_1401b9d60* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_1401b9d60), slot, sizeof(ScatterEntry_1401b9d60));
                        prev->next = spare;
                        new (slot) ScatterEntry_1401b9d60(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1401b9d60

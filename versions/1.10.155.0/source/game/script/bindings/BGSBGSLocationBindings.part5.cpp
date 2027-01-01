#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include <utility>
#include <new>
#include <cstdint>

// @f4 0x1413adf70
// BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSLocation *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocati   bstscattertable.h:1133
namespace f4m_1413adf80 {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1413adf80

// @f4 0x1413aedb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSLocation *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocati   bstscattertable.h:1077
namespace f4m_1413aedc0 {
struct HashMap_1413aedc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1413aedc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1413aedc0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1413aedc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1413aedc0

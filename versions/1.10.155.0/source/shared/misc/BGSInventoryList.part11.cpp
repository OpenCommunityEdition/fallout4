#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1401aff40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:342
namespace f4m_1401aff50 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1401aff50

// @f4 0x1401b0a20
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:301
namespace f4m_1401b0a30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401b0a30

// @f4 0x1401b0f30
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BGSMessage *>::QKey   bstscattertable.h:1615
namespace f4m_1401b0f40 {
// Returns the object it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1401b0f40

// @f4 0x1401b0f40
// BSTScatterTableEntry<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1401b0f50 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1401b0f50

// @f4 0x1401b0f60
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BGSMessage *>::QValue   bstscattertable.h:1616
namespace f4m_1401b0f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401b0f70

// @f4 0x1401b0f70
// BSTScatterTableEntry<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1401b0f80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401b0f80

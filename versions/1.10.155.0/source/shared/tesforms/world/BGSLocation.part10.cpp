#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include <atomic>
#include <new>
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x140389e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1133
namespace f4m_140389e80 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140389e80

// @f4 0x140389f00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation::EnableParentData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1133
namespace f4m_140389f10 {
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation::EnableParentData, ...>, 8>::GetAtImpl  // src: PDB 1.10.155

struct ParentHandle {
  uint32_t iBits;
};

struct EnableParentData {
  ParentHandle hParent;
  bool bInverse;
};

struct ScatterEntry {
  uint32_t Key;              // 0x00
  EnableParentData Value;    // 0x04
  ScatterEntry* pNext;       // 0x10
};

struct ScatterTable {
  char gap0;                 // 0x00
  uint32_t uiSize;           // 0x04
  uint32_t uiFree;           // 0x08
  uint32_t uiLastFree;       // 0x0c
  ScatterEntry* pTerminator; // 0x10
  char gap18;                // 0x18
  ScatterEntry* pTable;      // 0x20
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_3(ScatterTable* table, const uint32_t* aKey, EnableParentData* aValue)
{
  uint32_t hash;
  BSCRC32_GenerateCRC(&hash, *aKey, 0);

  ScatterEntry* pTable = table->pTable;
  const ScatterEntry* found = nullptr;
  if (pTable != nullptr)
  {
    const ScatterEntry* entry = &pTable[hash & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
    checkEntry:
      if (entry->Key == *aKey)
        goto foundEntry;
      entry = entry->pNext;
      if (entry == nullptr)
        goto done;
      if (entry != table->pTerminator)
        goto checkEntry;
      goto done;
    foundEntry:
      found = entry;
    }
  }
done:
  const bool result = found != nullptr;
  if (result)
  {
    aValue->hParent.iBits = found->Value.hParent.iBits;
    aValue->bInverse = found->Value.bInverse;
  }
  return result;
}
}   // namespace f4m_140389f10

// @f4 0x140389fa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SpecialRefMetaData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_140389fb0 {
extern void BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t seed);

struct LookupNode {
    uint32_t id;
    uint32_t value1;
    uint32_t value2;
    uint32_t pad0c;
    LookupNode* next;
};

struct LookupKey {
    uint32_t id;
};

struct LookupResult {
    uint32_t value1;
    uint32_t value2;
};

struct LookupTable {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    LookupNode* end;
    uint64_t unk18;
    LookupNode* nodes;
};

bool BSTScatterTableBase_GetAtImpl(LookupTable* table, const LookupKey* key, LookupResult* result) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key->id, 0);

    LookupNode* found = nullptr;
    LookupNode* nodes = table->nodes;
    if (nodes != nullptr) {
        uint32_t index = (table->count - 1) & hash;
        LookupNode* node = &nodes[index];
        if (node != nullptr && node->next != nullptr) {
            for (;;) {
                if (node->id == key->id) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
                if (node != table->end) {
                    continue;
                }
                break;
            }
        }
    }

    bool bFound = (found != nullptr);
    if (bFound) {
        result->value1 = found->value1;
        result->value2 = found->value2;
    }
    return bFound;
}
}   // namespace f4m_140389fb0

// @f4 0x14038a040
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1133
namespace f4m_14038a050 {
struct HashEntry {
    int key;
    uint8_t value;
    uint8_t unk_05[3];
    HashEntry* next;
};

struct HashTable {
    uint8_t unk_00[4];
    uint32_t bucketCount;
    uint8_t unk_08[8];
    HashEntry* end;
    uint8_t unk_18[8];
    HashEntry* buckets;
};

void BSCRC32_GenerateCRC(uint32_t* hash, int key, int seed);

// BSTScatterTableBase_GetAtImpl_4: finds the entry for a key in the bucket table and copies its byte value out.
bool BSTScatterTableBase_GetAtImpl_4(HashTable* table, const int* keyRef, uint8_t* valueOut)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyRef, 0);
    HashEntry* match = 0;
    if (table->buckets) {
        HashEntry* node = table->buckets + ((table->bucketCount - 1) & hash);
        if (node && node->next) {
            int key = *keyRef;
            do {
                if (node->key == key) {
                    match = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool found = match != 0;
    if (found) {
        *valueOut = match->value;
    }
    return found;
}
}   // namespace f4m_14038a050

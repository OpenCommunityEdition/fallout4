#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1424e7790
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1133
namespace f4m_1424e77a0 {
struct TableBucket_1424e77a0
{
    uint8_t key;                        
    uint64_t unk08;                     
    TableBucket_1424e77a0* next;        
};

struct HashTable_1424e77a0
{
    uint32_t unk00;                     
    uint32_t mask;                      
    uint64_t unk08;                     
    TableBucket_1424e77a0* end;         
    uint64_t unk18;                     
    uint8_t unk20[0x5f8];               
    TableBucket_1424e77a0* buckets;     
};

void BSCRC32_GenerateCRC(uint32_t* hash, const uint8_t* key, uint32_t seed, uint32_t flags);
void BSFixedString_op_assign(void* out, const void* value);

bool BSTScatterTableBase_GetAtImpl(HashTable_1424e77a0* table, const uint8_t* key, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 1, 0);

    TableBucket_1424e77a0* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket_1424e77a0* bucket = &table->buckets[hash & (table->mask - 1)];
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
        BSFixedString_op_assign(out, &found->unk08);
    return any;
}
}   // namespace f4m_1424e77a0

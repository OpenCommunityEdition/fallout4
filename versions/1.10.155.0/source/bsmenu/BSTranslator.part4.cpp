#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"
#include <intrin.h>

// @f4 0x142419200
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_142419210 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedStringWCS_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedStringWCS_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_142419210

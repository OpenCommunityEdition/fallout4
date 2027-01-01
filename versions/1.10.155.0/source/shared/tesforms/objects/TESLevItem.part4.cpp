#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14031dad0
// BSTScatterTableBase<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_14031dae0 {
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
void BSFixedStringCS_op_assign(void* destination, void* source);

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
        BSFixedStringCS_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_14031dae0

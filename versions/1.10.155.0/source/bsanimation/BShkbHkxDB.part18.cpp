#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <new>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1414a8510
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,hkbStateMachine *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:962
namespace f4m_1414a8520 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// One 24-byte slot of the table: key, value, then the chain link (null while free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;  // 0x08
    MapEntry* next;  // 0x10
};

// Scatter table on the game heap (BSTHashMap layout).
struct HeapHashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
    void* sentinel;      // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_KillTable(void (*destroy)(uint64_t* key, uint64_t* value), bool releaseStorage);
};


// Destroys every used slot with the given routine and empties the table, freeing the slot storage when asked to.
void HeapHashMap::BSTScatterTableBase_KillTable(void (*destroy)(uint64_t* key, uint64_t* value), bool releaseStorage)
{
    if (entries)
    {
        MapEntry* entry = entries;
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                destroy(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
        {
            GameHeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1414a8520

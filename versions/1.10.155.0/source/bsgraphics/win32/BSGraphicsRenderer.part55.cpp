#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141d1cff0
// BSTLocklessQueue::PtrMultiProdCons<ID3D11Query,256,0>::PtrMultiProdCons<ID3D11Query,256,0>   bstlocklessqueue.h:193
namespace f4m_141d1d000 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_141d1d000

// @f4 0x141d1daf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1024
namespace f4m_141d1db00 {
struct MemoryManager;
struct EntryValue;

struct HashEntry
{
    uintptr_t key;
    EntryValue* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* end;
    void* allocator;
    HashEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(uintptr_t& key, EntryValue*& value);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* allocation, bool aligned);

inline void FreeEntries(HashEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_dtor(HashTable* table)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
                entry->next = nullptr;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = nullptr;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
    }
    table->freeCursor = 0;
}
}   // namespace f4m_141d1db00

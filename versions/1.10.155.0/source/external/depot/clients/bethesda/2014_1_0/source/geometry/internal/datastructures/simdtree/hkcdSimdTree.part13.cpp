#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1418454b0
// hkArrayBase<hkcdDynamicSimdTree::Location>::_reserve   hkarray.inl:76
namespace f4m_1418454c0 {
struct HashSlot_14184a9c0;
struct HashTable_14184a9c0;

struct HashSlot_1418454c0
{
    uint32_t value;
};

struct HashTable_1418454c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_14184a9c0*,void*,HashTable_14184a9c0*,int,int);

HashSlot_1418454c0* hkArrayBase_reserve(HashTable_1418454c0* table, HashSlot_1418454c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14184a9c0*)slot, key, (HashTable_14184a9c0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418454c0

// @f4 0x14184a950
// hkArray<hkcdDynamicSimdTree::Location,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14184a960 {
struct HashSlot_14184a9c0;
struct HashTable_14184a9c0;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_14184a9c0*,void*,HashTable_14184a9c0*,int,int);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14184a9c0*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_14184a9c0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14184a960

// @f4 0x14184a9b0
// hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14184a9c0 {
struct HashSlot_14184a9c0
{
    uint32_t value;
};

struct HashTable_14184a9c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(HashSlot_14184a9c0* slot, void* key, HashTable_14184a9c0* table, int capacity, int mode);

HashSlot_14184a9c0* hkArray_reserve_2(HashTable_14184a9c0* table, HashSlot_14184a9c0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14184a9c0

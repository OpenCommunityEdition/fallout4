#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417c37b0
// hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_reserveExactly   hkarray.inl:65
namespace f4m_1417c37c0 {
struct HashSlot_1417c37c0
{
    uint32_t value;
};

struct HashTable_1417c37c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1417c37c0* slot, void* key, HashTable_1417c37c0* table, int capacity, int mode);

HashSlot_1417c37c0* hkArrayBase_reserveExactly(HashTable_1417c37c0* table, HashSlot_1417c37c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417c37c0

// @f4 0x1417c3880
// hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1417c3890 {
struct HashSlot_1417c37c0;
struct HashTable_1417c37c0;

extern uint8_t hkContainerHeapAllocator_s_alloc;

struct SourceObject_1417c3890 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    int length;      
};
void hkArrayUtil_reserve(HashSlot_1417c37c0*,void*,HashTable_1417c37c0*,int,int);

int* hkArray_reserveExactly(SourceObject_1417c3890* source, int* out, int limit)
{
    int length = source->length & 0x3fffffff;
    if (length < limit) {
        hkArrayUtil_reserve((HashSlot_1417c37c0*)out, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable_1417c37c0*)source, limit, 0x18);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_1417c3890

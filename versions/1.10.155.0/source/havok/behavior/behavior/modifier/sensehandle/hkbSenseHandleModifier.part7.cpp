#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141ef5830
// hkArrayBase<hkbSenseHandleModifier::Range>::_reserve   hkarray.inl:76
namespace f4m_141ef5840 {
struct HashSlot_141ef5840
{
    uint32_t value;
};

struct HashTable_141ef5840
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ef5840* slot, void* key, HashTable_141ef5840* table, int capacity, int mode);

HashSlot_141ef5840* hkArrayBase_reserve(HashTable_141ef5840* table, HashSlot_141ef5840* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ef5840

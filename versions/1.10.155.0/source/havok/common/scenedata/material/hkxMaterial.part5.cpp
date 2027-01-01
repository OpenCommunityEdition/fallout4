#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ab6820
// hkArrayBase<hkxMaterial::Property>::_reserve   hkarray.inl:76
namespace f4m_141ab6830 {
struct HashSlot_141ab6830
{
    uint32_t value;
};

struct HashTable_141ab6830
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ab6830* slot, void* key, HashTable_141ab6830* table, int capacity, int mode);

HashSlot_141ab6830* hkArrayBase_reserve(HashTable_141ab6830* table, HashSlot_141ab6830* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ab6830

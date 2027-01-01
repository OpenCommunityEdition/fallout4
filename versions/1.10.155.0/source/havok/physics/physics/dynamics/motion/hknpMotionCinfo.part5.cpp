#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141723900
// hkArrayBase<hkMassElement>::_reserve   hkarray.inl:76
namespace f4m_141723910 {
struct HashSlot_141723910
{
    uint32_t value;
};

struct HashTable_141723910
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141723910* slot, void* key, HashTable_141723910* table, int capacity, int mode);

HashSlot_141723910* hkArrayBase_reserve(HashTable_141723910* table, HashSlot_141723910* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x90);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141723910

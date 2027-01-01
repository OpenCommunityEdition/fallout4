#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x1419bbf00
// hkArrayBase<hkbGenerator *>::_reserve   hkarray.inl:76
namespace f4m_1419bbf10 {
struct HashSlot_1419b2cd0;
struct HashTable_1419b2cd0;

struct HashSlot_1419bbf10
{
    uint32_t value;
};

struct HashTable_1419bbf10
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1419b2cd0*,void*,HashTable_1419b2cd0*,int,int);

HashSlot_1419bbf10* hkArrayBase_reserve(HashTable_1419bbf10* table, HashSlot_1419bbf10* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419b2cd0*)slot, key, (HashTable_1419b2cd0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419bbf10

#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ed46d0
// hkRefPtr<hkbEventRangeDataArray>::~hkRefPtr<hkbEventRangeDataArray>   hkrefptr.inl:61
namespace f4m_141ed46e0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141ed46e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ed46e0();
};

hkRefPtr_141ed46e0::~hkRefPtr_141ed46e0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141ed46e0

// @f4 0x141ed4a50
// hkArrayBase<hkbEventRangeData>::_reserve   hkarray.inl:76
namespace f4m_141ed4a60 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141ed4a60
{
    uint32_t value;
};

struct HashTable_141ed4a60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot_141ed4a60* hkArrayBase_reserve(HashTable_141ed4a60* table, HashSlot_141ed4a60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ed4a60

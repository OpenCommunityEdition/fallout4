#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a6020
// hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::_pushBack   hkarray.inl:274
namespace f4m_1418a6030 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_pushBack(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1418a6030

// @f4 0x1418a6090
// hkArray<hkaPoseMatchingUtility::CandidatePoseInfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418a60a0 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1418a60a0

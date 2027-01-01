#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140253c50
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_140253c60 {
// addr: 0x140253c60
// src: reasoned from PC_PDB_2019 0x140253c60
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::expandOne

struct hknpBodyCinfo_140253c60
{
    uint64_t m_storage[12];
};

struct hkArrayBodyCinfo_140253c60
{
    hknpBodyCinfo_140253c60* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// hkArrayUtil::_reserveMore
void hkArrayUtil_reserveMore(void* allocator, void* array, int sizeElem);
// hknpBodyCinfo constructor
void hknpBodyCinfo_ctor(hknpBodyCinfo_140253c60* self);

hknpBodyCinfo_140253c60* hkArray_expandOne(hkArrayBodyCinfo_140253c60* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpBodyCinfo_140253c60* slot = array->m_data + array->m_size;
    if (slot != 0)
        hknpBodyCinfo_ctor(slot);

    return array->m_data + array->m_size++;
}
}   // namespace f4m_140253c60

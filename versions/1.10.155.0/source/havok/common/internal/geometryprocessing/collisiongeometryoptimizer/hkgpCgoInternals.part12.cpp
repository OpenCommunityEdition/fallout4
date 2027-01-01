#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x1419f5d20
// hkArrayBase<hkgpCgoInternal::HTriangle>::_pushBack   hkarray.inl:274
namespace f4m_1419f5d30 {
struct PtrArray_1419f5d30 {
    void** items;              
    int32_t size;              
    uint32_t sizeAndFlags;     
};

void hkArrayUtil_reserveMore(void* lock, PtrArray_1419f5d30* array, int32_t itemSize);

void hkArrayBase_pushBack(PtrArray_1419f5d30* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_1419f5d30

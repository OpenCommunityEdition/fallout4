#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141c6ffa0
// NiPSysEmitterCtlrData::GuaranteeKeysAtStartAndEnd   nipsysemitterctlrdata.cpp:58
namespace f4m_141c6ffb0 {
// One dynamic array: element count followed by its heap block.
struct Array {
    BSTArrayBase base;
    BSTArrayHeapAllocator alloc;
};

struct Owner {
    uint8_t pad0[0x10];
    Array a;
    Array b;
};

void NiAnimationKey_GuaranteeKeyAtStartAndEnd(int group, uint32_t column, void* item, uint32_t* count, float f1, float f2);

// NiPSysEmitterCtlrData_GuaranteeKeysAtStartAndEnd: runs the shared dispatcher over both arrays of the object.
void NiPSysEmitterCtlrData_GuaranteeKeysAtStartAndEnd(Owner* obj, float f1, float f2)
{
    if (obj->a.base.size > 0) {
        void* item = obj->a.alloc.data;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(0, obj->a.alloc.capacity, &item, &obj->a.base.size, f1, f2);
        obj->a.alloc.data = item;
    }
    if (obj->b.base.size > 0) {
        void* item = obj->b.alloc.data;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(5, obj->b.alloc.capacity, &item, &obj->b.base.size, f1, f2);
    }
}
}   // namespace f4m_141c6ffb0

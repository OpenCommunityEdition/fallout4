#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <string.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <DirectXMath.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include <new>
#include "BSSpinLock.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x142858df0
// BSTArrayIterator<BSCullingGroup>::operator*   bstarray.inl:1707
namespace f4m_142858e00 {
struct UnkObject {
    void* unk00;
};

void* BSTArrayIterator_op_times(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858e00

// @f4 0x142858e10
// BSTArrayIterator<BSCullingGroup>::operator++   bstarray.inl:1729
namespace f4m_142858e20 {
struct Object_142858e20
{
    Object_142858e20& BSTArrayIterator_op_increment();

    uint64_t value; // 0x00
};

// Advances the value by 0x170 and returns the object.
Object_142858e20& Object_142858e20::BSTArrayIterator_op_increment()
{
    value += 0x170;
    return *this;
}
}   // namespace f4m_142858e20

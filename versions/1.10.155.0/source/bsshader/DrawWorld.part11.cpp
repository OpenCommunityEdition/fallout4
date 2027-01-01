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

// @f4 0x142858dd0
// NiPointer<BSShadowFrustumLight>::operator->   nismartpointer.h:137
namespace f4m_142858de0 {
struct UnkObject {
    void* unk00;
};

void* NiPointer_op_arrow(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858de0

// @f4 0x142858de0
// BSTArrayConstIterator<NiPointer<NiAVObject> >::operator*   bstarray.inl:1602
namespace f4m_142858df0 {
struct UnkObject {
    void* unk00;
};

void* BSTArrayConstIterator_op_times(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858df0

// @f4 0x142858e00
// BSTArrayConstIterator<NiPointer<NiAVObject> >::operator++   bstarray.inl:1627
namespace f4m_142858e10 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_142858e10

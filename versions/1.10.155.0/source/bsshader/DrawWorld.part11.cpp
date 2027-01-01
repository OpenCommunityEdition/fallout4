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

// @f4 0x142858d20
// NiPointer<BSShadowFrustumLight>::operator=   nismartpointer.h:155
namespace f4m_142858d30 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_142858d30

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

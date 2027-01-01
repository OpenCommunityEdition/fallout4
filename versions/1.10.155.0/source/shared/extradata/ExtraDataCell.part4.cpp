#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>

// @f4 0x14007f500
// NiPointer<CellHfCollision>::NiPointer<CellHfCollision>   nismartpointer.h:106
namespace f4m_14007f500 {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** NiPointer_ctor(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace f4m_14007f500

// @f4 0x14007f520
// NiPointer<CellHfCollision>::NiPointer<CellHfCollision>   nismartpointer.h:36
namespace f4m_14007f520 {
void* NiPointer_ctor_2(void** self) { *self = NULL; return self; }
}   // namespace f4m_14007f520

// @f4 0x14007f560
// NiPointer<CellHfCollision>::~NiPointer<CellHfCollision>   nismartpointer.h:119
namespace f4m_14007f560 {
struct RefObj {
    virtual void slot0();
    virtual void destroy();
    long ref;
};

struct RefPtr {
    RefObj* ptr;
};

void NiPointer_dtor(RefPtr* self)
{
    RefObj* p = self->ptr;
    if (p && _InterlockedDecrement(&p->ref) == 0)
        p->destroy();
}
}   // namespace f4m_14007f560

// @f4 0x14007f640
// NiPointer<CellHfCollision>::operator=   nismartpointer.h:155
namespace f4m_14007f640 {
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
}   // namespace f4m_14007f640

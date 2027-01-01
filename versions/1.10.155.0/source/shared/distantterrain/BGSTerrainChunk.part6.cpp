#include "f4_common.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <Windows.h>
#include <emmintrin.h>
#include <limits.h>

// @f4 0x1407bcd60
// NiPointer<BSLightingShaderProperty>::operator=   nismartpointer.h:155
namespace f4m_1407bcd70 {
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
}   // namespace f4m_1407bcd70

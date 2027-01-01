#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include <string.h>
#include "TESForm.h"
#include "NiPointer.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include "BSSpinLock.h"
#include <cstring>
#include <atomic>
#include "MemoryManager.h"
#include <new>

// @f4 0x14106c860
// NiPointer<CombatInventoryItemMagic>::operator=   nismartpointer.h:155
namespace f4m_14106c870 {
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
}   // namespace f4m_14106c870

// @f4 0x14107f2e0
// BSTArray<NiPointer<CombatThreat>,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_14107f2f0 {
// BSTArray_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_14107f2f0 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt(uint32_t a_index);
};

uint64_t* Object_14107f2f0::BSTArray_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_14107f2f0

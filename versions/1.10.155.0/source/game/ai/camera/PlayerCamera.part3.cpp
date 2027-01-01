#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include <cstddef>
#include "Setting.h"
#include "havok_base.h"
#include <atomic>
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include <windows.h>
#include <stddef.h>
#include <float.h>

// @f4 0x14124f850
// hkRefPtr<hknpShape>::operator=   hkrefptr.inl:109
namespace f4m_14124f860 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_2(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_14124f860

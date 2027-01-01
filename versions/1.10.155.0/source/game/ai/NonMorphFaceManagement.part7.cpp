#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1409c5320
// BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1409c5330 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_destructor(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1409c5330

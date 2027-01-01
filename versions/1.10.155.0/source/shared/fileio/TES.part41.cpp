#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x1401066d0
// NiPointer<ImageSpaceModifierInstance>::~NiPointer<ImageSpaceModifierInstance>   nismartpointer.h:119
namespace f4m_1401066e0 {
// A reference-counted object that deletes itself through its second virtual function.
struct RefObject1401066e0 {
    virtual void Unknown00();
    virtual void DeleteThis();

    long refCount;
};

// A counted reference; dropping the last one deletes the object.
struct RefPointer1401066e0 {
    ~RefPointer1401066e0();

    RefObject1401066e0* object;
};

RefPointer1401066e0::~RefPointer1401066e0()
{
    RefObject1401066e0* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0)
        released->DeleteThis();
}
}   // namespace f4m_1401066e0

// @f4 0x140106710
// NiPointer<NiDirectionalLight>::~NiPointer<NiDirectionalLight>   nismartpointer.h:119
namespace f4m_140106720 {
// Release a reference and delete the object when its count reaches zero.
struct RefObject271 {
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Pointer271 {
    RefObject271* ptr;
    void NiPointer_dtor_2();
};

void Pointer271::NiPointer_dtor_2()
{
    RefObject271* object = ptr;
    if (object && !InterlockedDecrement(&object->refCount))
        object->DeleteThis();
}
}   // namespace f4m_140106720

// @f4 0x140106730
// NiPointer<NiTexture>::~NiPointer<NiTexture>   nismartpointer.h:119
namespace f4m_140106740 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_dtor_3(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_140106740

// @f4 0x1401069d0
// NiPointer<BSFadeNode>::operator=   nismartpointer.h:155
namespace f4m_1401069e0 {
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
}   // namespace f4m_1401069e0

// @f4 0x140106a10
// NiPointer<ImageSpaceModifierInstance>::operator=   nismartpointer.h:143
namespace f4m_140106a20 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_2(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140106a20

// @f4 0x140106a90
// NiPointer<NiAVObject>::operator=   nismartpointer.h:143
namespace f4m_140106aa0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_4(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140106aa0

// @f4 0x140106ad0
// NiPointer<NiTexture>::operator=   nismartpointer.h:155
namespace f4m_140106ae0 {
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
RefCell42a* NiPointer_op_assign_5(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140106ae0

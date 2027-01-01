#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1414aa5f0
// hkRefPtr<hkbCharacterSetup const >::~hkRefPtr<hkbCharacterSetup const >   hkrefptr.inl:61
namespace f4m_1414aa600 {
class hkClass;

class hkReferencedObject1414aa600 {
public:
    virtual ~hkReferencedObject1414aa600();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414aa600 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414aa600 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414aa600(hkReferencedObject1414aa600*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414aa600* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414aa600

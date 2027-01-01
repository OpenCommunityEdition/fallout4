#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x141720fc0
// hknpCharacterStateManager::hknpCharacterStateManager   hknpcharacterstatemanager.cpp:14
namespace f4m_141720fd0 {
extern unsigned char DAT_142dc2708[];

uint64_t hknpCharacterStateManager_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc2708);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff0001u;
    __stosq(reinterpret_cast<unsigned __int64*>(arg1 + 0x10), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(11));
    return arg1;
}
}   // namespace f4m_141720fd0

// @f4 0x1417210b0
// hknpCharacterStateManager::registerState   hknpcharacterstatemanager.cpp:34
namespace f4m_1417210c0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1417210c0 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_1417210c0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object with a table of reference-counted Havok objects at +0x10.  src: reasoned
struct HavokReferenceSlots_1417210c0 {
    uint8_t unk00[0x10];
    hkRefPtr_1417210c0 slots[1];
};

// src: reasoned name (stores a reference to object in slot index)
void SetHavokReferenceSlot_1417210c0(HavokReferenceSlots_1417210c0* owner, hkReferencedObject& object, int index)
{
    object.addReference();
    hkRefPtr_1417210c0& slot = owner->slots[index];
    if (slot.object)
        slot.object->removeReference();
    slot.object = &object;
}
}   // namespace f4m_1417210c0

// @f4 0x141721150
// hknpCharacterStateManager::getState   hknpcharacterstatemanager.cpp:48
namespace f4m_141721160 {
unsigned __int64 hknpCharacterStateManager_getState(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) + 2];
}
}   // namespace f4m_141721160

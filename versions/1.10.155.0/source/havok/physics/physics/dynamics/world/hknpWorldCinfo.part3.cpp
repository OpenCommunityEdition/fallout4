#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1416a46a0
// hkRefPtr<hknpCollisionFilter>::hkRefPtr<hknpCollisionFilter>   hkrefptr.inl:15
namespace f4m_1416a46b0 {
void* hkRefPtr_ctor_4(void* value)
{
    return value;
}
}   // namespace f4m_1416a46b0

// @f4 0x1416a46b0
// hkRefPtr<hknpCollisionFilter>::hkRefPtr<hknpCollisionFilter>   hkrefptr.inl:11
namespace f4m_1416a46c0 {
struct Pointer {
    void* ptr;
};

Pointer* hkRefPtr_ctor_5(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1416a46c0

// @f4 0x1416a46e0
// hkRefPtr<hknpShapeTagCodec>::hkRefPtr<hknpShapeTagCodec>   hkrefptr.inl:15
namespace f4m_1416a46f0 {
void* hkRefPtr_ctor_8(void* value)
{
    return value;
}
}   // namespace f4m_1416a46f0

// @f4 0x1416a4750
// hkRefPtr<hknpCollisionFilter>::~hkRefPtr<hknpCollisionFilter>   hkrefptr.inl:61
namespace f4m_1416a4760 {
class hkClass;

class hkReferencedObject1416a4760 {
public:
    virtual ~hkReferencedObject1416a4760();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416a4760 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416a4760 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416a4760(hkReferencedObject1416a4760*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416a4760* object = slot;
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
}   // namespace f4m_1416a4760

// @f4 0x1416a4990
// hkRefPtr<hknpCollisionFilter>::operator=   hkrefptr.inl:73
namespace f4m_1416a49a0 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_op_assign_4(const PackedRefPointer& other);
};

// Copies the other pointer, taking a reference on the new object before dropping the old one.
void PackedRefPointer::hkRefPtr_op_assign_4(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}
}   // namespace f4m_1416a49a0

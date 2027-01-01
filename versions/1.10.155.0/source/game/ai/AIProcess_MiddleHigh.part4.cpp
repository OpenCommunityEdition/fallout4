#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <type_traits>
#include "BSFaceGenAnimationData.h"
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <float.h>
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "BaseFormComponent.h"

// @f4 0x140e8b310
// hkArrayUtil::construct<hknpMotionCinfo>   hkarrayutil.inl:15
namespace f4m_140e8b320 {
// Resets the record.  src: reasoned name
extern "C" void hknpMotionCinfo_ctor(void* aRecord);

// The record, 0x70 bytes.  src: reasoned name
struct Record
{
    char m_auData[0x70];
};

// Resets a run of records.
// src: reasoned name
void hkArrayUtil_construct(Record* record, int count)
{
    for (int i = 0; i < count; ++i)
    {
        if (record != NULL)
            hknpMotionCinfo_ctor(record);
        record = (Record*)((char*)record + 0x70);
    }
}
}   // namespace f4m_140e8b320

// @f4 0x140e8c250
// BSTSmartPointer<bhkRagdollPenetrationUtil,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140e8c260 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140e8c260 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140e8c260 {
    RefCounted140e8c260* object;

    SmartPointer140e8c260* BSTSmartPointer_op_assign_3(const SmartPointer140e8c260& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140e8c260* SmartPointer140e8c260::BSTSmartPointer_op_assign_3(const SmartPointer140e8c260& other)
{
    RefCounted140e8c260* newObject = other.object;
    RefCounted140e8c260* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140e8c260

// @f4 0x140e8ec80
// hkArrayBase<hknpMotionCinfo>::_expandOne   hkarray.inl:361
namespace f4m_140e8ec90 {
struct Allocator_140e8ec90;

// A 0x70-byte element.
struct Item_140e8ec90
{
    Item_140e8ec90() { hknpMotionCinfo_ctor(); }
    void hknpMotionCinfo_ctor() throw(); // constructor

    uint8_t unk00[0x70];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
struct Array_140e8ec90
{
    Item_140e8ec90& hkArrayBase_expandOne(Allocator_140e8ec90* allocator);

    Item_140e8ec90* data;             // 0x00
    int32_t         size;             // 0x08
    int32_t         capacityAndFlags; // 0x0C
};

void hkArrayUtil_reserveMore(Allocator_140e8ec90* allocator, Array_140e8ec90* array, int32_t itemSize); // grows the array

// Appends a default-constructed item and returns it.
Item_140e8ec90& Array_140e8ec90::hkArrayBase_expandOne(Allocator_140e8ec90* allocator)
{
    if (size == (capacityAndFlags & 0x3FFFFFFF))
    {
        hkArrayUtil_reserveMore(allocator, this, sizeof(Item_140e8ec90));
    }
    new (&data[size]) Item_140e8ec90();
    return data[size++];
}
}   // namespace f4m_140e8ec90

// @f4 0x140e8efe0
// hkArray<hknpMotionCinfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_140e8eff0 {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" void hknpMotionCinfo_ctor(void* self);
extern "C" char hkContainerHeapAllocator_s_alloc;

struct Cls_140e8eff0 {
    void* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void* hkArray_expandOne(Cls_140e8eff0* self)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (static_cast<uint32_t>(self->size) == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x70);
    }
    void* item = reinterpret_cast<uint8_t*>(self->data) + static_cast<int64_t>(self->size) * 0x70;
    if (item != nullptr) {
        hknpMotionCinfo_ctor(item);
    }
    void* result = reinterpret_cast<uint8_t*>(self->data) + static_cast<int64_t>(self->size) * 0x70;
    self->size = self->size + 1;
    return result;
}
}   // namespace f4m_140e8eff0

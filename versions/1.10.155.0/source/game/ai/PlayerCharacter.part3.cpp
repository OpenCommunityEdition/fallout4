#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include <new>
#include <stddef.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <float.h>
#include <cstdint>
#include <atomic>
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "hkPlanarPrelude.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include "hkMultiMap.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140ec9f10
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::Add<hknpBSMouseSpringAction *>   bstarray.inl:629
namespace f4m_140ec9f20 {
// A reference-counted object's count word: the count sits in the low half and the handle
// flag word above it.  src: reasoned name
union RefWord {
    uint32_t raw;
    struct {
        uint16_t count;
        uint16_t handleFlags;
    };
};

struct RefObject {
    void* typeInfo;  // 0x00
    RefWord word;    // 0x08
};

// The dynamic array of object pointers, held as a heap allocator block plus the element count.
struct RefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_15(RefObject* object);
};

// Appends a pointer to the array, taking a handle reference on the object first.
uint32_t RefObjectArray::BSTArray_Add_15(RefObject* object) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(RefObject*));
    if (index != (uint32_t)-1) {
        RefObject** slot = static_cast<RefObject**>(data) + index;
        if (slot) {
            if (object != 0 && object->word.handleFlags != 0) {
                uint32_t old, next;
                do {
                    old = object->word.raw;
                    next = (old & 0xFFFF0000u) | ((old + 1) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&object->word.raw, next, old) != (long)old);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_140ec9f20

// @f4 0x140ed60e0
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ed60f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_53(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ed60f0

// @f4 0x140ed9c40
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::~BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ed9c50 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_53(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140ed9c50

// @f4 0x140edc6e0
// hkRefPtr<hknpBSMouseSpringAction>::~hkRefPtr<hknpBSMouseSpringAction>   hkrefptr.inl:61
namespace f4m_140edc6f0 {
class hkClass;

class hkReferencedObject140edc6f0 {
public:
    virtual ~hkReferencedObject140edc6f0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140edc6f0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140edc6f0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140edc6f0(hkReferencedObject140edc6f0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140edc6f0* object = slot;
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
}   // namespace f4m_140edc6f0

// @f4 0x140eded70
// hkRefPtr<hknpBSMouseSpringAction>::`scalar deleting destructor'
namespace f4m_140eded80 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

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
struct hkRefPtr_140eded80 {
    hkRefPtr_140eded80& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_140eded80& hkRefPtr_140eded80::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_140eded80

// @f4 0x140ee0c60
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140ee0c70 {
struct HkRefPtrHknpBSMouseSpringAction;  // hkRefPtr<hknpBSMouseSpringAction>

// BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator>
struct HkRefPtrHknpBSMouseSpringActionArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHknpBSMouseSpringActionArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hknpBSMouseSpringAction>) */);
}
}   // namespace f4m_140ee0c70

// @f4 0x140ee1c20
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ee1c30 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140ee1c30

// @f4 0x140ee2750
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140ee2760 {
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

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_140ee2760 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_140ee2760(hkRefPtrArray_140ee2760* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_140ee2760

// @f4 0x140efafc0
// hkRefPtr<hkbFootIkDriver>::val   hkrefptr.inl:127
namespace f4m_140efafd0 {
__int64 hkRefPtr_val(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140efafd0

// @f4 0x140efafd0
// hkRefPtr<hknpBSMouseSpringAction>::val   hkrefptr.inl:127
namespace f4m_140efafe0 {
__int64 hkRefPtr_val_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140efafe0

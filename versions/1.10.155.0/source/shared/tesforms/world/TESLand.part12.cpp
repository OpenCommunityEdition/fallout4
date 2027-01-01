#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <float.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <cstdint>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x1403a9b50
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403a9b60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403a9b60

// @f4 0x1403a9d70
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::~BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403a9d80 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_3(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1403a9d80

// @f4 0x1403aa130
// hkRefPtr<hknpShape const >::`scalar deleting destructor'
namespace f4m_1403aa140 {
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
struct hkRefPtr_1403aa140 {
    hkRefPtr_1403aa140& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_1403aa140& hkRefPtr_1403aa140::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_1403aa140

// @f4 0x1403aa530
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403aa540 {
// Base of Havok's reference-counted objects: the low half of the counter word is the reference count, the high half
// the memory size, and objects whose size is zero are not counted.  src: Havok SDK naming
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() throw();
    virtual void unknown1() throw();
    virtual void unknown2() throw();
    virtual void deleteThisReferencedObject() throw();

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// Counted pointer to a Havok object.  src: Havok SDK naming
template <class T>
class hkRefPtr {
public:
    hkRefPtr() throw() : m_pntr(0) {}

    __forceinline hkRefPtr& operator=(const hkRefPtr& other)
    {
        T* pntr = other.m_pntr;
        if (pntr) {
            pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = pntr;
        return *this;
    }

    T* m_pntr;
};

// An array of counted Havok pointers.
struct HavokPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Clear(bool deallocate) throw();
};

// Lets go of every object in the array and empties it, giving the memory back when asked to.
void HavokPointerArray::BSTArray_Clear(bool deallocate) throw()
{
    if (data) {
        hkRefPtr<hkReferencedObject>* items = static_cast<hkRefPtr<hkReferencedObject>*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i] = hkRefPtr<hkReferencedObject>();
        }
        if (deallocate) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403aa540

// @f4 0x1403aa650
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403aa660 {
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
struct hkRefPtrArray_1403aa660 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_1403aa660(hkRefPtrArray_1403aa660* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_1403aa660

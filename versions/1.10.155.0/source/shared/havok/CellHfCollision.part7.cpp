#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <atomic>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <windows.h>
#include <math.h>
#include <cstdint>
#include <emmintrin.h>

// @f4 0x14005cf10
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::Add<hkRefPtr<hknpShape> >   bstarray.inl:629
namespace f4m_14005cf10 {
extern "C" long _InterlockedCompareExchange(long*, long, long);

class RObj {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Destroy();
    union RefCountWord {
        uint32_t value;
        struct { uint16_t referenceCount; uint16_t memSizeAndFlags; };
    };
    RefCountWord refCount;
};

struct ArrayContainer {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

extern "C" void BSTArray_ConstructItems(ArrayContainer* container, uint32_t index, uint32_t count, RObj** object);

uint32_t BSTArray_Add(ArrayContainer* container, RObj** outObject)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&container->allocator);
    uint32_t index = container->array.AddUninitialized(functor, container->allocator.capacity, 8);

    if (index != 0xFFFFFFFFu) {
        RObj* object = *outObject;
        if (object != nullptr) {
            if (object->refCount.memSizeAndFlags != 0) {
                uint32_t oldValue;
                uint32_t newValue;
                do {
                    oldValue = object->refCount.value;
                    newValue = (oldValue & 0xFFFF0000u) | ((oldValue + 1u) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&object->refCount.value, (long)newValue, (long)oldValue) != (long)oldValue);
            }
        }
        RObj* stored = *outObject;
        BSTArray_ConstructItems(container, index, 1, &stored);
    }

    RObj* oldObject = *outObject;
    if (oldObject != nullptr) {
        if (oldObject->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = oldObject->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&oldObject->refCount.value, (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                oldObject->Destroy();
        }
    }
    *outObject = nullptr;
    return index;
}
}   // namespace f4m_14005cf10

// @f4 0x14005d030
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::ConstructItems<hkRefPtr<hknpShape> >   bstarray.inl:1352
namespace f4m_14005d030 {
// addr: 0x14005d030
// src: public symbol name, PC_PDB_2019 0x14005d030

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

struct hkReferencedObject_14005d030
{
    virtual ~hkReferencedObject_14005d030() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void deleteThisReferencedObject() {}

    union
    {
        mutable volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
            {
                const_cast<hkReferencedObject_14005d030*>(this)->deleteThisReferencedObject();
            }
        }
    }
};

struct hknpShape_14005d030 : public hkReferencedObject_14005d030
{
};

template <class T>
struct hkRefPtr_14005d030
{
    T* m_pntr;

    hkRefPtr_14005d030(const hkRefPtr_14005d030& rp)
    {
        T* p = rp.m_pntr;
        if (p)
        {
            p->addReference();
        }
        m_pntr = p;
    }

    template <class U>
    hkRefPtr_14005d030(const hkRefPtr_14005d030<U>& rp)
    {
        U* p = rp.m_pntr;
        if (p)
        {
            p->addReference();
        }
        m_pntr = p;
    }

    ~hkRefPtr_14005d030()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

struct BSTArray_14005d030 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    void BSTArray_ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, hkRefPtr_14005d030<hknpShape_14005d030> aP0);
};

void BSTArray_14005d030::BSTArray_ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, hkRefPtr_14005d030<hknpShape_14005d030> aP0)
{
    hkRefPtr_14005d030<const hknpShape_14005d030>* pDest = (hkRefPtr_14005d030<const hknpShape_14005d030>*)data + aiStartIndex;
    if (aiCount)
    {
        size_t i = aiCount;
        do
        {
            if (pDest)
            {
                new (pDest) hkRefPtr_14005d030<const hknpShape_14005d030>(aP0);
            }
            ++pDest;
        } while (--i);
    }
}
}   // namespace f4m_14005d030

// @f4 0x14005d530
// hkArrayUtil::destruct<hknpMinMaxQuadTree::MinMaxLevel>   hkarrayutil.inl:66
namespace f4m_14005d530 {
// addr: 0x14005d530
// src: public symbol name, PC_PDB_2019 0x14005d530

class hkMemoryAllocator_14005d530 {
public:
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator_14005d530 {
    struct Allocator : public hkMemoryAllocator_14005d530 {
    };
    static hkMemoryAllocator_14005d530& getAllocator_14005d530();
};

extern hkContainerHeapAllocator_14005d530::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator_14005d530& hkContainerHeapAllocator_14005d530::getAllocator_14005d530()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkArrayUint32_14005d530 {
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline ~hkArrayUint32_14005d530()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_14005d530::getAllocator_14005d530().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct MinMaxLevel_14005d530 {
    hkArrayUint32_14005d530 m_minMaxData;
    uint16_t m_xRes;
    uint16_t m_zRes;
};

void hkArrayUtil_destruct(MinMaxLevel_14005d530* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~MinMaxLevel_14005d530();
}
}   // namespace f4m_14005d530

// @f4 0x14005d6e0
// hkArrayUtil::destruct<hknpConstraintCinfo>   hkarrayutil.inl:66
namespace f4m_14005d6e0 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad08[0x10];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hknpConstraintCinfo>(hknpConstraintCinfo* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~hknpConstraintCinfo();
    }
}
}   // namespace f4m_14005d6e0

// @f4 0x14005e080
// hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>::~hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e080 {
struct HavokAllocator
{
    virtual void AllocateBlock();
    virtual void FreeBlock();
    virtual void AllocateBuffer();
    virtual void ReallocateBuffer();
    virtual void FreeBuffer(void* memory, uint32_t bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct HavokArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    void ClearAndFree()
    {
        int32_t capacity = capacityAndFlags;
        size = 0;
        if (capacity >= 0)
        {
            HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->FreeBuffer(data, (capacity & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct ArrayEntry : HavokArray<uint32_t>
{
    uint64_t metadata;
};

void hkArray_dtor_3(HavokArray<ArrayEntry>* array)
{
    ArrayEntry* entries = array->data;
    for (ptrdiff_t index = array->size - 1; index >= 0; --index)
        entries[index].ClearAndFree();

    array->ClearAndFree();
}
}   // namespace f4m_14005e080

// @f4 0x14005e220
// hkArray<hknpMotionCinfo,hkContainerHeapAllocator>::~hkArray<hknpMotionCinfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e220 {
extern "C" void* hkContainerHeapAllocator_s_alloc;
typedef void (*Fn)(void*, void*, uint32_t);

struct Arr {
    void* data;
    uint32_t f8;
    uint32_t flags;
};

void hkArray_dtor_4(Arr* self)
{
    uint32_t n = self->flags;
    self->f8 = 0;
    if ((int)n >= 0) {
        ((Fn*)hkContainerHeapAllocator_s_alloc)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->data, (n & 0x3fffffffu) * 0x70);
    }
    self->data = nullptr;
    self->flags = 0x80000000u;
}
}   // namespace f4m_14005e220

// @f4 0x14005e350
// hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>::~hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e350 {
// hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::~hkArray
// src: PDB 1.10.155 0x14005e350

// A reference-counted object. Only the counts and the virtual slot that runs
// when the last reference goes are needed here.
class hkReferencedObject
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void DeleteThis();  // +0x18

    union RefCount
    {
        uint32_t m_value;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_derefCount;
        } m_parts;
    } m_count;  // +0x8
};

// One element of the array. The first pointer is its only non-trivial member.
struct hknpConstraintCinfo
{
    hkReferencedObject* m_constraint;  // +0x0
    uint32_t m_constraintType;         // +0x8
    uint32_t m_bodyA;                  // +0xc
    uint32_t m_bodyB;                  // +0x10
    uint32_t m_flags;                  // +0x14
};

// The allocator interface. Slot 4 (+0x20) frees a block.
class hkMemoryAllocator
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void m_unk18();
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

// The heap allocator singleton, which overrides the free slot.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray
{
    hknpConstraintCinfo* m_data;  // +0x0
    int m_size;                   // +0x8
    int m_capacityAndFlags;       // +0xc
};

void hkArray_dtor_6(hkArray* self)
{
    hknpConstraintCinfo* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
    {
        hknpConstraintCinfo* element = &data[i];
        hkReferencedObject* object = element->m_constraint;
        if (object != 0 && object->m_count.m_parts.m_derefCount != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = object->m_count.m_value;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            }
            while (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->m_count.m_value),
                                               static_cast<long>(newValue),
                                               static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                object->DeleteThis();
            }
        }
        element->m_constraint = 0;
    }

    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Deallocate(self->m_data,
                             (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hknpConstraintCinfo)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14005e350

// @f4 0x14005e600
// hkRefPtr<hkLocalFrame>::~hkRefPtr<hkLocalFrame>   hkrefptr.inl:61
namespace f4m_14005e600 {
class hkClass;

class hkReferencedObject14005e600 {
public:
    virtual ~hkReferencedObject14005e600();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e600 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e600 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e600(hkReferencedObject14005e600*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e600* object = slot;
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
}   // namespace f4m_14005e600

// @f4 0x14005e6c0
// hkRefPtr<hknpShape>::~hkRefPtr<hknpShape>   hkrefptr.inl:61
namespace f4m_14005e6c0 {
class hkClass;

class hkReferencedObject14005e6c0 {
public:
    virtual ~hkReferencedObject14005e6c0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e6c0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e6c0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e6c0(hkReferencedObject14005e6c0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e6c0* object = slot;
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
}   // namespace f4m_14005e6c0

// @f4 0x14005e720
// hkRefPtr<hkpConstraintData>::~hkRefPtr<hkpConstraintData>   hkrefptr.inl:61
namespace f4m_14005e720 {
class hkClass;

class hkReferencedObject14005e720 {
public:
    virtual ~hkReferencedObject14005e720();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e720 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e720 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e720(hkReferencedObject14005e720*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e720* object = slot;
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
}   // namespace f4m_14005e720

// @f4 0x14005e780
// hknpSparseCompactMap<unsigned short>::~hknpSparseCompactMap<unsigned short>
namespace f4m_14005e780 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<class T> struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if (capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct IndexArrays {
    void hknpSparseCompactMap_dtor();

    uint64_t unk00;
    hkArray<uint16_t> first;
    hkArray<uint16_t> second;
};

// Frees both index arrays.
void IndexArrays::hknpSparseCompactMap_dtor() {
    second.clearAndDeallocate();
    first.clearAndDeallocate();
}
}   // namespace f4m_14005e780

// @f4 0x14005e810
// hknpMinMaxQuadTree::MinMaxLevel::~MinMaxLevel
namespace f4m_14005e810 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hknpMinMaxQuadTree_MinMaxLevel_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14005e810

// @f4 0x14005e8d0
// hknpBodyCinfo::~hknpBodyCinfo
namespace f4m_14005e8d0 {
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

struct HavokReferenceOwnerPart_14005e8d0;
// destructor of the member at +0x20
void hkStringPtr_dtor(HavokReferenceOwnerPart_14005e8d0* part);

// The member at +0x20.  src: reasoned
struct HavokReferenceOwnerPart_14005e8d0 {
    uint8_t data[0x38];
};

// An object with a member at +0x20 and an hkRefPtr<T> at +0x58.  src: reasoned
struct HavokReferenceOwner_14005e8d0 {
    void Release();

    uint8_t unk00[0x20];
    HavokReferenceOwnerPart_14005e8d0 part;
    hkReferencedObject* object;
};

// src: reasoned name (drops the held reference, then destroys the member at +0x20)
void HavokReferenceOwner_14005e8d0::Release()
{
    if (object)
        object->removeReference();
    object = 0;
    hkStringPtr_dtor(&part);
}
}   // namespace f4m_14005e8d0

// @f4 0x14005e950
// hknpConstraintCinfo::~hknpConstraintCinfo
namespace f4m_14005e950 {
class hkClass;

class hkReferencedObject14005e950 {
public:
    virtual ~hkReferencedObject14005e950();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e950 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e950 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e950(hkReferencedObject14005e950*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e950* object = slot;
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
}   // namespace f4m_14005e950

// @f4 0x14005eaf0
// hknpCompressedHeightFieldShape::operator new   hknpcompressedheightfieldshape.h:21
namespace f4m_14005eaf0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpCompressedHeightFieldShape_op_new(uint64_t a)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, (uint32_t)a);
}
}   // namespace f4m_14005eaf0

// @f4 0x14005eb20
// hknpPhysicsSystemData::operator new   hknpphysicssystem.h:26
namespace f4m_14005eb20 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpPhysicsSystemData_op_new(uint64_t a)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, (uint32_t)a);
}
}   // namespace f4m_14005eb20

// @f4 0x14005eb60
// hknpMinMaxQuadTree::MinMaxLevel::operator delete   hknpminmaxquadtree.h:29
namespace f4m_14005eb60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void hknpMinMaxQuadTree_MinMaxLevel_op_delete(void* object)
{
    if (object == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    unsigned int size = 0x18;
    void* target = object;
    threadData->unknown058->unknown010(target, size);
}
}   // namespace f4m_14005eb60

// @f4 0x14005eba0
// hknpBodyCinfo::operator delete   hknpbody.h:273
namespace f4m_14005eba0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpBodyCinfo_op_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x60);
}
}   // namespace f4m_14005eba0

// @f4 0x14005ebe0
// hknpConstraintCinfo::operator delete   hknpconstraintcinfo.h:22
namespace f4m_14005ebe0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpConstraintCinfo_op_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x18);
}
}   // namespace f4m_14005ebe0

// @f4 0x14005ec20
// hknpHeightFieldShape::operator delete   hknpheightfieldshape.h:74
namespace f4m_14005ec20 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005ec20 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005ec20 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpHeightFieldShape_op_delete(uint64_t a2);
};

void Cls14005ec20::hknpHeightFieldShape_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005ec20* tgt = *(DispatchTarget_14005ec20**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005ec20

// @f4 0x14005ecb0
// hknpPhysicsSystemData::operator delete   hknpphysicssystem.h:26
namespace f4m_14005ecb0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005ecb0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005ecb0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpPhysicsSystemData_op_delete(uint64_t a2);
};

void Cls14005ecb0::hknpPhysicsSystemData_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005ecb0* tgt = *(DispatchTarget_14005ecb0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005ecb0

// @f4 0x14005efa0
// hknpMinMaxQuadTree::MinMaxLevel::`scalar deleting destructor'
namespace f4m_14005efa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

// src: PC_PDB_2019 0x14005efa0
hkArr* target_14005efa0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * sizeof(uint32_t)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_14005efa0

// @f4 0x14005f1a0
// hknpConstraintCinfo::`scalar deleting destructor'
namespace f4m_14005f1a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkpConstraintData)
class hkpConstraintData : public hkReferencedObject
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

// src: PC_PDB_2019 (hknpConstraintCinfo, Shared/Havok/CellHfCollision.cpp)
class hknpConstraintCinfo
{
public:
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    void* ScalarDeletingDestructor(unsigned int flags);

    hkRefPtr<hkpConstraintData> m_constraintData;  // 00
    hknpBodyId m_bodyA;                            // 08
    hknpBodyId m_bodyB;                            // 0c
    unsigned char m_flags;                         // 10
};

// src: PC_PDB_2019 0x14005f1a0 (hknpConstraintCinfo scalar deleting destructor)
void* hknpConstraintCinfo::ScalarDeletingDestructor(unsigned int flags)
{
    this->~hknpConstraintCinfo();
    if (flags & 1)
        operator delete(this, sizeof(hknpConstraintCinfo));
    return this;
}
}   // namespace f4m_14005f1a0

// @f4 0x14005f340
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14005f340 {
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* self, void* functor, unsigned int n, unsigned int elem);
extern "C" char DAT_142c4a948;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    unsigned int AddUninitialized();
    char m_pad[8];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x14005f340
unsigned int BSTArray::AddUninitialized()
{
    unsigned int n = m_size;
    void* vt = &DAT_142c4a948;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return BSTArrayBase_AddUninitialized((char*)this + 0x10, &f, n, 8);
}
}   // namespace f4m_14005f340

// @f4 0x14005f720
// hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005f720 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    __forceinline ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpMinMaxQuadTree {
    struct MinMaxLevel {
        hkArray<uint32_t, hkContainerHeapAllocator> m_minMaxData;   // 00
        uint16_t m_xRes;   // 10
        uint16_t m_zRes;   // 12
        uint32_t m_pad14;
    };
};

// src: PC_PDB_2019 0x14005f720
template <>
void hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hknpMinMaxQuadTree::MinMaxLevel));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14005f720

// @f4 0x14005f8e0
// hkArrayBase<hknpMotionCinfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005f8e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct hknpMotionCinfo
{
    uint8_t unknown000[0x70];
};

class hkArrayBase
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& allocator);

    hknpMotionCinfo* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& allocator)
{
    int32_t capacity = _capacityAndFlags;
    _size = 0;
    if (capacity >= 0)
    {
        allocator.unknown020(_data, (capacity & kCapacityMask) * sizeof(hknpMotionCinfo));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace f4m_14005f8e0

// @f4 0x14005fa10
// hkArrayBase<hknpConstraintCinfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005fa10 {
// src: PC_PDB_2019 0x14005fa10

// The Havok heap allocator interface. Only the block release entry (slot 4) is
// used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// A counted pointer to a Havok object; releasing it drops one reference.
template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr != 0)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// The constraint record an array holds: a counted constraint plus its ids.
class hknpConstraintCinfo
{
public:
    hkRefPtr<hkReferencedObject> m_constraint;   // 0x00
    unsigned int m_constraintId;                 // 0x08
    unsigned int m_bodyIdA;                      // 0x0c
    unsigned int m_bodyIdB;                      // 0x10
    unsigned int m_flags;                        // 0x14
};

// A growable array; the top bit of the capacity word marks storage it does not own.
template <typename T>
class hkArrayBase
{
public:
    // Destroys every element and releases the storage block.
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        T* data = m_data;
        int i = m_size - 1;
        for (; i >= 0; i--)
        {
            data[i].~T();
        }

        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            alloc.blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

template class hkArrayBase<hknpConstraintCinfo>;
}   // namespace f4m_14005fa10

// @f4 0x14005fc30
// hkArrayBase<hknpBodyCinfo>::_pushBack   hkarray.inl:274
namespace f4m_14005fc30 {
struct Element_14005fc30
{
    uint8_t unk00[0x60];
};

struct Object_14005fc30
{
    Element_14005fc30* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, Object_14005fc30* array, int itemSize);
void hknpBodyCinfo_ctor(Element_14005fc30* dest, const void* source);

void hkArrayBase_pushBack(Object_14005fc30* array, void* lock, const void* source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x60);

    Element_14005fc30* slot = array->data + array->size;
    if (slot != 0)
        hknpBodyCinfo_ctor(slot, source);

    ++array->size;
}
}   // namespace f4m_14005fc30

// @f4 0x14005fe00
// hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::clear   hkarray.inl:90
namespace f4m_14005fe00 {
// src: PC_PDB_2019 0x14005fe00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct MinMaxLevel_14005fe00
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14005fe00
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel_14005fe00>;
}   // namespace f4m_14005fe00

// @f4 0x140060020
// hkArrayBase<hknpConstraintCinfo>::clear   hkarray.inl:90
namespace f4m_140060020 {
// src: PC_PDB_2019 0x140060020

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Pad1();
    virtual void Pad2();
    virtual void deleteThis() const;

    mutable uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = *reinterpret_cast<const long*>(&m_referenceCount);
                newVal = (oldVal & ~0xFFFF) | ((oldVal - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint16_t*>(&m_referenceCount)), newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

template <>
void hkArrayBase<hknpConstraintCinfo>::clear() {
    hknpConstraintCinfo* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hknpConstraintCinfo();
    }
    m_size = 0;
}
}   // namespace f4m_140060020

// @f4 0x140060200
// hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140060200 {
// src: PC_PDB_2019 0x140060200
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hknpMinMaxQuadTree
{
	struct MinMaxLevel
	{
		hkArray<int, hkContainerHeapAllocator> m_nodes;
		char m_pad[8];
	};
}

template <typename T, typename A>
class hkArray2
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x140060200
template <typename T, typename A>
void hkArray2<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray2<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_140060200

// @f4 0x1400603a0
// hkArray<hknpMotionCinfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1400603a0 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 hkContainerHeapAllocator_s_alloc;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_clearAndDeallocate_2(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1400603a0

// @f4 0x1400604d0
// hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1400604d0 {
// src: PC_PDB_2019 0x1400604d0
class Referenced
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

class hknpConstraintCinfo
{
public:
	Referenced* m_pntr;
	char m_pad[16];

	~hknpConstraintCinfo()
	{
		if (m_pntr != 0)
			m_pntr->removeReference();
		m_pntr = 0;
	}
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1400604d0

// @f4 0x140060ac0
// hknpHeightFieldShape::getType   hknpheightfieldshape.h:123
namespace f4m_140060ac0 {
// hknpHeightFieldShape::getType  // src: PC_PDB_2019 0x140060ac0

struct hknpShapeType
{
	enum Enum
	{
		SHAPE_TYPE_HEIGHTFIELD = 9
	};
};

struct hknpHeightFieldShape
{
	virtual hknpShapeType::Enum getType() const;
};

hknpShapeType::Enum hknpHeightFieldShape::getType() const
{
	return hknpShapeType::SHAPE_TYPE_HEIGHTFIELD;
}
}   // namespace f4m_140060ac0

// @f4 0x140060af0
// hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>::invalid   hkhandle.h:78
namespace f4m_140060af0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkHandle_invalid(Object* apArg1)
{
    apArg1->m0 = 0x7fffffff;
    return apArg1;
}
}   // namespace f4m_140060af0

// @f4 0x140060ce0
// hkRefPtr<hknpShape>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_140060ce0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_140060ce0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x140060ce0
template <>
void hkRefPtr<Obj_140060ce0>::setAndDontIncrementRefCount(Obj_140060ce0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_140060ce0

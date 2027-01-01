#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include <atomic>
#include <utility>
#include <new>
#include "hkcdRay.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include <string.h>
#include <algorithm>

// @f4 0x1414c5cf0
// hkArrayUtil::destruct<hkTaskGraph::TaskInfo>   hkarrayutil.inl:66
namespace f4m_1414c5d00 {
// hkArrayUtil_destruct: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct<Entry>(Entry* t, int n);
}   // namespace f4m_1414c5d00

// @f4 0x1414c6a00
// hkDeallocateChunk<char>   hkmemoryrouter.h:327
namespace f4m_1414c6a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock_1414c6a10 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void hkDeallocateChunk_f(void* self, uint32_t value)
{
    TlsBlock_1414c6a10* tls = static_cast<TlsBlock_1414c6a10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void** obj = static_cast<void**>(tls->unk58);
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, self, value);
}
}   // namespace f4m_1414c6a10

// @f4 0x1414cbdd0
// hkArray<hkBlockStreamBase::Block *,hkContainerHeapAllocator>::~hkArray<hkBlockStreamBase::Block *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cbde0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor();
};

void BufferStub::hkArray_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cbde0

// @f4 0x1414cbe30
// hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator>::~hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cbe40 {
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
void hkArray_dtor_2(ValueBuffer* buffer)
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
}   // namespace f4m_1414cbe40

// @f4 0x1414cbe90
// hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>::~hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cbea0 {
// hkArray_dtor_3: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the container allocator unless the array
// does not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkRefPtr, hkReferencedObject, hkMemoryAllocator),
// whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.
// The container allocator is a placeholder global.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void hkArray_dtor_3();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArray<T>::hkArray_dtor_3()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        ContainerAllocator().bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArray<Entry>::hkArray_dtor_3();
}   // namespace f4m_1414cbea0

// @f4 0x1414cbf60
// hkArray<hkMassElement,hkContainerHeapAllocator>::~hkArray<hkMassElement,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cbf70 {
struct _1414cbf70_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1414cbf70_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1414cbf70_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1414cbf70_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1414cbf70

// @f4 0x1414cbfc0
// hkArray<hknpBodyId,hkContainerTempAllocator>::~hkArray<hknpBodyId,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1414cbfd0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cbfd0

// @f4 0x1414cc020
// hkArray<hknpBodyIdPair,hkContainerHeapAllocator>::~hkArray<hknpBodyIdPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cc030 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor_5();
};

void BufferStub::hkArray_dtor_5()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc030

// @f4 0x1414cc0e0
// hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>::~hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cc0f0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_7(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc0f0

// @f4 0x1414cc140
// hkArray<hknpSolverVelocity,hkContainerHeapAllocator>::~hkArray<hknpSolverVelocity,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cc150 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_8(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc150

// @f4 0x1414cc3e0
// hkInplaceArray<hkMassElement,2,hkContainerHeapAllocator>::~hkInplaceArray<hkMassElement,2,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414cc3f0 {
struct _1414cc3f0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1414cc3f0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1414cc3f0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1414cc3f0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1414cc3f0

// @f4 0x1414cc440
// hkInplaceArray<hknpBodyId,512,hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyId,512,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414cc450 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc450

// @f4 0x1414cc4a0
// hkInplaceArray<hknpBodyId,128,hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyId,128,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414cc4b0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_dtor_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc4b0

// @f4 0x1414cc500
// hkInplaceArray<hknpBodyIdPair,128,hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyIdPair,128,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414cc510 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkInplaceArray_dtor_3();
};

void BufferStub::hkInplaceArray_dtor_3()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc510

// @f4 0x1414cc560
// hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator>::~hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator>   hkarray.h:433
namespace f4m_1414cc570 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkInplaceArrayAligned16_dtor();
};

void BufferStub::hkInplaceArrayAligned16_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc570

// @f4 0x1414cc5c0
// hkRefPtr<hkBlockStreamAllocator>::~hkRefPtr<hkBlockStreamAllocator>   hkrefptr.inl:61
namespace f4m_1414cc5d0 {
class hkClass;

class hkReferencedObject1414cc5d0 {
public:
    virtual ~hkReferencedObject1414cc5d0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc5d0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc5d0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc5d0(hkReferencedObject1414cc5d0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc5d0* object = slot;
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
}   // namespace f4m_1414cc5d0

// @f4 0x1414cc680
// hkRefPtr<hkSecondaryCommandDispatcher>::~hkRefPtr<hkSecondaryCommandDispatcher>   hkrefptr.inl:61
namespace f4m_1414cc690 {
class hkClass;

class hkReferencedObject1414cc690 {
public:
    virtual ~hkReferencedObject1414cc690();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc690 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc690 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc690(hkReferencedObject1414cc690*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc690* object = slot;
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
}   // namespace f4m_1414cc690

// @f4 0x1414cc6e0
// hkRefPtr<hkTask>::~hkRefPtr<hkTask>   hkrefptr.inl:61
namespace f4m_1414cc6f0 {
class hkClass;

class hkReferencedObject1414cc6f0 {
public:
    virtual ~hkReferencedObject1414cc6f0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc6f0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc6f0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc6f0(hkReferencedObject1414cc6f0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc6f0* object = slot;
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
}   // namespace f4m_1414cc6f0

// @f4 0x1414cc740
// hkRefPtr<hknpBodyQualityLibrary>::~hkRefPtr<hknpBodyQualityLibrary>   hkrefptr.inl:61
namespace f4m_1414cc750 {
union ReferenceState
{
    long combined;
    volatile long atomic;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
    struct
    {
        uint16_t count;
        uint16_t allocationSize;
    } parts;
};

struct HavokObject
{
    virtual void Destroy();
    virtual void GetClassType();
    virtual void CalculateContentStatistics();
    virtual void DeleteThis();

    ReferenceState state;

    void RemoveReference()
    {
        long previous;
        uint32_t next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            --updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

        if (static_cast<uint16_t>(next) == 0)
            DeleteThis();
    }
};

struct Reference
{
    HavokObject* object;

    void hkRefPtr_dtor();
};

void Reference::hkRefPtr_dtor()
{
    HavokObject* current = object;
    if (current && current->state.parts.allocationSize)
        current->RemoveReference();
    object = 0;
}
}   // namespace f4m_1414cc750

// @f4 0x1414cc7a0
// hkRefPtr<hknpEventDispatcher>::~hkRefPtr<hknpEventDispatcher>   hkrefptr.inl:61
namespace f4m_1414cc7b0 {
class hkClass;

class hkReferencedObject1414cc7b0 {
public:
    virtual ~hkReferencedObject1414cc7b0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc7b0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc7b0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc7b0(hkReferencedObject1414cc7b0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc7b0* object = slot;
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
}   // namespace f4m_1414cc7b0

// @f4 0x1414cc800
// hkRefPtr<hknpInternalCommandProcessor>::~hkRefPtr<hknpInternalCommandProcessor>   hkrefptr.inl:61
namespace f4m_1414cc810 {
class hkClass;

class hkReferencedObject1414cc810 {
public:
    virtual ~hkReferencedObject1414cc810();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc810 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc810 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc810(hkReferencedObject1414cc810*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc810* object = slot;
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
}   // namespace f4m_1414cc810

// @f4 0x1414cc860
// hkRefPtr<hknpMaterialLibrary>::~hkRefPtr<hknpMaterialLibrary>   hkrefptr.inl:61
namespace f4m_1414cc870 {
struct RefObject {
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void release() {}
    union {
        volatile long refCount;
        struct {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct PointerHolder {
    RefObject* object;
};

void hkRefPtr_dtor_2(PointerHolder* holder)
{
    RefObject* object;
    memcpy(&object, holder, sizeof(object));
    if (object == nullptr || object->flags == 0) {
        holder->object = nullptr;
        return;
    }

    long oldCount;
    long newCount;
    do {
        oldCount = object->refCount;
        newCount = (oldCount & 0xFFFF0000L) | ((oldCount - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(&object->refCount, newCount, oldCount) != oldCount);

    if ((newCount & 0xFFFFL) == 0)
        object->release();
    holder->object = nullptr;
}
}   // namespace f4m_1414cc870

// @f4 0x1414cc8c0
// hkRefPtr<hknpMotionPropertiesLibrary>::~hkRefPtr<hknpMotionPropertiesLibrary>   hkrefptr.inl:61
namespace f4m_1414cc8d0 {
class hkClass;

class hkReferencedObject1414cc8d0 {
public:
    virtual ~hkReferencedObject1414cc8d0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc8d0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc8d0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc8d0(hkReferencedObject1414cc8d0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc8d0* object = slot;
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
}   // namespace f4m_1414cc8d0

// @f4 0x1414cc920
// hkRefPtr<hknpShapeTagCodec>::~hkRefPtr<hknpShapeTagCodec>   hkrefptr.inl:61
namespace f4m_1414cc930 {
class hkClass;

class hkReferencedObject1414cc930 {
public:
    virtual ~hkReferencedObject1414cc930();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc930 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc930 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc930(hkReferencedObject1414cc930*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc930* object = slot;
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
}   // namespace f4m_1414cc930

// @f4 0x1414ccd40
// hkTaskGraph::TaskInfo::~TaskInfo
namespace f4m_1414ccd50 {
class hkClass;

class hkReferencedObject1414ccd50 {
public:
    virtual ~hkReferencedObject1414ccd50();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414ccd50 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414ccd50 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414ccd50(hkReferencedObject1414ccd50*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414ccd50* object = slot;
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
}   // namespace f4m_1414ccd50

// @f4 0x1414cdcb0
// hkTaskGraph::TaskInfo::operator delete   hktaskgraph.h:29
namespace f4m_1414cdcc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkTaskGraph_TaskInfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1414cdcc0

// @f4 0x1414ce690
// hkRefPtr<hkBlockStreamAllocator>::operator=   hkrefptr.inl:109
namespace f4m_1414ce6a0 {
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

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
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
}   // namespace f4m_1414ce6a0

// @f4 0x1414ce7b0
// hkRefPtr<hkSecondaryCommandDispatcher>::operator=   hkrefptr.inl:109
namespace f4m_1414ce7c0 {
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

void hkRefPtr_op_assign_3(SharedObject** slot, SharedObject* object)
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
}   // namespace f4m_1414ce7c0

// @f4 0x1414ce840
// hkRefPtr<hkTask>::operator=   hkrefptr.inl:109
namespace f4m_1414ce850 {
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

void hkRefPtr_op_assign_4(SharedObject** slot, SharedObject* object)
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
}   // namespace f4m_1414ce850

// @f4 0x1414ce8d0
// hkRefPtr<hknpBodyQualityLibrary>::operator=   hkrefptr.inl:73
namespace f4m_1414ce8e0 {
// hkRefPtr_op_assign_5: assigns one reference-counted object pointer to another: the new object gains a reference before
// the old one loses its own, so that assigning an object to itself is safe.
// Written after the Havok 2014.1.0 SDK headers (hkRefPtr, hkReferencedObject, hkBaseObject); private stand-ins until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) + 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);
        }
    }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    void hkRefPtr_op_assign_5(const hkRefPtr& rp);

    TYPE* m_pntr;
};

template <class TYPE>
void hkRefPtr<TYPE>::hkRefPtr_op_assign_5(const hkRefPtr& rp)
{
    if (rp.m_pntr)
        rp.m_pntr->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = rp.m_pntr;
}

template void hkRefPtr<hkReferencedObject>::hkRefPtr_op_assign_5(const hkRefPtr& rp);
}   // namespace f4m_1414ce8e0

// @f4 0x1414ce970
// hkRefPtr<hknpCollisionFilter>::operator=   hkrefptr.inl:109
namespace f4m_1414ce980 {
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

void hkRefPtr_op_assign_6(SharedObject** slot, SharedObject* object)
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
}   // namespace f4m_1414ce980

// @f4 0x1414cea00
// hkRefPtr<hknpEventDispatcher>::operator=   hkrefptr.inl:109
namespace f4m_1414cea10 {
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

void hkRefPtr_op_assign_7(SharedObject** slot, SharedObject* object)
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
}   // namespace f4m_1414cea10

// @f4 0x1414cea90
// hkRefPtr<hknpInternalCommandProcessor>::operator=   hkrefptr.inl:109
namespace f4m_1414ceaa0 {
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

void hkRefPtr_op_assign_8(SharedObject** slot, SharedObject* object)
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
}   // namespace f4m_1414ceaa0

// @f4 0x1414ceb20
// hkRefPtr<hknpMaterialLibrary>::operator=   hkrefptr.inl:73
namespace f4m_1414ceb30 {
struct SharedObject;
struct SharedObjectDispatch
{
    void (*destroy)(SharedObject*);
    void (*dispose)(SharedObject*);
    void (*retire)(SharedObject*);
    void (*releaseLastReference)(SharedObject*);
};

union ReferenceState
{
    long combined;
    struct
    {
        uint16_t strongCount;
        uint16_t lifetimeTag;
    } counts;
};

struct SharedObject
{
    const SharedObjectDispatch* dispatch;
    ReferenceState references;

    void Retain()
    {
        long desired;
        long previous;
        do
        {
            previous = references.combined;

            const unsigned long incremented = static_cast<unsigned long>(previous) + 1;
            desired = (previous & ~0xffff) | (incremented & 0xffff);
        }
        while (_InterlockedCompareExchange(&references.combined, desired, previous) != previous);
    }

    bool DropReference()
    {
        long desired;
        long previous;
        do
        {
            previous = references.combined;

            const unsigned long decremented = static_cast<unsigned long>(previous) - 1;
            desired = (previous & ~0xffff) | (decremented & 0xffff);
        }
        while (_InterlockedCompareExchange(&references.combined, desired, previous) != previous);
        return !static_cast<uint16_t>(desired);
    }
};

struct SharedReference
{
    SharedObject* object;
};

void hkRefPtr_op_assign_9(SharedReference* destination, const SharedReference& source)
{
    SharedObject* replacement = source.object;
    if (replacement && replacement->references.counts.lifetimeTag)
    {
        replacement->Retain();
    }
    SharedObject* previous = destination->object;
    if (previous && previous->references.counts.lifetimeTag && previous->DropReference())
    {
        previous->dispatch->releaseLastReference(previous);
    }
    destination->object = source.object;
}
}   // namespace f4m_1414ceb30

// @f4 0x1414cebc0
// hkRefPtr<hknpMotionPropertiesLibrary>::operator=   hkrefptr.inl:73
namespace f4m_1414cebd0 {
// src: Havok (hkReferencedObject: reference count in the low 16 bits of the dword at 0x08, size in the high 16 bits;
// size 0 means not reference counted; deleteThisReferencedObject in slot 3)
class hkReferencedObject_1414cebd0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    void AddReference()
    {
        if (memSize != 0)
        {
            long old;
            do
            {
                old = countAndSize;
            } while (_InterlockedCompareExchange(&countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&countAndSize, updated, old) != old);
            if ((uint16_t)updated == 0)
                DeleteThisReferencedObject();
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: Havok (hkRefPtr)
struct hkRefPtr_1414cebd0
{
    void hkRefPtr_op_assign_10(const hkRefPtr_1414cebd0& other);

    hkReferencedObject_1414cebd0* object;
};

// operator=: takes a reference to the other object, drops the old one.
void hkRefPtr_1414cebd0::hkRefPtr_op_assign_10(const hkRefPtr_1414cebd0& other)
{
    if (other.object)
        other.object->AddReference();
    if (object)
        object->RemoveReference();
    object = other.object;

}
}   // namespace f4m_1414cebd0

// @f4 0x1414cec60
// hkRefPtr<hknpShapeTagCodec>::operator=   hkrefptr.inl:73
namespace f4m_1414cec70 {
class Shared_1414cec70
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct SmartPtr_1414cec70
{
    Shared_1414cec70* ptr;
};

void hkRefPtr_op_assign_11(SmartPtr_1414cec70* self, SmartPtr_1414cec70* other)
{
    Shared_1414cec70* incoming = other->ptr;
    if (incoming)
        incoming->AddRef();
    Shared_1414cec70* old = self->ptr;
    if (old)
        old->Release();
    self->ptr = other->ptr;
}
}   // namespace f4m_1414cec70

// @f4 0x1414ced00
// hkRefPtr<hknpShapeTagCodec>::operator=   hkrefptr.inl:109
namespace f4m_1414ced10 {
union ReferenceState
{
    long combined;
    volatile long atomic;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
    struct
    {
        uint16_t count;
        uint16_t allocationSize;
    } parts;
};

struct HavokObject
{
    virtual void Destroy();
    virtual void GetClassType();
    virtual void CalculateContentStatistics();
    virtual void DeleteThis();

    ReferenceState state;

    void AddReference()
    {
        long previous;
        long next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            ++updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);
    }

    void RemoveReference()
    {
        long previous;
        long next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            --updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

        if (static_cast<uint16_t>(next) == 0)
            DeleteThis();
    }
};

struct Reference
{
    HavokObject* object;
    void hkRefPtr_op_assign_12(HavokObject* replacement);
};

void Reference::hkRefPtr_op_assign_12(HavokObject* replacement)
{
    if (replacement && replacement->state.parts.allocationSize)
        replacement->AddReference();

    HavokObject* previous = object;
    if (previous && previous->state.parts.allocationSize)
        previous->RemoveReference();

    object = replacement;
}
}   // namespace f4m_1414ced10

// @f4 0x1414cf100
// hkTaskGraph::TaskInfo::`scalar deleting destructor'
namespace f4m_1414cf110 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class Shared_1414cf110
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct SharedRef_1414cf110
{
    ~SharedRef_1414cf110() throw()
    {
        Shared_1414cf110* s = shared;
        if (s)
            s->Release();
        shared = 0;
    }
    Shared_1414cf110* shared;
};

// src: Havok SDK-style holder with a class allocator (frees through the thread's Havok heap).
class Holder_1414cf110
{
public:
    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* hkTaskGraph_TaskInfo_scalar_deleting_destructor(uint32_t flags);

    SharedRef_1414cf110 shared;         // 0x00
    char pad08[8];
};

void* Holder_1414cf110::hkTaskGraph_TaskInfo_scalar_deleting_destructor(uint32_t flags)
{
    this->Holder_1414cf110::~Holder_1414cf110();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1414cf110

// @f4 0x1414d0380
// hkArrayBase<hkBlockStreamBase::Block *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0390 {
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};

struct PointerArray
{
    void** data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array clear and deallocate reference.
void PointerArray::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(*data));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0390

// @f4 0x1414d03e0
// hkArrayBase<hkTaskGraph::Dependency>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d03f0 {
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};

struct FloatArray
{
    float* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};

// src: New Vegas Havok array clear and deallocate reference.
void FloatArray::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(*data));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d03f0

// @f4 0x1414d0440
// hkArrayBase<hkTaskGraph::TaskInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0450 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void ReleaseMemory();
    virtual void GetClass();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct
        {
            uint32_t references : 16;
            uint32_t ownership : 16;
        };
    } state;

    void Release()
    {
        if (state.ownership)
        {
            long expected;
            long desired;
            do
            {
                expected = state.word;
                desired = (expected & ~0xffffL) | ((expected - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&state.word, desired, expected) != expected);

            if (!static_cast<uint16_t>(desired))
                DeleteThis();
        }
    }
};

struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* storage, uint32_t bytes);
};

struct ObjectEntry
{
    ReferencedObject* object;
    uint64_t userData;
};

struct ObjectArray
{
    ObjectEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_3(Allocator* allocator);
};

void ObjectArray::hkArrayBase_clearAndDeallocate_3(Allocator* allocator)
{
    int64_t index = count - 1;
    if (index >= 0)
    {
        ObjectEntry* entry = entries + index;
        do
        {
            ReferencedObject* object = entry->object;
            if (object)
                object->Release();
            entry->object = 0;
            --entry;
        } while (--index >= 0);
    }
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
        allocator->Free(entries, (capacity & 0x3fffffff) * sizeof(ObjectEntry));
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414d0450

// @f4 0x1414d0510
// hkArrayBase<hkMassElement>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0520 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_4(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_4(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_1414d0520

// @f4 0x1414d0560
// hkArrayBase<hknpBodyIdPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0570 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_5(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_5(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0570

// @f4 0x1414d0620
// hkArrayBase<hknpSolverSumVelocity>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0630 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_7(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_7(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0630

// @f4 0x1414d0680
// hkArrayBase<hknpSolverVelocity>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0690 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_8(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_8(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0690

// @f4 0x1414d0ac0
// hkArrayBase<hknpBodyIdPair>::_expandBy   hkarray.inl:351
namespace f4m_1414d0ad0 {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace f4m_1414d0ad0

// @f4 0x1414d0b30
// hkArrayBase<hkTaskGraph::TaskInfo>::_expandOne   hkarray.inl:361
namespace f4m_1414d0b40 {
struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_1414d0b40

// @f4 0x1414d2200
// hkArrayBase<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::_pushBack   hkarray.inl:274
namespace f4m_1414d2210 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef unsigned int Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1414d2210

// @f4 0x1414d2340
// hkArrayBase<hknpDeactivationState>::_reserve   hkarray.inl:76
namespace f4m_1414d2350 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d2350

// @f4 0x1414d23e0
// hkArrayBase<hknpSolverSumVelocity>::_reserve   hkarray.inl:76
namespace f4m_1414d23f0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d23f0

// @f4 0x1414d2430
// hkArrayBase<hknpSolverVelocity>::_reserve   hkarray.inl:76
namespace f4m_1414d2440 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_4(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d2440

// @f4 0x1414d2480
// hkArrayBase<hknpDeactivationState>::_setSize   hkarray.inl:310
namespace f4m_1414d2490 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_setSize(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1414d2490

// @f4 0x1414d29e0
// hkArrayBase<hkBlockStreamBase::Block *>::clear   hkarray.inl:90
namespace f4m_1414d29f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d29f0

// @f4 0x1414d29f0
// hkArrayBase<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::clear   hkarray.inl:90
namespace f4m_1414d2a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_2(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d2a00

// @f4 0x1414d2a00
// hkArrayBase<hkTaskGraph::Dependency>::clear   hkarray.inl:90
namespace f4m_1414d2a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_3(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d2a10

// @f4 0x1414d2a10
// hkArrayBase<hkTaskGraph::TaskInfo>::clear   hkarray.inl:90
namespace f4m_1414d2a20 {
// src: PC_PDB_2019 0x1414d2a20
class hkReferencedObject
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

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	~hkRefPtr()
	{
		if (m_pntr != 0)
			m_pntr->removeReference();
	}
};

namespace hkTaskGraph
{
	struct TaskInfo
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~TaskInfo()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1414d2a20
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkTaskGraph::TaskInfo>;
}   // namespace f4m_1414d2a20

// @f4 0x1414d2b50
// hkArray<hkBlockStreamBase::Block *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2b60 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1414d2b60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1414d2b60 hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1414d2b60 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate(PointerArray_1414d2b60* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1414d2b60* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414d2b60

// @f4 0x1414d2bb0
// hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2bc0 {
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
void hkArray_clearAndDeallocate_2(ValueBuffer* buffer)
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
}   // namespace f4m_1414d2bc0

// @f4 0x1414d2c10
// hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2c20 {
// A task held by a graph entry.  The fourth virtual function (vtable slot 3)
// runs when the last reference is released; the two 16-bit counters share one
// 32-bit word.
struct hkTask {
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void onReleased();

    void removeReference() {
        if (m_activeCount == 0) {
            return;
        }
        uint32_t* word = reinterpret_cast<uint32_t*>(&m_refCount);
        for (;;) {
            uint32_t oldWord = *word;
            uint32_t newWord = (oldWord & 0xFFFF0000u) | ((oldWord - 1) & 0xFFFFu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(word), (long)newWord, (long)oldWord) == (long)oldWord) {
                if (static_cast<uint16_t>(newWord) == 0) {
                    onReleased();
                }
                break;
            }
        }
    }

    uint16_t m_refCount;
    uint16_t m_activeCount;
};

struct hkTaskInfo {
    hkTask* m_task;
    void* m_owner;
};

// The heap allocator singleton the graph arrays are bound to.
class hkContainerHeapAllocator {
public:
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void fn3();
    virtual void deallocate(void* memory, int bytes);
    virtual void fn5();
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray {
    hkTaskInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_3(hkArray* array) {
    hkTaskInfo* data = array->m_data;
    for (int i = array->m_size - 1; i >= 0; --i) {
        hkTaskInfo* info = &data[i];
        if (info->m_task != 0) {
            info->m_task->removeReference();
        }
        info->m_task = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.deallocate(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_1414d2c20

// @f4 0x1414d2ce0
// hkArray<hkMassElement,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2cf0 {
// src: PC_PDB_2019 0x0x1414d2cf0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_1414d2cf0
{
	char m_pad[144];
};

template <typename T, typename A>
class hkArray_1414d2cf0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_1414d2cf0<T, A>::clearAndDeallocate()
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
template void hkArray_1414d2cf0<Elem_1414d2cf0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2cf0

// @f4 0x1414d2d40
// hkArray<hknpBodyId,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2d50 {
// src: PC_PDB_2019 0x0x1414d2d50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_1414d2d50
{
	char m_pad[4];
};

template <typename T, typename A>
class hkArray_1414d2d50
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_1414d2d50<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_1414d2d50<Elem_1414d2d50, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2d50

// @f4 0x1414d2da0
// hkArray<hknpBodyIdPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2db0 {
// src: PC_PDB_2019 0x1414d2db0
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

struct BodyIdPair_1414d2db0
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<BodyIdPair_1414d2db0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2db0

// @f4 0x1414d2e60
// hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2e70 {
// src: PC_PDB_2019 0x1414d2e70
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

class hknpSolverSumVelocity
{
	char m_pad[32];
};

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

// src: PC_PDB_2019 0x1414d2e70
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

// src: PC_PDB_2019 0x1414d2e70
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template void hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2e70

// @f4 0x1414d2ec0
// hkArray<hknpSolverVelocity,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2ed0 {
// src: PC_PDB_2019 0x1414d2ed0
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

class hknpSolverVelocity
{
	char m_pad[32];
};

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

// src: PC_PDB_2019 0x1414d2ed0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

// src: PC_PDB_2019 0x1414d2ed0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2ed0

// @f4 0x1414d33d0
// hkArray<hknpBodyIdPair,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_1414d33e0 {
// hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::expandBy
// src: PDB 1.10.155 0x1414d33e0

struct hknpBodyIdPair
{
    uint32_t bodyId;
    uint32_t pad;
};

class hkMemoryAllocator;

// Returned by value through a hidden pointer, as the original's call site shows.
struct hkResult
{
    hkResult() {}
    hkResult(const hkResult&) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray
{
    hknpBodyIdPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hknpBodyIdPair* hkArray_expandBy(hkArray* array, int n)
{
    int oldSize = array->m_size;
    int newSize = oldSize + n;
    if ((array->m_capacityAndFlags & 0x3FFFFFFF) < newSize)
    {
        int grown = (array->m_capacityAndFlags & 0x3FFFFFFF) * 2;
        if (newSize < grown)
            newSize = grown;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, array, newSize, sizeof(hknpBodyIdPair));
    }
    array->m_size += n;
    return array->m_data + oldSize;
}
}   // namespace f4m_1414d33e0

// @f4 0x1414d3440
// hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414d3450 {
class Object_1414d2b60;

struct PairEntry_1414d3450
{
    void* unk00;
    uint64_t unk08;
};

struct PairEntryArray_1414d3450
{
    PairEntry_1414d3450* data;
    int32_t size;
    uint32_t flags;
};

extern Object_1414d2b60 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, PairEntryArray_1414d3450* array, uint32_t count);

PairEntry_1414d3450* hkArray_expandOne(PairEntryArray_1414d3450* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    PairEntry_1414d3450* entry = array->data + array->size;
    if (entry != 0)
        entry->unk00 = 0;

    return array->data + array->size++;
}
}   // namespace f4m_1414d3450

// @f4 0x1414d4340
// hkArrayBase<hkTaskGraph::TaskInfo>::getSize   hkarray.inl:41
namespace f4m_1414d4350 {
// src: PC_PDB_2019 0x1414d4350  hkArrayBase<hknpDeactivationState>::hkArrayBase_getSize_3
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_3() const;
};

int hkArrayBase::hkArrayBase_getSize_3() const
{
    return size;
}
}   // namespace f4m_1414d4350

// @f4 0x1414d4350
// hkArrayBase<hknpSolverData::ThreadData>::getSize   hkarray.inl:41
namespace f4m_1414d4360 {
// src: PC_PDB_2019 0x1414d4360  int hkArrayBase<hknpSolverData::ThreadData>::hkArrayBase_getSize_4() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_4() const;
};

int hkArrayBase::hkArrayBase_getSize_4() const
{
    return size;
}
}   // namespace f4m_1414d4360

// @f4 0x1414d4360
// hkArrayBase<hknpDeactivationState>::getSize   hkarray.inl:41
namespace f4m_1414d4370 {
// src: PC_PDB_2019 0x1414d4370  int hkArrayBase<hkBlockStreamBase::Range>::hkArrayBase_getSize_5() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_5() const;
};

int hkArrayBase::hkArrayBase_getSize_5() const
{
    return size;
}
}   // namespace f4m_1414d4370

// @f4 0x1414d4370
// hkArrayBase<hkBlockStreamBase::LinkedRange>::getSize   hkarray.inl:41
namespace f4m_1414d4380 {
// src: PC_PDB_2019 0x1414d4380  int hkArrayBase<hkBlockStreamBase::LinkedRange>::hkArrayBase_getSize_6() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_6() const;
};

int hkArrayBase::hkArrayBase_getSize_6() const
{
    return size;
}
}   // namespace f4m_1414d4380

// @f4 0x1414d4380
// hkArrayBase<hkBlockStreamBase::Range>::getSize   hkarray.inl:41
namespace f4m_1414d4390 {
// src: PC_PDB_2019 0x1414d4390  
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_7() const;
};

int hkArrayBase::hkArrayBase_getSize_7() const
{
    return size;
}
}   // namespace f4m_1414d4390

// @f4 0x1414d4390
// hkArrayBase<hknpBody>::getSize   hkarray.inl:41
namespace f4m_1414d43a0 {
// src: PC_PDB_2019 0x1414d43a0  int hkArrayBase<hkBlockStreamBase::Range>::hkArrayBase_getSize_8() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_8() const;
};

int hkArrayBase::hkArrayBase_getSize_8() const
{
    return size;
}
}   // namespace f4m_1414d43a0

// @f4 0x1414d4430
// hkArrayBase<hkTaskGraph::TaskInfo>::isEmpty   hkarray.inl:59
namespace f4m_1414d4440 {
// src: reasoned layout: a count at +8
struct Counted_1414d4440 {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result (a second instantiation). Name unknown.
bool* hkArrayBase_isEmpty_2(const Counted_1414d4440* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace f4m_1414d4440

// @f4 0x1414d44c0
// hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>::isValid   hkhandle.h:75
namespace f4m_1414d44d0 {
bool hkHandle_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44d0

// @f4 0x1414d44d0
// hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>::isValid   hkhandle.h:75
namespace f4m_1414d44e0 {
bool hkHandle_isValid_2(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44e0

// @f4 0x1414d44e0
// hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant>::isValid   hkhandle.h:75
namespace f4m_1414d44f0 {
bool hkHandle_isValid_3(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44f0

// @f4 0x1414d45c0
// hkFlags<enum hknpConstraint::FlagsEnum,unsigned char>::noneIsSet   hkbasetypes.h:807
namespace f4m_1414d45d0 {
// Whether none of the bits in a_mask are set in the flag byte, as a 32-bit 0 or 1.
int hkFlags_noneIsSet(const unsigned char* a_flags, unsigned char a_mask)
{
	return (*a_flags & a_mask) == 0;
}
}   // namespace f4m_1414d45d0

// @f4 0x1414d45e0
// hkFlags<enum hknpConstraint::FlagsEnum,unsigned char>::orWith   hkbasetypes.h:799
namespace f4m_1414d45f0 {
// src: reasoned; adds a set of bits to a flag byte.
void hkFlags_orWith(uint8_t* flags, uint8_t bits)
{
    *flags |= bits;
}
}   // namespace f4m_1414d45f0

// @f4 0x1414d4630
// hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1414d4640 {
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Element { uint32_t value; };
struct ArrayStorage
{
    Element* data;
    int size;
    int capacityAndFlags;
};

void hkArray_pushBack(ArrayStorage& array, const Element& item)
{
    if (array.size == (array.capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &array, sizeof(Element));
    }
    std::copy_n(&item, 1, array.data + array.size);
    ++array.size;
}
}   // namespace f4m_1414d4640

// @f4 0x1414d47f0
// hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414d4800 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d4800

// @f4 0x1414d4850
// hkArray<hknpSolverVelocity,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414d4860 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_2(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d4860

// @f4 0x1414d4950
// hkRefPtr<hknpBodyQualityLibrary>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1414d4960 {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. The object is an intrusively reference-counted node: a 16-bit count
// packed next to a 16-bit flag word, released through its vtable when the count drops to zero.
class RefCountedObject {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. A single-owner handle that releases the object it used to point at.
class RefCountedHandle {
public:
    void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject* object);

    RefCountedObject* m_ptr;
};

void RefCountedHandle::hkRefPtr_setAndDontIncrementRefCount(RefCountedObject* object)
{
    RefCountedObject* old = m_ptr;
    if (old && old != object && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = object;
}
}   // namespace f4m_1414d4960

// @f4 0x1414d49c0
// hkRefPtr<hknpMaterialLibrary>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1414d49d0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1414d49d0

// @f4 0x1414d4a30
// hkRefPtr<hknpMotionPropertiesLibrary>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1414d4a40 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_3(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1414d4a40

// @f4 0x1414d4ad0
// hkArray<hknpDeactivationState,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1414d4ae0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1414d4ae0

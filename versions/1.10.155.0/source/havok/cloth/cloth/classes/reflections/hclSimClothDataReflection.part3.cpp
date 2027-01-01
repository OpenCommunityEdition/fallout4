#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141e00320
// hkArray<hclConstraintSet const *,hkContainerHeapAllocator>::~hkArray<hclConstraintSet const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e00330 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e00330

// @f4 0x141e00380
// hkArray<hclSimClothPose const *,hkContainerHeapAllocator>::~hkArray<hclSimClothPose const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e00390 {
struct TargetArray {
    void* data;
    uint32_t unused;
    int32_t count;
};

struct AllocFunctor {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Release(void* block, uint32_t byteCount) = 0;
};

extern char hkContainerHeapAllocator_s_alloc[8];

void hkArray_dtor_2(TargetArray* array)
{
    int32_t count = array->count;
    array->unused = 0;

    if (count >= 0) {
        reinterpret_cast<AllocFunctor&>(hkContainerHeapAllocator_s_alloc).Release(array->data, ((uint32_t)count & 0x3fffffff) * 8);
        array->data = 0;
        array->count = (int32_t)0x80000000;
    } else {
        array->data = 0;
        array->count = (int32_t)0x80000000;
    }
}
}   // namespace f4m_141e00390

// @f4 0x141e003e0
// hkArray<hclSimClothData::CollidablePinchingData,hkContainerHeapAllocator>::~hkArray<hclSimClothData::CollidablePinchingData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e003f0 {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_3();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_3()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 8u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e003f0

// @f4 0x141e00440
// hkArray<hclSimClothData::ParticleData,hkContainerHeapAllocator>::~hkArray<hclSimClothData::ParticleData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e00450 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e00450

// @f4 0x141e00710
// hkArrayBase<hclConstraintSet const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e00720 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e00720

// @f4 0x141e00770
// hkArrayBase<hclSimClothPose const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e00780 {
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
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e00780

// @f4 0x141e007d0
// hkArrayBase<hclSimClothData::CollidablePinchingData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e007e0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e007e0

// @f4 0x141e00830
// hkArrayBase<hclSimClothData::ParticleData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e00840 {
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_4(ArrayStorage* array, MemoryAllocator* allocator)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
        allocator->BufferFree(array->entries, (capacityAndFlags & 0x3fffffff) * 16);

    array->entries = 0;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e00840

// @f4 0x141e008d0
// hkArray<hclConstraintSet const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e008e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e008e0

// @f4 0x141e00930
// hkArray<hclSimClothPose const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e00940 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e00940

// @f4 0x141e00990
// hkArray<hclSimClothData::CollidablePinchingData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e009a0 {
// The engine's memory manager virtual table; Deallocate is its fifth slot.  src: reasoned name
struct MemoryManagerVtbl {
    void (*unknown00)();  // 0x00
    void (*unknown08)();  // 0x08
    void (*unknown10)();  // 0x10
    void (*unknown18)();  // 0x18
    void (*Deallocate)(void* self, void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];  // the memory manager object (its vtable pointer comes first)

// A heap block with its element count and a capacity whose top bit marks an owned block.  src: reasoned name
struct Buffer {
    void* data;        // 0x00
    int32_t count;     // 0x08
    int32_t capacity;  // 0x0c
};

// Releases the block when the capacity says it is owned.  src: reasoned name
void Buffer_Clear(Buffer* self)
{
    self->count = 0;
    if (self->capacity >= 0) {
        uint32_t elements = (uint32_t)self->capacity & 0x3fffffff;
        (*(MemoryManagerVtbl**)hkContainerHeapAllocator_s_alloc)->Deallocate(hkContainerHeapAllocator_s_alloc, self->data, elements * 8);
        self->data = NULL;
        self->capacity = (int32_t)0x80000000u;
        return;
    }
    self->data = NULL;
    self->capacity = (int32_t)0x80000000u;
}
}   // namespace f4m_141e009a0

// @f4 0x141e009f0
// hkArray<hclSimClothData::ParticleData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e00a00 {
struct Allocator_141e00a00
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern Allocator_141e00a00 hkContainerHeapAllocator_s_alloc;

inline Allocator_141e00a00& GetAllocator_141e00a00()
{
    return hkContainerHeapAllocator_s_alloc;
}

// An array of 16-byte items.
struct Array_141e00a00
{
    void hkArray_clearAndDeallocate_3();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Empties the array and frees its storage.
void Array_141e00a00::hkArray_clearAndDeallocate_3()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator_141e00a00().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 16);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e00a00

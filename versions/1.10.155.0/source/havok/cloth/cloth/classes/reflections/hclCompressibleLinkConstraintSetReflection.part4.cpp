#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa490
// hkArray<hclCompressibleLinkConstraintSet::Link,hkContainerHeapAllocator>::~hkArray<hclCompressibleLinkConstraintSet::Link,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfa4a0 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfa4a0

// @f4 0x141dfa500
// hclCompressibleLinkConstraintSet::~hclCompressibleLinkConstraintSet
namespace f4m_141dfa510 {
// The engine's shared allocator singleton and its free entry (vtable slot 4).
// src: reasoned name
struct AllocatorVtbl {
    void* m_slots[4];
    void (*Free)(void* self, void* data, uint32_t bytes);  // 0x20
};

struct Allocator {
    AllocatorVtbl* m_vtbl;  // +0x00
};

extern "C" Allocator hkContainerHeapAllocator_s_alloc;

// Frees the shared data of the container.  src: reasoned name
extern "C" void hclConstraintSet_dtor(void* container);

// The small container: element block, size and the packed capacity word.
// src: reasoned name
struct SmallContainer {
    uint8_t m_pad00[0x20];
    void* m_pData;        // +0x20
    uint32_t m_size28;    // +0x28
    uint32_t m_capacity2c;  // +0x2c (sign bit: inline storage)
};

// Frees the heap block and resets the container to its inline state.
// src: reasoned name
void ClearSmallContainer(SmallContainer* self)
{
    self->m_size28 = 0;

    if ((int32_t)self->m_capacity2c >= 0)
        hkContainerHeapAllocator_s_alloc.m_vtbl->Free(&hkContainerHeapAllocator_s_alloc, self->m_pData,
                                   (uint32_t)(self->m_capacity2c & 0x3FFFFFFF) * 16);

    self->m_pData = NULL;
    self->m_capacity2c = 0x80000000;

    hclConstraintSet_dtor(self);
}
}   // namespace f4m_141dfa510

// @f4 0x141dfa570
// hclCompressibleLinkConstraintSet::operator delete   hclcompressiblelinkconstraintset.h:30
namespace f4m_141dfa580 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclCompressibleLinkConstraintSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfa580

// @f4 0x141dfa660
// hkArrayBase<hclCompressibleLinkConstraintSet::Link>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfa670 {
struct ArrayAllocator
{
    virtual void Destroy();
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void FreeBuffer(void* buffer, uint32_t bytes);
    virtual void Free(void* buffer, uint32_t bytes);
};

struct BlockArray
{
    void* entries;
    uint32_t count;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(ArrayAllocator* allocator);
};

void BlockArray::hkArrayBase_clearAndDeallocate(ArrayAllocator* allocator)
{
    int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
        allocator->Free(entries, (capacity & 0x3fffffffu) * 16u);
    entries = 0;
    capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141dfa670

// @f4 0x141dfa6d0
// hkArray<hclCompressibleLinkConstraintSet::Link,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfa6e0 {
struct ArrayAllocator
{
    virtual void Reserve();
    virtual void Commit();
    virtual void Allocate();
    virtual void Reallocate();
    virtual void Free(void* memory, uint32_t bytes);
};

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct InlineArrayStorage
{
    void* entries;
    uint32_t count;
    int32_t capacityAndFlags;
};

void hkArray_clearAndDeallocate(InlineArrayStorage* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
    {
        ArrayAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Free(array->entries, (static_cast<uint32_t>(capacityAndFlags) & 0x3fffffffu) * 16u);
    }
    array->entries = 0;
    array->capacityAndFlags = INT_MIN;
}
}   // namespace f4m_141dfa6e0

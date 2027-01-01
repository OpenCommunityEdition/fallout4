#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfc7e0
// hkArray<hclMeshMeshDeformOperator::TriangleVertexPair,hkContainerHeapAllocator>::~hkArray<hclMeshMeshDeformOperator::TriangleVertexPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfc7f0 {
// The heap allocator of Havok containers.
struct ContainerAllocator_141dfc7f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator_141dfc7f0 hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator_141dfc7f0& GetAllocator_141dfc7f0()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A Havok-style array of 0x30-byte items: capacityAndFlags is negative when the storage is not owned.
struct Array_141dfc7f0
{
    void hkArray_dtor();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Empties the array and frees its storage.
void Array_141dfc7f0::hkArray_dtor()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator_141dfc7f0().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 0x30);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfc7f0

// @f4 0x141dfc950
// hclMeshMeshDeformOperator::operator delete   hclmeshmeshdeformoperator.h:27
namespace f4m_141dfc960 {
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
void hclMeshMeshDeformOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfc960

// @f4 0x141dfca00
// hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfca10 {
struct HavokAllocator;
struct HavokAllocatorDispatch
{
    void (*allocatorMethods[4])();
    void (*freeBlock)(HavokAllocator*, void* memory, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

struct HavokBuffer
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate(HavokBuffer* buffer, HavokAllocator* allocator)
{
    buffer->size = 0;
    const int32_t capacityAndFlags = buffer->capacityAndFlags;
    if (capacityAndFlags >= 0)
    {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        allocator->dispatch->freeBlock(allocator, buffer->data, capacity * 0x30);
    }
    buffer->data = 0;
    buffer->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141dfca10

// @f4 0x141dfca60
// hkArray<hclMeshMeshDeformOperator::TriangleVertexPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfca70 {
struct PhysicsBufferEntry
{
    float transform[3][4];
};

struct PhysicsBuffer
{
    PhysicsBufferEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct PhysicsAllocator;
struct PhysicsAllocatorDispatch
{
    void (*precedingMethods[4])();
    void (*FreeBlock)(PhysicsAllocator* allocator, void* allocation, int32_t byteCount);
};

struct PhysicsAllocator
{
    const PhysicsAllocatorDispatch* dispatch;
};

extern PhysicsAllocator hkContainerHeapAllocator_s_alloc;

void hkArray_clearAndDeallocate(PhysicsBuffer* buffer)
{
    const int32_t capacityAndFlags = buffer->capacityAndFlags;
    buffer->count = 0;
    if (capacityAndFlags >= 0)
    {
        PhysicsAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->dispatch->FreeBlock(
            allocator, buffer->entries, (capacityAndFlags & 0x3fffffff) * sizeof(PhysicsBufferEntry));
    }
    buffer->entries = 0;
    buffer->capacityAndFlags = INT_MIN;
}
}   // namespace f4m_141dfca70

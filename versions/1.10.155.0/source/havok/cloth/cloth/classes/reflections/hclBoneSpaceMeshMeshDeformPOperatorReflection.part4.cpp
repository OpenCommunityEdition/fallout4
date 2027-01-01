#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df74e0
// hkArray<hclBoneSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df74f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df74f0

// @f4 0x141df7540
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df7550 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df7550

// @f4 0x141df75d0
// hclBoneSpaceMeshMeshDeformPOperator::operator delete   hclbonespacemeshmeshdeformpoperator.h:21
namespace f4m_141df75e0 {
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
void hclBoneSpaceMeshMeshDeformPOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df75e0

// @f4 0x141df7680
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df7690 {
struct Element256
{
    unsigned char unknown000[0x100];
};

class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate(MemoryAllocator& allocator);

    Element256* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element256));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_141df7690

// @f4 0x141df76e0
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df76f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_2(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df76f0

// @f4 0x141df7760
// hkArray<hclBoneSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df7770 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df7770

// @f4 0x141df77c0
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df77d0 {
struct PhysicsArrayEntry;
struct HavokHeap;

struct HeapDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* freeBuffer;
    void (*releaseArray)(HavokHeap* heap, void* storage, int32_t bytes);
};

struct HavokHeap
{
    const HeapDispatch* dispatch;

    void ReleaseArray(void* storage, int32_t bytes)
    {
        dispatch->releaseArray(this, storage, bytes);
    }
};

extern HavokHeap hkContainerHeapAllocator_s_alloc;

struct PhysicsArray
{
    PhysicsArrayEntry* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_2();
};

void PhysicsArray::hkArray_clearAndDeallocate_2()
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        const int32_t elementBytes = 256;
        hkContainerHeapAllocator_s_alloc.ReleaseArray(data, (capacity & 0x3fffffff) * elementBytes);
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df77d0

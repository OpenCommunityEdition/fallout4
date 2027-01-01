#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e02f80
// hkArray<hclStretchLinkConstraintSet::Link,hkContainerHeapAllocator>::~hkArray<hclStretchLinkConstraintSet::Link,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e02f90 {
// hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::~hkArray  // src: PDB 1.10.155
// Frees the backing block (if owned) and returns the array to its empty state.

// The heap allocator singleton; its first member is its vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator {
    void* vtable;
};
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// An hkArray of 12-byte elements.  // src: PDB 1.10.155
struct hclStretchLinkConstraintSet_LinkArray {
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

// bufFree(allocator, data, byteCount) is vtable slot 4 (offset 0x20).
typedef void (*BufFreeFn)(void* allocator, void* data, uint32_t byteCount);

void hkArray_dtor(hclStretchLinkConstraintSet_LinkArray* array)
{
    int capacity = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacity >= 0) {
        ((BufFreeFn*)hkContainerHeapAllocator_s_alloc.vtable)[4](&hkContainerHeapAllocator_s_alloc, array->m_data, 12u * (capacity & 0x3FFFFFFF));
        array->m_data = nullptr;
        array->m_capacityAndFlags = (int)0x80000000;
    } else {
        array->m_data = nullptr;
        array->m_capacityAndFlags = (int)0x80000000;
    }
}
}   // namespace f4m_141e02f90

// @f4 0x141e02ff0
// hclStretchLinkConstraintSet::~hclStretchLinkConstraintSet
namespace f4m_141e03000 {
extern "C" void hclConstraintSet_dtor(void* self);
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls_141e022e0 {
    uint8_t unk00[0x20];
    void* data;
    uint32_t size;
    int32_t capacity;
};

extern "C" void hclStretchLinkConstraintSet_dtor(Cls_141e022e0* self)
{
    int32_t cap = self->capacity;
    self->size = 0;
    if (cap >= 0) {
        void* data = self->data;
        uint32_t count = static_cast<uint32_t>(cap & 0x3FFFFFFF);
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&hkContainerHeapAllocator_s_alloc, data, count * 12);
    }
    self->data = nullptr;
    self->capacity = static_cast<int32_t>(0x80000000U);
    hclConstraintSet_dtor(self);
}
}   // namespace f4m_141e03000

// @f4 0x141e03060
// hclStretchLinkConstraintSet::operator delete   hclstretchlinkconstraintset.h:28
namespace f4m_141e03070 {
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
void hclStretchLinkConstraintSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03070

// @f4 0x141e03150
// hkArrayBase<hclStretchLinkConstraintSet::Link>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e03160 {
// Allocator interface that frees a block of a known size.
class SizedBlockAllocator {
public:
    virtual ~SizedBlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void* Reallocate(void* block, uint32_t oldSize, uint32_t newSize);
    virtual void Unknown3();
    virtual void Deallocate(void* block, uint32_t size);
};

struct Point3Element {
    float x;
    float y;
    float z;
};

// An array of 12-byte elements; the capacity's top bit marks storage the array does not own.
struct Point3Array {
    Point3Element* data;
    uint32_t size;
    uint32_t capacity;
};

// src: reasoned name (empties the array and returns an owned block to the allocator)
void Point3Array_Free(Point3Array* array, SizedBlockAllocator* allocator)
{
    array->size = 0;
    if (!(array->capacity & 0x80000000)) {
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * sizeof(Point3Element));
    }
    array->data = nullptr;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141e03160

// @f4 0x141e031b0
// hkArray<hclStretchLinkConstraintSet::Link,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e031c0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e031c0

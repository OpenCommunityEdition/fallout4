#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df6be0
// hkArray<hclBoneSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df6bf0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6bf0

// @f4 0x141df6c40
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df6c50 {
typedef void (*BufFreeFn_141df6c50)(void* self, void* p, int numBytes);
struct HeapAllocator_141df6c50 { BufFreeFn_141df6c50* vtable; };
extern HeapAllocator_141df6c50 hkContainerHeapAllocator_s_alloc;
struct hkArray1024_141df6c50 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024_141df6c50::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) hkContainerHeapAllocator_s_alloc.vtable[4](&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace f4m_141df6c50

// @f4 0x141df6cd0
// hclBoneSpaceMeshMeshDeformPNTBOperator::operator delete   hclbonespacemeshmeshdeformpntboperator.h:21
namespace f4m_141df6ce0 {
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
void hclBoneSpaceMeshMeshDeformPNTBOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df6ce0

// @f4 0x141df6d80
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df6d90 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hclBoneSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockPNTB {
        uint8_t data[0x280];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockPNTB)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df6d90

// @f4 0x141df6dd0
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df6de0 {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element
{
    unsigned char unknown000[0x400];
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

    Element* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
    {
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace f4m_141df6de0

// @f4 0x141df6e50
// hkArray<hclBoneSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df6e60 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6e60

// @f4 0x141df6eb0
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df6ec0 {
typedef void (*BufFreeFn_141df6ec0)(void* self, void* p, int numBytes);
struct HeapAllocator_141df6ec0 { BufFreeFn_141df6ec0* vtable; };
extern HeapAllocator_141df6ec0 hkContainerHeapAllocator_s_alloc;
struct hkArray1024_141df6ec0 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024_141df6ec0::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) hkContainerHeapAllocator_s_alloc.vtable[4](&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace f4m_141df6ec0

#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df48c0
// hkArray<hclBendLinkConstraintSetMx::Batch,hkContainerHeapAllocator>::~hkArray<hclBendLinkConstraintSetMx::Batch,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df48d0 {
struct _141df48d0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141df48d0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141df48d0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141df48d0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x1c0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141df48d0

// @f4 0x141df4930
// hkArray<hclBendLinkConstraintSetMx::Single,hkContainerHeapAllocator>::~hkArray<hclBendLinkConstraintSetMx::Single,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df4940 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 28);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df4940

// @f4 0x141df49b0
// hclBendLinkConstraintSetMx::~hclBendLinkConstraintSetMx
namespace f4m_141df49c0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct Object{void* field00;void* field08;void* field10;void* field18;ArrayStorage first;ArrayStorage second;void hclConstraintSet_dtor();void hclBendLinkConstraintSetMx_dtor();};void Object::hclBendLinkConstraintSetMx_dtor(){second.release(28);first.release(448);hclConstraintSet_dtor();}
}   // namespace f4m_141df49c0

// @f4 0x141df4a60
// hclBendLinkConstraintSetMx::operator delete   hclbendlinkconstraintsetmx.h:32
namespace f4m_141df4a70 {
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
void hclBendLinkConstraintSetMx_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df4a70

// @f4 0x141df4b10
// hkArrayBase<hclBendLinkConstraintSetMx::Batch>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df4b20 {
// Allocator interface; only the buffer free (slot 4) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// 0x1C0-byte array element.
struct LargeElement
{
    uint8_t bytes[0x1c0];
};

// Array whose capacity word keeps flag bits at the top; bit 31 means the storage is not owned.
struct LargeElementArray
{
    LargeElement* data;
    int size;                  // 0x08
    int capacityAndFlags;      // 0x0c

    void hkArrayBase_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// Empties the array and frees owned storage, leaving it with no buffer.
void LargeElementArray::hkArrayBase_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    size = 0;
    if (capacityAndFlags >= 0)
        allocator.bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(LargeElement));
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df4b20

// @f4 0x141df4b70
// hkArrayBase<hclBendLinkConstraintSetMx::Single>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df4b80 {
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

// src: RTTI (class key)
class hclBendLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Single {
        uint8_t data[0x1C];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBendLinkConstraintSetMx::Single>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBendLinkConstraintSetMx::Single)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df4b80

// @f4 0x141df4bf0
// hkArray<hclBendLinkConstraintSetMx::Batch,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df4c00 {
struct _141df4c00_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141df4c00_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141df4c00_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141df4c00_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x1c0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141df4c00

// @f4 0x141df4c60
// hkArray<hclBendLinkConstraintSetMx::Single,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df4c70 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 28);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df4c70

#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df44b0
// hkArray<hclBendLinkConstraintSet::Link,hkContainerHeapAllocator>::~hkArray<hclBendLinkConstraintSet::Link,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df44c0 {
// The engine's dynamic array storage, the layout Havok's containers use: a block
// pointer, an element count, and a word holding the capacity in its low 30 bits
// and two flags on top.  src: reasoned name (project symbol hkArrayStorage)
struct hkArrayStorage {
    void* data;                // +0x00
    int32_t size;              // +0x08
    int32_t capacityAndFlags;  // +0x0C

    void RemoveAll();
};

// The allocator interface the array releases its block through.
// src: RTTI (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void* blockRealloc(void* block, int32_t oldNumBytes, int32_t newNumBytes);
    virtual void blockAllocBatch(void** blocks, int32_t numBlocks, int32_t numBytes);
    virtual void blockFree(void* block, int32_t numBytes);
};

// The process-wide heap allocator, the object at this address.
// src: RTTI (hkContainerHeapAllocator::Allocator vtable)
class hkContainerHeapAllocatorAllocator : public hkMemoryAllocator {
};

extern hkContainerHeapAllocatorAllocator hkContainerHeapAllocator_s_alloc;

// Drops every element and releases the block the array owns.  The top flag bit
// marks storage the array did not allocate, which it only forgets.
// src: reasoned name (Havok hkArray removeAll)
void hkArrayStorage::RemoveAll()
{
    size = 0;
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
    if (capacityAndFlags >= 0)
        allocator.blockFree(data, (capacityAndFlags & 0x3FFFFFFF) * 20);
    data = 0;
    capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace f4m_141df44c0

// @f4 0x141df4520
// hclBendLinkConstraintSet::~hclBendLinkConstraintSet
namespace f4m_141df4530 {
extern "C" void hclConstraintSet_dtor(void* self);
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct FUN_141df4530_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" void hclBendLinkConstraintSet_dtor(FUN_141df4530_Struct* self)
{
    uint32_t flags = self->unk2c;
    self->unk28 = 0;
    if ((int32_t)flags >= 0) {
        void* data = self->unk20;
        uint32_t count = flags & 0x3FFFFFFF;
        void* vtable = *(void**)hkContainerHeapAllocator_s_alloc;
        uint32_t size = (count + count * 4) << 2;
        typedef void (*FUN_VTABLE_FREE)(void*, void*, uint32_t);
        FUN_VTABLE_FREE func = (FUN_VTABLE_FREE)(*(void**)((uint8_t*)vtable + 0x20));
        func(hkContainerHeapAllocator_s_alloc, data, size);
    }
    self->unk20 = nullptr;
    self->unk2c = 0x80000000;
    hclConstraintSet_dtor(self);
}
}   // namespace f4m_141df4530

// @f4 0x141df4590
// hclBendLinkConstraintSet::operator delete   hclbendlinkconstraintset.h:31
namespace f4m_141df45a0 {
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
void hclBendLinkConstraintSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df45a0

// @f4 0x141df4680
// hkArrayBase<hclBendLinkConstraintSet::Link>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df4690 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*20);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141df4690

// @f4 0x141df46e0
// hkArray<hclBendLinkConstraintSet::Link,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df46f0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df46f0

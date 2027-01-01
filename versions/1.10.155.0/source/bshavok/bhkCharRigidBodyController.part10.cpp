#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stddef.h>
#include "havok_base.h"

// @f4 0x141dccd20
// Find<hknpBody const *,ArrayEqualFunctor<hknpBody const *,hknpBody const *>,BSScrapArrayAllocator,hknpBody const *>   bstarrayalg.h:197
namespace f4m_141dccd30 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_141dccd30

// @f4 0x141dccd70
// Find<hknpBody const *,BSScrapArrayAllocator,hknpBody const *>   bstarrayalg.h:220
namespace f4m_141dccd80 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_141dccd80

// @f4 0x141dccdc0
// hkAllocateStack<hknpCharacterRigidBody::ContactPointInfo>   hkmemoryrouter.h:372
namespace f4m_141dccdd0 {
// hkAllocateStack_f: allocates space for a_count 64-byte blocks (rounded up to 128 bytes) from the
// current thread's bump allocator, falling back to the slow path when it does not fit.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadBumpAllocator
{
    unsigned char pad00[0x10];
    int limit;
    unsigned char pad14[0x4];
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ThreadBumpAllocator* a_allocator, int a_size);

void* hkAllocateStack_f(int a_count)
{
    ThreadBumpAllocator* allocator = static_cast<ThreadBumpAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int size = (a_count * 64 + 0x7f) & ~0x7f;
    char* block = allocator->cursor;
    char* next = block + size;
    if (size <= allocator->limit && next <= allocator->end) {
        allocator->cursor = next;
        return block;
    }
    return hkLifoAllocator_allocateFromNewSlab(allocator, size);
}
}   // namespace f4m_141dccdd0

// @f4 0x141dcce10
// hkDeallocateStack<hknpCharacterRigidBody::ContactPointInfo>   hkmemoryrouter.h:385
namespace f4m_141dcce20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ThreadScrapBlock
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* base;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkLifoAllocator_slowBlockFree(ThreadScrapBlock* block, void* mem, int size);

void hkDeallocateStack_f(void* mem, int count)
{
    int size = (count * 64 + 127) & ~127;
    ThreadScrapBlock* block = (ThreadScrapBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 15) & ~15;
    if (size <= block->maxSize && (char*)mem + aligned == block->top && block->base != mem)
    {
        block->top = (char*)mem;
        return;
    }
    hkLifoAllocator_slowBlockFree(block, mem, aligned);
}
}   // namespace f4m_141dcce20

// @f4 0x141dcd1b0
// hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>::~hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>   hklocalarray.h:54
namespace f4m_141dcd1c0 {
struct SolverBlock
{
    float coefficients[16];
};

struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct SolverBuffer
{
    SolverBlock* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    SolverBlock* scratchBlocks;
    int32_t scratchCount;

    void hkLocalArray_dtor();
};

void SolverBuffer::hkLocalArray_dtor()
{
    SolverBlock* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(SolverBlock)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        hkLifoAllocator_slowBlockFree(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(SolverBlock));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dcd1c0

// @f4 0x141dcd340
// hknpCharacterRigidBodyListener::operator delete   hknpcharacterrigidbodylistener.h:24
namespace f4m_141dcd350 {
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
void hknpCharacterRigidBodyListener_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dcd350

// @f4 0x141dcd680
// BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dcd690 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char DAT_142c6b140[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c6b140;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x30);
    return result2;
}
}   // namespace f4m_141dcd690

// @f4 0x141dcd9a0
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::end   hkarray.inl:474
namespace f4m_141dcd9b0 {
struct Item_141dcd9b0 {
    char bytes[0x40];
};

struct Array_141dcd9b0 {
    Item_141dcd9b0* data;
    int size;
};

// Returns the end of the array of 0x40-byte items (the address just past its last item).
Item_141dcd9b0* hkArrayBase_end(const Array_141dcd9b0* array)
{
    return array->data + array->size;
}
}   // namespace f4m_141dcd9b0

// @f4 0x141dcd9b0
// hknpCharacterRigidBodyListener::filterContactPoint   hknpcharacterrigidbodylistener.h:31
namespace f4m_141dcd9c0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpCharacterRigidBodyListener_filterContactPoint()
{
    return 1;
}
}   // namespace f4m_141dcd9c0

// @f4 0x141dcda70
// hknpCharacterRigidBodyListener::onPostCollide   hknpcharacterrigidbodylistener.h:41
namespace f4m_141dcda80 {
// Empty stub: returns immediately without touching any state.
void hknpCharacterRigidBodyListener_onPostCollide() {
}
}   // namespace f4m_141dcda80

// @f4 0x141dcda80
// hknpCharacterRigidBodyListener::onPostSolve   hknpcharacterrigidbodylistener.h:45
namespace f4m_141dcda90 {
// Empty stub: returns immediately without touching any state.
void hknpCharacterRigidBodyListener_onPostSolve() {
}
}   // namespace f4m_141dcda90

// @f4 0x141dcdad0
// hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>::wasReallocated   hklocalarray.h:48
namespace f4m_141dcdae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkLocalArray_wasReallocated(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace f4m_141dcdae0

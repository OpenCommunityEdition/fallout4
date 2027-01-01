#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b1aa00
// ZeroOverheadHeap::ZeroOverheadHeap   zerooverheadheap.cpp:29
namespace f4m_141b1aa10 {
// src: PC_PDB_2019 (IMemoryStore : IMemoryStoreBase, IMemoryHeap : IMemoryStore). The constructor of IMemoryStore is
// 0x141b1dfc0 and has no entry in the shared symbol map, so it is called by its address.
void IMemoryStore_ctor(void* apThis);

class __declspec(novtable) IMemoryStore
{
public:
    IMemoryStore() { IMemoryStore_ctor(this); }
    virtual ~IMemoryStore();
};

class __declspec(novtable) IMemoryHeap : public IMemoryStore
{
};

// src: PC_PDB_2019 (class ZeroOverheadHeap, 56 bytes: IMemoryHeap at 0, then its own fields)
class ZeroOverheadHeap : public IMemoryHeap
{
public:
    ZeroOverheadHeap(unsigned __int64 aiSize, const char* apName, unsigned int aiPageSizeFlag);

    unsigned __int64 iSize;   // 0x08
    const char* pName;        // 0x10
    void* pHeap;              // 0x18
    void* pCurrentFree;       // 0x20
    int iAllocations;         // 0x28
    BSSpinLock Lock;          // 0x2c
};

// The lock's construction as it is inlined into the heaps that own one: both fields cleared, then the whole lock read
// back once (the read stays in the code because the lock count is volatile).
inline void InitSpinLock(BSSpinLock& aLock)
{
    aLock.owningThread = 0;
    aLock.lockCount = 0;
    // Q14: the dead read of the whole lock (8 bytes at +0x38) is part of the inlined construction
    (void)*(BSSpinLock*)&aLock;
}

// src: PC_PDB_2019 0x141b1aa10
ZeroOverheadHeap::ZeroOverheadHeap(unsigned __int64 aiSize, const char* apName, unsigned int aiPageSizeFlag)
{
    // aiPageSizeFlag is not used: the pages are reserved and committed read/write whatever it says
    pName = apName;
    iSize = aiSize;
    iAllocations = 0;
    InitSpinLock(Lock);
    pHeap = VirtualAlloc(0, aiSize, MEM_RESERVE, PAGE_READWRITE);
    if (pHeap)
    {
        if (!VirtualAlloc(pHeap, aiSize, MEM_COMMIT, PAGE_READWRITE))
        {
            VirtualFree(pHeap, 0, MEM_RELEASE);
            pHeap = 0;
        }
    }
    pCurrentFree = pHeap;
}
}   // namespace f4m_141b1aa10

// @f4 0x141b1aab0
// ZeroOverheadHeap::~ZeroOverheadHeap   zerooverheadheap.cpp:45
namespace f4m_141b1aac0 {
extern "C" void* DAT_142e0b248;
extern "C" void* imp_VirtualFree;
extern "C" void IMemoryHeap_dtor(void* self);

extern "C" void ZeroOverheadHeap_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e0b248;
    void* block = *reinterpret_cast<void**>(p + 0x18);
    if (block != nullptr) {
        typedef int (__stdcall *VirtualFreeFn)(void*, uint32_t, uint32_t);
        VirtualFreeFn VirtualFree = reinterpret_cast<VirtualFreeFn>(imp_VirtualFree);
        VirtualFree(block, 0, 0x8000);
    }
    IMemoryHeap_dtor(self);
}
}   // namespace f4m_141b1aac0

// @f4 0x141b1aaf0
// ZeroOverheadHeap::GetName   zerooverheadheap.cpp:53
namespace f4m_141b1ab00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ZeroOverheadHeap_GetName(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141b1ab00

// @f4 0x141b1ab00
// ZeroOverheadHeap::Allocate   zerooverheadheap.cpp:89
namespace f4m_141b1ab10 {
class Heap_141b1ab10 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(unsigned long long size, unsigned int alignment);
};

// src: reasoned; allocates the size with 8-byte alignment through vtable slot 4. Name unknown.
void* ZeroOverheadHeap_Allocate(Heap_141b1ab10* heap, unsigned long long size)
{
    return heap->Slot04(size, 8);
}
}   // namespace f4m_141b1ab10

// @f4 0x141b1ab20
// ZeroOverheadHeap::Deallocate   zerooverheadheap.cpp:94
namespace f4m_141b1ab30 {
class ZeroOverheadHeap;

void ZeroOverheadHeap_Deallocate(ZeroOverheadHeap*)
{
}
}   // namespace f4m_141b1ab30

// @f4 0x141b1ab30
// ZeroOverheadHeap::PointerInHeap   zerooverheadheap.cpp:103
namespace f4m_141b1ab40 {
// src: reasoned layout: a block size at +8 and its base at +0x18
struct Block_141b1ab40 {
    void* unk00;              // 00
    unsigned long long size;  // 08
    void* unk10;              // 10
    char* base;               // 18
};

// src: reasoned; true when the address lies strictly after the base and before the end. Name unknown.
bool ZeroOverheadHeap_PointerInHeap(const Block_141b1ab40* block, const char* address)
{
    return address > block->base && address < block->base + block->size;
}
}   // namespace f4m_141b1ab40

// @f4 0x141b1ab60
// ZeroOverheadHeap::Size   zerooverheadheap.cpp:146
namespace f4m_141b1ab70 {
// src: RTTI — vtable slot 1 of ZeroOverheadHeap. Returns the size of a live
// block: the 64-bit value in the header just before the block is the end of
// the block, so the size is that value minus the block pointer. The first
// parameter is unused.
int64_t ZeroOverheadHeap_Size(void*, int64_t* p)
{
    return *(p - 1) - (int64_t)p;
}
}   // namespace f4m_141b1ab70

// @f4 0x141b1ab70
// ZeroOverheadHeap::TotalSize   zerooverheadheap.cpp:154
namespace f4m_141b1ab80 {
class Object_141b1ab80 {
public:
    virtual void Slot00();
    virtual char* Slot01();
};

// src: reasoned; four bytes past what vtable slot 1 returns. Name unknown.
char* ZeroOverheadHeap_TotalSize(Object_141b1ab80* object)
{
    return object->Slot01() + 4;
}
}   // namespace f4m_141b1ab80

// @f4 0x141b1ab90
// ZeroOverheadHeap::GetPageSize   zerooverheadheap.cpp:160
namespace f4m_141b1aba0 {
class ZeroOverheadHeap;

int ZeroOverheadHeap_GetPageSize(const ZeroOverheadHeap*)
{
    return 0;
}
}   // namespace f4m_141b1aba0

// @f4 0x141b1aba0
// ZeroOverheadHeap::GetHeapStats   zerooverheadheap.cpp:108
namespace f4m_141b1abb0 {
struct HeapStatistics
{
    size_t baseAddress;
    size_t reservedBytes;
    size_t committedBytes;
    int64_t usedBytes;
    uint32_t allocationCount;
    uint32_t freeBlockCount;
    size_t freeBytes;
    int64_t peakUsedBytes;
    size_t largestFreeBlock;
    size_t smallestFreeBlock;
    size_t heapOverhead;
    size_t freeListOverhead;
    int64_t blockOverhead;
};

struct ZeroOverheadHeap
{
    typedef size_t (*GetBaseMethod)(ZeroOverheadHeap*);
    const void* const* methods;
    uint32_t capacity;
    uint32_t alignment;
    void* region;
    int32_t regionStart;
    uint32_t allocationLimit;
    int32_t regionEnd;
    uint32_t allocationGranularity;
    int32_t allocationCount;
    uint32_t heapFlags;
    void* blockList;

    void ZeroOverheadHeap_GetHeapStats(HeapStatistics* statistics);
};

void ZeroOverheadHeap::ZeroOverheadHeap_GetHeapStats(HeapStatistics* statistics)
{
    if (statistics)
    {
        statistics->baseAddress = reinterpret_cast<GetBaseMethod>(methods[7])(this);
        statistics->reservedBytes = capacity;
        statistics->committedBytes = capacity;
        statistics->usedBytes = regionEnd - regionStart;
        statistics->allocationCount = allocationCount;
        statistics->freeBlockCount = 0;
        statistics->freeBytes = 0;
        statistics->peakUsedBytes = regionEnd - regionStart;
        statistics->largestFreeBlock = 0;
        statistics->smallestFreeBlock = 0;
        statistics->heapOverhead = sizeof(ZeroOverheadHeap);
        statistics->freeListOverhead = 0;
        statistics->blockOverhead = int64_t(allocationCount) * sizeof(uint32_t);
    }
}
}   // namespace f4m_141b1abb0

// @f4 0x141b1ac30
// ZeroOverheadHeap::GetMemoryStats   zerooverheadheap.cpp:136
namespace f4m_141b1ac40 {
class DispatchInterface141b1ac40_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t ZeroOverheadHeap_GetMemoryStats(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b1ac40_13*>(arg1)->Invoke();
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = static_cast<uint64_t>((value4 - value5));
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = static_cast<uint64_t>(value7);
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(arg2 + 0x20) = 0x38;
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = static_cast<uint64_t>(value9);
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 + 0x28) = static_cast<uint64_t>((value12 - value13));
    return (value12 - value13);
}
}   // namespace f4m_141b1ac40

// @f4 0x141b1ac90
// ZeroOverheadHeap::ShouldTrySmallBlockPools   zerooverheadheap.cpp:170
namespace f4m_141b1aca0 {
class ZeroOverheadHeap;

bool ZeroOverheadHeap_ShouldTrySmallBlockPools(const ZeroOverheadHeap*)
{
    return false;
}
}   // namespace f4m_141b1aca0

// @f4 0x141b1aca0
// ZeroOverheadHeap::AllocateAlignImpl   zerooverheadheap.cpp:60
namespace f4m_141b1acb0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t reserved);

typedef volatile long interlocked_long;

class ZeroOverheadHeap {
public:
    // ZeroOverheadHeap vtable slot 4.  src: RTTI
    void* Allocate(uint64_t size, uint32_t alignment);

private:
    void* vtablePtr;
    void* base;
    void* unk10;
    uint64_t extent;
    uint64_t cur;
    uint32_t unk28;
    BSSpinLock lock;
};

void* ZeroOverheadHeap::Allocate(uint64_t size, uint32_t alignment) {
    void* result = nullptr;
    if (extent != 0) {
        if (alignment == 0)
            alignment = 8;

        BSSpinLock* spin = &lock;
        BSSpinLock_Lock(spin, 0);

        uintptr_t curPtr = (uintptr_t)cur;
        uintptr_t endPtr = (uintptr_t)base + extent;
        uintptr_t header = (curPtr + 7) & ~(uintptr_t)7;
        uintptr_t start = (header + 8 + (uintptr_t)(alignment - 1)) & ~(uintptr_t)(alignment - 1);
        uintptr_t next = start + size;
        if (next <= endPtr) {
            *(uintptr_t*)(start - 8) = next;
            result = (void*)start;
            cur = next;
        }

        if (spin) {
            uint32_t count = spin->lockCount;
            if (count - 1 == 0) {
                spin->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((interlocked_long*)&spin->lockCount, 0, count);
            } else {
                _InterlockedDecrement((interlocked_long*)&spin->lockCount);
            }
        }
    }
    return result;
}
}   // namespace f4m_141b1acb0

// @f4 0x141b1ad70
// ZeroOverheadHeap::ContainsBlockImpl   zerooverheadheap.cpp:99
namespace f4m_141b1ad80 {
// src: reasoned layout: a block size at +8 and its base at +0x18
struct Block_141b1ad80 {
    void* unk00;              // 00
    unsigned long long size;  // 08
    void* unk10;              // 10
    char* base;               // 18
};

// src: reasoned; true when the address lies strictly after the base and before the end (a second heap type). Name unknown.
bool ZeroOverheadHeap_ContainsBlockImpl(const Block_141b1ad80* block, const char* address)
{
    return address > block->base && address < block->base + block->size;
}
}   // namespace f4m_141b1ad80

// @f4 0x141b1ada0
// UnitTestZeroOverheadHeap::UnitTestZeroOverheadHeap   zerooverheadheap.cpp:225
namespace f4m_141b1adb0 {
extern void* DAT_142e0b2c8[];

struct FUN_141b1adb0_Heap;
void ZeroOverheadHeap_ctor(FUN_141b1adb0_Heap* heap, uint64_t size);

// Reasoned: UnitTestZeroOverheadHeap constructor: base heap set-up, then its own vtable.
struct FUN_141b1adb0_Heap
{
    FUN_141b1adb0_Heap* UnitTestZeroOverheadHeap_ctor(uint32_t size);

    void** vtable;
};

FUN_141b1adb0_Heap* FUN_141b1adb0_Heap::UnitTestZeroOverheadHeap_ctor(uint32_t size)
{
    ZeroOverheadHeap_ctor(this, size);
    vtable = DAT_142e0b2c8;
    return this;
}
}   // namespace f4m_141b1adb0

// @f4 0x141b1add0
// UnitTestZeroOverheadHeap::~UnitTestZeroOverheadHeap   zerooverheadheap.cpp:229
namespace f4m_141b1ade0 {
extern "C" void* DAT_142e0b248;
extern "C" void* imp_VirtualFree;
extern "C" void IMemoryHeap_dtor(void* self);

extern "C" void UnitTestZeroOverheadHeap_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e0b248;
    void* block = *reinterpret_cast<void**>(p + 0x18);
    if (block != nullptr) {
        typedef int (__stdcall *VirtualFreeFn)(void*, uint32_t, uint32_t);
        VirtualFreeFn VirtualFree = reinterpret_cast<VirtualFreeFn>(imp_VirtualFree);
        VirtualFree(block, 0, 0x8000);
    }
    IMemoryHeap_dtor(self);
}
}   // namespace f4m_141b1ade0

// @f4 0x141b1ae20
// IMemoryHeap::IMemoryHeap
namespace f4m_141b1ae30 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void IMemoryStore_ctor(ConstructedObject* object);

extern const char DAT_142e0b1c8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* IMemoryHeap_ctor(ConstructedObject* object)
{
    IMemoryStore_ctor(object);
    object->vtable = &DAT_142e0b1c8;
    return object;
}
}   // namespace f4m_141b1ae30

// @f4 0x141b1ae50
// IMemoryHeap::`scalar deleting destructor'
namespace f4m_141b1ae60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMemoryHeap;

void IMemoryHeap_dtor(IMemoryHeap* object);  // IMemoryHeap's destructor

// src: RTTI (slot 0 of IMemoryHeap's vtable, .?AVIMemoryHeap@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryHeap* object, unsigned int flags)
{
    IMemoryHeap_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b1ae60

// @f4 0x141b1aeb0
// UnitTestZeroOverheadHeap::`scalar deleting destructor'
namespace f4m_141b1aec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0b248[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* IMemoryHeap_dtor(void*);
extern "C" __declspec(dllimport) void* __stdcall VirtualFree(void*, int, int);

void* UnitTestZeroOverheadHeap_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0b248;
    if (apArg1->m18 != 0)
    {
        VirtualFree(apArg1->m18, 0, 0x8000);
    }
    IMemoryHeap_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b1aec0

// @f4 0x141b1af30
// ZeroOverheadHeap::`scalar deleting destructor'
namespace f4m_141b1af40 {
// ZeroOverheadHeap_scalar_deleting_destructor: ZeroOverheadHeap, virtual function slot 0 (deleting destructor): releases the
// reserved address range, runs the base heap teardown and returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* a_address, unsigned long long a_size,
                                                           unsigned long a_freeType);

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class ZeroOverheadHeap
{
public:
    virtual ~ZeroOverheadHeap() {}

    ZeroOverheadHeap* ZeroOverheadHeap_scalar_deleting_destructor(unsigned int a_flags);
    void IMemoryHeap_dtor();

    unsigned char pad08[0x10];
    void* memory;
};

ZeroOverheadHeap* ZeroOverheadHeap::ZeroOverheadHeap_scalar_deleting_destructor(unsigned int a_flags)
{
    this->ZeroOverheadHeap::~ZeroOverheadHeap();
    if (memory) {
        VirtualFree(memory, 0, 0x8000);
    }
    IMemoryHeap_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141b1af40

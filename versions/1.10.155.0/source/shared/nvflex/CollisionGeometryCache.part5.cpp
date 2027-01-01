#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "havok_base.h"
#include <stdint.h>
#include <memory>
#include "MemoryManager.h"
#include <vector>
#include <new>
#include <windows.h>
#include <cstdint>
#include <utility>
#include <map>
#include <list>
#include <xutility>
#include <stdexcept>

// @f4 0x140259910
// hkArrayUtil::destruct<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hkarrayutil.inl:61
namespace f4m_140259920 {
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct()
{
}
}   // namespace f4m_140259920

// @f4 0x140259a40
// hkAllocateStack<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hkmemoryrouter.h:372
namespace f4m_140259a50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_140259a50

// @f4 0x140259a90
// hkDeallocateStack<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hkmemoryrouter.h:385
namespace f4m_140259aa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadScratchAllocator;
extern void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, void* memory, int alignedBytes);

struct ThreadScratchAllocator
{
    void* owner;
    void* backingAllocator;
    int smallAllocationLimit;
    unsigned int flags;
    char* top;
    void* storage;
    char* base;

    void Release(void* memory, int bytes)
    {
        int alignedBytes = (bytes + 15) & ~15;
        if (bytes <= smallAllocationLimit &&
            static_cast<char*>(memory) + alignedBytes == top &&
            base != memory) {
            top = static_cast<char*>(memory);
            return;
        }
        hkLifoAllocator_slowBlockFree(this, memory, alignedBytes);
    }
};

// src: reasoned name; returns the latest rounded wide-character allocation to thread scratch storage.
void ReleaseWideCharacterScratch(void* memory, int characterCount)
{
    int bytes = (characterCount * 2 + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(
        TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->Release(memory, bytes);
}
}   // namespace f4m_140259aa0

// @f4 0x140259f60
// hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>::hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>   hkarray.h:308
namespace f4m_140259f70 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArray_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_140259f70

// @f4 0x140259f80
// hkArrayBase<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::hkArrayBase<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hkarray.inl:114
namespace f4m_140259f90 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArrayBase_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_140259f90

// @f4 0x140259fa0
// hkLocalArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::hkLocalArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hklocalarray.h:35
namespace f4m_140259fb0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_140259fb0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

// src: PC_PDB_2019 0x140259fb0 (hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>)
typedef short hknpShapeInstanceId_140259fb0;

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>, 32 bytes)
struct hkLocalArray_140259fb0 {
    hknpShapeInstanceId_140259fb0* m_data;          // src: reasoned (hkArray)
    int m_size;                                     // src: reasoned (hkArray)
    int m_capacityAndFlags;                         // src: reasoned (hkArray)
    hknpShapeInstanceId_140259fb0* m_localMemory;   // src: PC_PDB_2019 0x140259fb0
    int m_initialCapacity;                          // src: PC_PDB_2019 0x140259fb0

    hkLocalArray_140259fb0* hkLocalArray_ctor(int capacity);
};

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>::hkLocalArray(capacity))
hkLocalArray_140259fb0* hkLocalArray_140259fb0::hkLocalArray_ctor(int capacity) {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = (int)0x80000000;
    m_initialCapacity = capacity;
    hknpShapeInstanceId_140259fb0* memory = 0;
    if (capacity) {
        hkLifoAllocator_140259fb0* stack = (hkLifoAllocator_140259fb0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        memory = (hknpShapeInstanceId_140259fb0*)stack->fastBlockAlloc(capacity * (int)sizeof(hknpShapeInstanceId_140259fb0));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | (int)0x80000000;
    return this;
}
}   // namespace f4m_140259fb0

// @f4 0x14025a760
// hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14025a770 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_dtor(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14025a770

// @f4 0x14025a7d0
// hkLocalArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::~hkLocalArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hklocalarray.h:54
namespace f4m_14025a7e0 {
// hkLocalArray_dtor: releases a temporary buffer allocated from the Havok
// per-thread stack allocator, then releases the heap block of a two-byte
// element array.  src: reasoned name (Havok allocator idioms).

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkThreadMemory thread-local index

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkThreadMemory;

void hkLifoAllocator_slowBlockFree(hkThreadMemory* memory, void* p, int numBytes);

struct hkThreadMemory
{
    void* m_allocator;    // 0x00
    void* m_allocator2;   // 0x08
    int m_stackSize;      // 0x10
    char* m_stack;        // 0x18
    void* m_unknown;      // 0x20
    char* m_stackBase;    // 0x28

    void deallocate(void* p, int numBytes)
    {
        int aligned = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_stackSize
            && (char*)p + aligned == m_stack
            && m_stackBase != p)
        {
            m_stack = (char*)p;
        }
        else
        {
            hkLifoAllocator_slowBlockFree(this, p, aligned);
        }
    }
};

struct hkMemoryAllocator
{
    virtual void blockAlloc();             // 0x00
    virtual void blockFree();              // 0x08
    virtual void bufAlloc();               // 0x10
    virtual void bufFree();                // 0x18
    virtual void freeBlock(void* p, int numBytes);  // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::Allocator

struct hkArrayBase
{
    uint16_t* m_data;            // 0x00
    int m_size;                  // 0x08
    int m_capacityAndFlags;      // 0x0c

    void deallocate()
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        if (!(m_capacityAndFlags & 0x80000000))
        {
            allocator->freeBlock(m_data, (m_capacityAndFlags & 0x3fffffff) * 2);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        deallocate();
    }
};

struct hkTempArray
{
    hkArrayBase m_array;      // 0x00
    void* m_temp;             // 0x10
    int m_tempCount;          // 0x18
};

void hkLocalArray_dtor(hkTempArray* self)
{
    void* temp = self->m_temp;

    if (temp == self->m_array.m_data)
    {
        self->m_array.m_size = 0;
    }

    int count = self->m_tempCount;
    int numBytes = (count * 2 + 0x7f) & ~0x7f;
    hkThreadMemory* memory = (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    memory->deallocate(temp, numBytes);

    self->m_array.clearAndDeallocate();
}
}   // namespace f4m_14025a7e0

// @f4 0x14025d4a0
// hkArrayBase<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14025d4b0 {
typedef unsigned short Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array
{
    Element* data;
    int count;
    unsigned capacity;
    void hkArrayBase_clearAndDeallocate(Allocator* allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator* allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_14025d4b0

// @f4 0x14025d500
// hkArrayBase<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_14025d510 {
extern "C" void hkArrayUtil_reserve(void* self, void* param_rdx, void* param_r8, uint32_t param_r9, uint32_t param_stack);

struct FUN_14025d510_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" FUN_14025d510_Struct* hkArrayBase_reserve(FUN_14025d510_Struct* self, FUN_14025d510_Struct* out, void* param_r8, uint32_t param_r9)
{
    uint32_t capacity = self->unk0c & 0x3fffffff;
    if ((int32_t)capacity < (int32_t)param_r9)
    {
        uint32_t doubled = capacity + capacity;
        if ((int32_t)param_r9 < (int32_t)doubled)
        {
            param_r9 = doubled;
        }
        hkArrayUtil_reserve(out, param_r8, self, param_r9, 2);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace f4m_14025d510

// @f4 0x14025d860
// hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14025d870 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_clearAndDeallocate(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14025d870

// @f4 0x14025dec0
// hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14025ded0 {
struct Container_14025ded0 {
    char pad00[0xc];
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, Container_14025ded0* self, int newCapacity, int mode);

uint32_t* hkArray_reserve(Container_14025ded0* self, uint32_t* result, int wanted)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < wanted)
    {
        int grown = capacity * 2;
        if (wanted < grown)
            wanted = grown;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, self, wanted, 2);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace f4m_14025ded0

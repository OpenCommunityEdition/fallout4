#include "f4_common.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141a85b80
// hkAlgorithm::quickSort<int,hkVector2Util::`anonymous namespace'::IndexedLess>   hksort.inl:143
namespace f4m_141a85b90 {
struct CmpLess
{
    void* m_pContext;
};

void hkAlgorithm_quickSortRecursive(void* pArr, int iLow, int iHigh, CmpLess cmpLess);

void hkAlgorithm_quickSort(void* pArr, int iSize, CmpLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_141a85b90

// @f4 0x141a85cc0
// hkVector2Util::`anonymous namespace'::Deque<int>::Deque<int>   hkvector2futil.cpp:39
namespace f4m_141a85cd0 {
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* allocator, int numBytes);

struct Deque
{
    int64_t* data;
    int n;
    int pad;
    int head;
    int tail;
};

__forceinline void Help_1(Deque*& d, int& half)
{
    (&d->head)[0] = half;
}

int64_t* hkVector2Util_Deque_ctor(int64_t* self, int n)
{
    Deque* d = (Deque*)self;

    void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int64_t result = *(int64_t*)((uint8_t*)router + 0x18);
    int alignedSize = (n * 4 + 0x7fu) & 0xffffff80;
    int64_t next = (int64_t)alignedSize + result;

    if (alignedSize > *(int*)((uint8_t*)router + 0x10) ||
        (uint64_t)next > *(uint64_t*)((uint8_t*)router + 0x20))
    {
        result = (int64_t)hkLifoAllocator_allocateFromNewSlab(router, alignedSize);
    }
    else
    {
        *(uint64_t*)((uint8_t*)router + 0x18) = (uint64_t)next;
    }

    auto* fieldPtr2 = &d->data;
    (fieldPtr2)[0] = (int64_t*)(result);
    auto* fieldPtr1 = &d->n;
    (fieldPtr1)[0] = n;

    int half = (&d->n)[0] / 2 + 1;
    Help_1(d, half);
    (&d->tail)[0] = half;

    return (int64_t*)d;
}
}   // namespace f4m_141a85cd0

// @f4 0x141a85dc0
// hkVector2Util::`anonymous namespace'::Deque<int>::~Deque<int>
namespace f4m_141a85dd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element_141a85dd0 {
    char bytes[0x4];
};

struct Buffer_141a85dd0 {
    Element_141a85dd0* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x141a85dd0 (hkVector2Util::`anonymous namespace'::Deque<int>::~Deque<int>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void hkVector2Util_Deque_dtor(Buffer_141a85dd0* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(Element_141a85dd0) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(p, numBytes);
}
}   // namespace f4m_141a85dd0

// @f4 0x141a85ff0
// hkVector2Util::`anonymous namespace'::Deque<int>::get   hkvector2futil.cpp:72
namespace f4m_141a86000 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Arr
{
    int* data;
    int size;
    int cap;
    int begin;
    int end;
};

void hkVector2Util_Deque_get(Arr* src, Arr* dst)
{
    hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
    __int64 first = src->begin;
    int count = src->end - src->begin;
    int* srcStart = src->data + first;
    int flags = dst->cap;
    int capacity = flags & 0x3fffffff;
    int newFlags = count | 0x80000000;
    if (capacity < count)
    {
        if (flags >= 0)
            alloc.bufFree(dst->data, capacity * 4);
        int bytes = count * 4;
        dst->data = static_cast<int*>(alloc.bufAlloc(bytes));
        dst->cap = bytes / 4;
    }
    int* dstData = dst->data;
    dst->size = count;
    for (int i = 0; i < count; ++i)
        dstData[i] = srcStart[i];
    if (newFlags >= 0)
        alloc.bufFree(srcStart, (newFlags & 0x3fffffff) * 4);
}
}   // namespace f4m_141a86000

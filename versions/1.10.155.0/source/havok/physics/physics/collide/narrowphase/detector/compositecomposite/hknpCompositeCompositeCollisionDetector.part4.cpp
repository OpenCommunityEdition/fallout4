#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <cstdint>
#include <new>

// @f4 0x14176dbb0
// hkAllocateStack<hknpManifold>   hkmemoryrouter.h:372
namespace f4m_14176dbc0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hknpManifold;

struct hkLifoAllocator
{
    uint8_t unknown000[0x10];
    int32_t unknown010;
    uint8_t unknown014[4];
    uint64_t unknown018;
    uint64_t unknown020;

protected:
    void* allocateFromNewSlab(int size);

    friend hknpManifold* hkAllocateStack_f(int count, char const* name);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

hknpManifold* hkAllocateStack_f(int count, char const* name)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = count * 0x100;
    size = (size + 0x7f) & 0xffffff80;
    uint64_t oldPointer = allocator->unknown018;
    uint64_t newPointer = oldPointer + size;
    if ((size > allocator->unknown010) || (newPointer > allocator->unknown020))
        return (hknpManifold*)allocator->allocateFromNewSlab(size);
    allocator->unknown018 = newPointer;
    return (hknpManifold*)oldPointer;
}
}   // namespace f4m_14176dbc0

// @f4 0x14176dc00
// hkDeallocateStack<hknpManifold>   hkmemoryrouter.h:385
namespace f4m_14176dc10 {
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

struct Element_14176dc10 {
    char bytes[0x100];
};

// src: PC_PDB_2019 0x14176dc10 (hkDeallocateStack<hknpManifold>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_f(Element_14176dc10* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_14176dc10) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_14176dc10

// @f4 0x14176df60
// hkBlockStreamBase::RandomAccessConsumer::consume   hkblockstreambaseiterators.inl:285
namespace f4m_14176df70 {
extern void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(void);

void hkBlockStreamBase_RandomAccessConsumer_consume(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  if (argument2 == *(int64_t *)(argument1 + 0x18)) {
    *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1;
    *(uint32_t *)(argument1 + 8) = argument3;
    return;
  }
  if (*(int64_t *)(argument1 + 0x18) != 0) {
    hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock();
  }
  *(int64_t *)(argument1 + 0x18) = argument2;
  *(uint32_t *)(argument1 + 0x20) = 1;
  *(uint32_t *)(argument1 + 8) = argument3;
  return;
}
}   // namespace f4m_14176df70

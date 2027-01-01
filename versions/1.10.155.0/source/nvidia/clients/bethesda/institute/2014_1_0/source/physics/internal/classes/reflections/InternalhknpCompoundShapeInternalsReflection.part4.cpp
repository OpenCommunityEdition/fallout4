#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141997060
// hknpDynamicCompoundShapeTree::operator delete   hknpcompoundshapeinternals.h:43
namespace f4m_141997070 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141997070
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141997070
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hknpDynamicCompoundShapeTree_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_141997070* threadData = (ThreadData_141997070*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141997070*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141997070

// @f4 0x1419970a0
// hknpStaticCompoundShapeTree::operator delete   hknpcompoundshapeinternals.h:31
namespace f4m_1419970b0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpStaticCompoundShapeTree_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_1419970b0

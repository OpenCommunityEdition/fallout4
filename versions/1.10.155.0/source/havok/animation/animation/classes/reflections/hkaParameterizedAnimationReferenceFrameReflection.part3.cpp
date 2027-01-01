#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e137a0
// hkaParameterizedAnimationReferenceFrame::~hkaParameterizedAnimationReferenceFrame
namespace f4m_141e137b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
    uint8_t pad58[0x8];
    void* m60; // +0x60
    int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkaParameterizedAnimationReferenceFrame_dtor(Object* apArg1)
{
    int value = apArg1->m7c;
    apArg1->m78 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m70, (value & 0x3fffffff) * 4);
    }
    apArg1->m70 = 0;
    apArg1->m7c = 0x80000000;
    int value2 = (&apArg1->m6c)[0];
    apArg1->m68 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m60, (value2 & 0x3fffffff) * 4);
    }
    apArg1->m60 = 0;
    (&apArg1->m6c)[0] = 0x80000000;
    int value3 = apArg1->m54;
    apArg1->m50 = 0;
    if (value3 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m48, (value3 & 0x3fffffff) * 0x10);
    }
    apArg1->m48 = 0;
    (&apArg1->m54)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e137b0

// @f4 0x141e13880
// hkaParameterizedAnimationReferenceFrame::operator delete   hkaparameterizedanimationreferenceframe.h:24
namespace f4m_141e13890 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaParameterizedAnimationReferenceFrame_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e13890

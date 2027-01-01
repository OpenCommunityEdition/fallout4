#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b5dd0
// hkbMirroredSkeletonInfo::~hkbMirroredSkeletonInfo
namespace f4m_1419b5de0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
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

void* hkbMirroredSkeletonInfo_dtor(Object* apArg1)
{
    int value = apArg1->m3c;
    apArg1->m38 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m30, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    int value2 = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value2 & 0x3fffffff) + (value2 & 0x3fffffff));
    }
    apArg1->m20 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419b5de0

// @f4 0x1419b5e70
// hkbMirroredSkeletonInfo::operator delete   hkbmirroredskeletoninfo.h:22
namespace f4m_1419b5e80 {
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

void hkbMirroredSkeletonInfo_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b5e80

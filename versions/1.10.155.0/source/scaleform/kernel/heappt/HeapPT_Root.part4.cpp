#include "f4_common.h"


// @f4 0x1422f36d0
// Scaleform::HeapPT::HeapRoot::HeapRoot   heappt_root.cpp:291
namespace f4m_1422f36e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x168];
    unsigned char m168; // +0x168
    uint8_t pad169[0xc7];
    unsigned char m230; // +0x230
    uint8_t pad231[0x657];
    unsigned char m888; // +0x888
    uint8_t pad889[0x27];
    void* m8b0; // +0x8b0
    void* m8b8; // +0x8b8
};

struct Object2
{
    void* m0; // +0x0
};

extern Object2* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_Lock_ctor(void*, int);
void HeapPT_SysAllocWrapper_ctor(void*);
void HeapPT_Starter_ctor(void*, void*, int, int);
void HeapPT_Bookkeeper_ctor(void*, void*, int);

void* HeapPT_HeapRoot_ctor(Object* apArg1)
{
    HeapPT_SysAllocWrapper_ctor(apArg1);
    HeapPT_Starter_ctor(&apArg1->m168, apArg1, 0x8000, 0x2000);
    HeapPT_Bookkeeper_ctor(&apArg1->m230, apArg1, 0x8000);
    Scaleform_Lock_ctor(&apArg1->m888, 0);
    apArg1->m8b0 = 0;
    apArg1->m8b8 = 0;
    Scaleform_HeapPT_GlobalPageTable->m0 = &apArg1->m168;
    Scaleform_HeapPT_GlobalRoot = apArg1;
    return apArg1;
}
}   // namespace f4m_1422f36e0

// @f4 0x1422f3950
// Scaleform::HeapPT::SysAllocWrapper::`scalar deleting destructor'
namespace f4m_1422f3960 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c54c78[];
void op_delete(Object*, unsigned char);

void* HeapPT_SysAllocWrapper_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = DAT_142c54c78;
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422f3960

// @f4 0x1422f4080
// Scaleform::HeapPT::HeapRoot::DestroyHeap   heappt_root.cpp:483
namespace f4m_1422f4090 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0(int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0xa8];
    void* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x230];
    unsigned char m230; // +0x230
};

void HeapPT_AllocEngine_FreeAll(void*, Object*);
void HeapPT_Bookkeeper_Free(void*, Object*, void*);

void HeapPT_HeapRoot_DestroyHeap(Object2* apArg1, Object* apArg2)
{
    HeapPT_AllocEngine_FreeAll(apArg2->mc8, apArg2);
    apArg2->vf0(0);
    HeapPT_Bookkeeper_Free(&apArg1->m230, apArg2, apArg2->m18);
}
}   // namespace f4m_1422f4090

// @f4 0x1422f4210
// Scaleform::HeapPT::Granulator::GetBase   heappt_granulator.h:128
namespace f4m_1422f4220 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};


void HeapPT_Granulator_GetBase(Object* apArg1)
{
    apArg1->m0->vf9();
}
}   // namespace f4m_1422f4220

// @f4 0x1422f42b0
// Scaleform::HeapPT::SysAllocWrapper::GetInfo   heappt_root.cpp:204
namespace f4m_1422f42c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(Object*);
};


void HeapPT_SysAllocWrapper_GetInfo(Object2* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    apArg2->m10 = 0;
    apArg2->m18 = 0;
    apArg2->m20 = 0;
    apArg2->m28 = 0;
    apArg1->m148->vf3(apArg2);
}
}   // namespace f4m_1422f42c0

// @f4 0x1422f42e0
// Scaleform::HeapPT::Granulator::GetSize   heappt_granulator.h:129
namespace f4m_1422f42f0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void HeapPT_Granulator_GetSize(Object* apArg1)
{
    apArg1->m0->vf10();
}
}   // namespace f4m_1422f42f0

// @f4 0x1422f43d0
// Scaleform::HeapPT::HeapRoot::GetSysAlloc   heappt_root.cpp:380
namespace f4m_1422f43e0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

uint8_t * HeapPT_HeapRoot_GetSysAlloc(uint8_t *self,uint64_t a1)
{
    struct { uint8_t * v; } w_lpCriticalSection;

    w_lpCriticalSection.v = (uint8_t *)(self + 0x888);
    EnterCriticalSection(w_lpCriticalSection.v);
    if (a1 != 0) {
        self = *(uint8_t **)(*(int64_t *)(self + 0x8b0) + -8 + a1 * 8);
    }
    LeaveCriticalSection(w_lpCriticalSection.v);
    return (uint8_t *)self;
}
}   // namespace f4m_1422f43e0

// @f4 0x1422f44b0
// Scaleform::HeapPT::SysAllocGranulator::GetUsedSpace   heappt_root.cpp:172
namespace f4m_1422f44c0 {
struct Inner_1422f44c0 {
    uint8_t unk00[0x90];
    uint64_t unk90;   
    uint64_t unk98;   
    uint8_t unkA0[0x20];
    uint64_t unkC0;   
};

struct Outer_1422f44c0 {
    uint64_t unk00;   
    Inner_1422f44c0* inner;  
    uint8_t unk10[0x20];
    uint64_t unk30;   
};

uint64_t HeapPT_SysAllocGranulator_GetUsedSpace(Outer_1422f44c0* obj)
{
    Inner_1422f44c0* inner = obj->inner;
    uint64_t shift = inner->unk98;
    uint64_t scaled = inner->unkC0 << shift;
    return inner->unk90 - scaled + obj->unk30;
}
}   // namespace f4m_1422f44c0

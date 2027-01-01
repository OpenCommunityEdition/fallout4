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

// @f4 0x1422f3760
// Scaleform::HeapPT::SysAllocGranulator::SysAllocGranulator   heappt_root.cpp:45
namespace f4m_1422f3770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};

extern unsigned char DAT_142ee8c30[];
void HeapPT_SysAllocGranulator_Init(Object*);

void* HeapPT_SysAllocGranulator_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142ee8c30;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    HeapPT_SysAllocGranulator_Init(apArg1);
    return apArg1;
}
}   // namespace f4m_1422f3770

// @f4 0x1422f38d0
// Scaleform::HeapPT::HeapRoot::~HeapRoot   heappt_root.cpp:297
namespace f4m_1422f38e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x878];
    unsigned char m888; // +0x888
};

extern unsigned char DAT_142c54c78[];
void Scaleform_Lock_dtor(void*);

void* HeapPT_HeapRoot_dtor(Object* apArg1)
{
    Scaleform_Lock_dtor(&apArg1->m888);
    apArg1->m8 = DAT_142c54c78;
    apArg1->m0 = DAT_142c54c78;
    return DAT_142c54c78;
}
}   // namespace f4m_1422f38e0

// @f4 0x1422f3920
// Scaleform::HeapPT::SysAllocGranulator::`scalar deleting destructor'
namespace f4m_1422f3930 {
void op_delete(void *object);

extern void *DAT_142c54c78;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *HeapPT_SysAllocGranulator_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142c54c78;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1422f3930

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

// @f4 0x1422f3980
// Scaleform::HeapPT::SysAllocGranulator::Alloc   heappt_root.cpp:89
namespace f4m_1422f3990 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void HeapPT_Granulator_Alloc(void*);

void HeapPT_SysAllocGranulator_Alloc(Object* apArg1)
{
    HeapPT_Granulator_Alloc(apArg1->m8);
}
}   // namespace f4m_1422f3990

// @f4 0x1422f3990
// Scaleform::HeapPT::SysAllocWrapper::Alloc   heappt_root.cpp:210
namespace f4m_1422f39a0 {
struct Counter_1422f39a0
{
    uint8_t unk000[0x148];   
    void* listener;          
    uint8_t unk150[0x10];    
    uint64_t counter;        
};

struct Listener_1422f39a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

void HeapPT_SysAllocWrapper_Alloc(Counter_1422f39a0* self, uint64_t amount)
{
    self->counter += amount;
    Listener_1422f39a0* listener = (Listener_1422f39a0*)self->listener;
    listener->unk20();
}
}   // namespace f4m_1422f39a0

// @f4 0x1422f3a30
// Scaleform::HeapPT::SysAllocGranulator::AllocSysDirect   heappt_root.cpp:127
namespace f4m_1422f3a40 {
struct Object_1422f3a40
{
    uint64_t unk00;          
    void** unk08;            
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t minSize;        
    uint64_t maxSize;        
    uint64_t totalAllocated; 
};

struct Inner_1422f3a40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* ptr, uint64_t size);
};

void HeapPT_SysAllocGranulator_AllocSysDirect(Object_1422f3a40* allocator, uint64_t offset, uint64_t size,
                   uint64_t* outPtr, uint64_t* outSize)
{
    uint64_t minSize = size;
    uint64_t threshold = 0x1000;
    if (minSize < threshold)
        minSize = threshold;

    uint64_t clamped = size;
    if (clamped < allocator->minSize)
        clamped = allocator->minSize;
    if (clamped > allocator->maxSize)
        clamped = allocator->maxSize;

    if (clamped < minSize)
        offset += minSize;

    *outPtr = offset;
    *outSize = clamped;

    void** innerPtr = allocator->unk08;
    allocator->totalAllocated += offset;
    Inner_1422f3a40* inner = (Inner_1422f3a40*)*innerPtr;
    inner->unk20((void*)offset, clamped);
}
}   // namespace f4m_1422f3a40

// @f4 0x1422f3a80
// Scaleform::HeapPT::SysAllocWrapper::AllocSysDirect   heappt_root.cpp:253
namespace f4m_1422f3a90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void HeapPT_SysAllocWrapper_AllocSysDirect(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  int64_t value2;

  value1 = *(uint64_t *)(argument1 + 0x150);
  value2 = ((argument2 + -1 + value1) / value1) * value1;
  *(int64_t *)(argument1 + 0x160) = *(int64_t *)(argument1 + 0x160) + value2;
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x140) + 0x20)))((uint64_t)(*(int64_t **)(argument1 + 0x140)), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x158)));
  return;
}
}   // namespace f4m_1422f3a90

// @f4 0x1422f3ac0
// Scaleform::HeapPT::SysAllocWrapper::AllocSysDirect   heappt_root.cpp:229
namespace f4m_1422f3ad0 {
// src: PC_PDB_2019 0x1422f3ad0

namespace Scaleform {
    namespace HeapPT {
        class Allocator {
        public:
            virtual void Method0();
            virtual void Method1();
            virtual void Method2();
            virtual void Method3();
            virtual void Method4();
            virtual void Method5();
            virtual void Method6();
            virtual void* Alloc(unsigned long long size, unsigned long long align,
                unsigned long long* param1, unsigned long long* param2);
        };

        class SysAllocWrapper {
        public:
            virtual void* AllocSysDirect(unsigned long long size, unsigned long long align,
                unsigned long long* param1, unsigned long long* param2);

        private:
            char m_pad[0x140];
            Allocator* m_allocator;
            char m_pad2[0x160 - 0x150];
            unsigned long long m_totalSize;
        };
    }
}

void* Scaleform::HeapPT::SysAllocWrapper::AllocSysDirect(unsigned long long size,
    unsigned long long align, unsigned long long* param1, unsigned long long* param2) {
    m_totalSize += size;
    return m_allocator->Alloc(size, align, param1, param2);
}
}   // namespace f4m_1422f3ad0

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

// @f4 0x1422f40d0
// Scaleform::HeapPT::SysAllocGranulator::Free   heappt_root.cpp:111
namespace f4m_1422f40e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void HeapPT_Granulator_Free(void*);

void HeapPT_SysAllocGranulator_Free(Object* apArg1)
{
    HeapPT_Granulator_Free(apArg1->m8);
}
}   // namespace f4m_1422f40e0

// @f4 0x1422f40e0
// Scaleform::HeapPT::SysAllocWrapper::Free   heappt_root.cpp:216
namespace f4m_1422f40f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
    class SysAllocPaged
    {
    public:
        virtual void unknown000();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual bool unknown028(void* ptr, uint64_t size, uint64_t align);
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
    };

    namespace HeapPT
    {
        class SysAllocWrapper : public SysAllocPaged
        {
        public:
            bool HeapPT_SysAllocWrapper_Free(void* ptr, uint64_t size, uint64_t align);

            uint8_t unknown008[0x138];
            SysAllocPaged* pSrcAlloc;
            SysAllocPaged* pSysAlloc;
            uint64_t SysGranularity;
            uint64_t MinAlign;
            uint64_t UsedSpace;
        };
    }
}

bool Scaleform::HeapPT::SysAllocWrapper::HeapPT_SysAllocWrapper_Free(void* ptr, uint64_t size, uint64_t align)
{
    UsedSpace -= size;
    return pSysAlloc->unknown028(ptr, size, align);
}
}   // namespace f4m_1422f40f0

// @f4 0x1422f4190
// Scaleform::HeapPT::SysAllocGranulator::FreeSysDirect   heappt_root.cpp:150
namespace f4m_1422f41a0 {
typedef void (*Callback0V)(void);

void HeapPT_SysAllocGranulator_FreeSysDirect(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  *(int64_t *)(argument1 + 0x30) = *(int64_t *)(argument1 + 0x30) - argument3;
                     ((Callback0V)(*(uint64_t *)(*(int64_t *)**(uint64_t **)(argument1 + 8) + 0x28)))();
  return;
}
}   // namespace f4m_1422f41a0

// @f4 0x1422f41b0
// Scaleform::HeapPT::SysAllocWrapper::FreeSysDirect   heappt_root.cpp:261
namespace f4m_1422f41c0 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void HeapPT_SysAllocWrapper_FreeSysDirect(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint64_t value1;
  int64_t value2;

  value1 = *(uint64_t *)(argument1 + 0x150);
  value2 = ((argument3 + -1 + value1) / value1) * value1;
  *(int64_t *)(argument1 + 0x160) = *(int64_t *)(argument1 + 0x160) - value2;
                     ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x140) + 0x28)))((uint64_t)(*(int64_t **)(argument1 + 0x140)), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x158)));
  return;
}
}   // namespace f4m_1422f41c0

// @f4 0x1422f41f0
// Scaleform::HeapPT::SysAllocWrapper::FreeSysDirect   heappt_root.cpp:235
namespace f4m_1422f4200 {
namespace Scaleform {
class SysAllocPaged {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool FreeSysDirect(void* ptr, size_t size, size_t alignment);
};
namespace HeapPT {
class SysAllocWrapper : public SysAllocPaged {
public:
    virtual bool FreeSysDirect(void* ptr, size_t size, size_t alignment);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    SysAllocPaged* pSrcAlloc;      // 148
    uint64_t unk150;
    uint64_t unk158;
    size_t SysDirectFootprint;     // 160
};
}}

// src: PC_PDB_2019 0x1422f4200
bool Scaleform::HeapPT::SysAllocWrapper::FreeSysDirect(void* ptr, size_t size, size_t alignment) {
    SysDirectFootprint -= size;
    return pSrcAlloc->FreeSysDirect(ptr, size, alignment);
}
}   // namespace f4m_1422f4200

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

// @f4 0x1422f4220
// Scaleform::HeapPT::SysAllocGranulator::GetBase   heappt_root.cpp:175
namespace f4m_1422f4230 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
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


void HeapPT_SysAllocGranulator_GetBase(Object* apArg1)
{
    apArg1->m8->m0->vf9();
}
}   // namespace f4m_1422f4230

// @f4 0x1422f4230
// Scaleform::HeapPT::Bookkeeper::GetFootprint   heappt_bookkeeper.h:57
namespace f4m_1422f4240 {
struct Object;

struct Object
{
    uint8_t pad0[0x650];
    void* m650; // +0x650
};


void* HeapPT_Bookkeeper_GetFootprint(Object* apArg1)
{
    return apArg1->m650;
}
}   // namespace f4m_1422f4240

// @f4 0x1422f4240
// Scaleform::HeapPT::Granulator::GetFootprint   heappt_granulator.h:125
namespace f4m_1422f4250 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};


void* HeapPT_Granulator_GetFootprint(Object* apArg1)
{
    return apArg1->m90;
}
}   // namespace f4m_1422f4250

// @f4 0x1422f4250
// Scaleform::HeapPT::Starter::GetFootprint   heappt_starter.h:73
namespace f4m_1422f4260 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};


void* HeapPT_Starter_GetFootprint(Object* apArg1)
{
    return apArg1->m90;
}
}   // namespace f4m_1422f4260

// @f4 0x1422f4260
// Scaleform::HeapPT::SysAllocGranulator::GetFootprint   heappt_root.cpp:171
namespace f4m_1422f4270 {
struct Inner_1422f4270
{
    uint8_t unk00[0x90];
    uint64_t value;              
};

struct Outer_1422f4270
{
    uint64_t unk00;
    Inner_1422f4270* inner;      
    uint8_t unk10[0x20];
    uint64_t offset;             
};

uint64_t HeapPT_SysAllocGranulator_GetFootprint(Outer_1422f4270* self)
{
    return self->inner->value + self->offset;
}
}   // namespace f4m_1422f4270

// @f4 0x1422f4270
// Scaleform::HeapPT::SysAllocWrapper::GetFootprint   heappt_root.cpp:268
namespace f4m_1422f4280 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x148];
    Object2* m148; // +0x148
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
    virtual void vf11();
};


void HeapPT_SysAllocWrapper_GetFootprint(Object* apArg1)
{
    apArg1->m148->vf11();
}
}   // namespace f4m_1422f4280

// @f4 0x1422f4280
// Scaleform::HeapPT::SysAllocGranulator::GetInfo   heappt_root.cpp:77
namespace f4m_1422f4290 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};


void* HeapPT_SysAllocGranulator_GetInfo(Object2* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    apArg2->m10 = 0;
    apArg2->m18 = apArg1->m10;
    void* value = apArg1->m18;
    apArg2->m28 = 1;
    apArg2->m20 = value;
    return value;
}
}   // namespace f4m_1422f4290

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

// @f4 0x1422f42f0
// Scaleform::HeapPT::SysAllocGranulator::GetSize   heappt_root.cpp:176
namespace f4m_1422f4300 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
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


void HeapPT_SysAllocGranulator_GetSize(Object* apArg1)
{
    apArg1->m8->m0->vf10();
}
}   // namespace f4m_1422f4300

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

// @f4 0x1422f44e0
// Scaleform::HeapPT::SysAllocWrapper::GetUsedSpace   heappt_root.cpp:269
namespace f4m_1422f44f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};


void* HeapPT_SysAllocWrapper_GetUsedSpace(Object* apArg1)
{
    return apArg1->m160;
}
}   // namespace f4m_1422f44f0

// @f4 0x1422f45d0
// Scaleform::HeapPT::SysAllocGranulator::ReallocInPlace   heappt_root.cpp:104
namespace f4m_1422f45e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void HeapPT_Granulator_ReallocInPlace(void*);

void HeapPT_SysAllocGranulator_ReallocInPlace(Object* apArg1)
{
    HeapPT_Granulator_ReallocInPlace(apArg1->m8);
}
}   // namespace f4m_1422f45e0

// @f4 0x1422f45e0
// Scaleform::HeapPT::SysAllocWrapper::ReallocInPlace   heappt_root.cpp:222
namespace f4m_1422f45f0 {
// src: PC_PDB_2019 0x1422f45f0
// Scaleform::HeapPT::SysAllocWrapper::ReallocInPlace

namespace Scaleform { namespace HeapPT {

class SysAllocPaged
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);    // slot 6 (0x30)
};

class SysAllocWrapper : public SysAllocPaged
{
public:
    virtual void reservedSlot();
    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);

private:
    unsigned char m_state[0x140];       // 0x08
    SysAllocPaged* m_pagedAlloc;        // 0x148
    unsigned char m_gap[0x10];          // 0x150
    unsigned __int64 m_allocated;       // 0x160
};

bool SysAllocWrapper::ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align)
{
    m_allocated += newSize - oldSize;
    return m_pagedAlloc->ReallocInPlace(oldPtr, oldSize, newSize, align);
}

} } // namespace Scaleform::HeapPT
}   // namespace f4m_1422f45f0

// @f4 0x1422f4600
// Scaleform::HeapPT::PageTable::SetStarter   heappt_pagetable.h:189
namespace f4m_1422f4610 {
// src: PC_PDB_2019 0x1422f4610
namespace Scaleform { namespace HeapPT { class Starter; } }
namespace Scaleform {
namespace HeapPT {
class PageTable {
public:
    void SetStarter(class Scaleform::HeapPT::Starter *);
};
}
}

void Scaleform::HeapPT::PageTable::SetStarter(class Scaleform::HeapPT::Starter * value)
{
    *reinterpret_cast<class Scaleform::HeapPT::Starter **>(const_cast<char*>(reinterpret_cast<const char*>(this))) = value;
}
}   // namespace f4m_1422f4610

// @f4 0x1422f4610
// Scaleform::HeapPT::SysAllocGranulator::VisitMem   heappt_root.cpp:158
namespace f4m_1422f4620 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void HeapPT_Granulator_VisitMem(void*, void*, int, int);

void HeapPT_SysAllocGranulator_VisitMem(Object* apArg1, void* apArg2)
{
    HeapPT_Granulator_VisitMem(apArg1->m8, apArg2, 0, 1);
}
}   // namespace f4m_1422f4620

// @f4 0x1422f4630
// Scaleform::HeapPT::SysAllocWrapper::VisitMem   heappt_root.cpp:241
namespace f4m_1422f4640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x148];
    Object2* m148; // +0x148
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
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};


void HeapPT_SysAllocWrapper_VisitMem(Object* apArg1)
{
    apArg1->m148->vf13();
}
}   // namespace f4m_1422f4640

// @f4 0x1422f46c0
// Scaleform::HeapPT::SysAllocGranulator::VisitSegments   heappt_root.cpp:166
namespace f4m_1422f46d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void HeapPT_Granulator_VisitSegments(void*);

void HeapPT_SysAllocGranulator_VisitSegments(Object* apArg1)
{
    HeapPT_Granulator_VisitSegments(apArg1->m8);
}
}   // namespace f4m_1422f46d0

// @f4 0x1422f46d0
// Scaleform::HeapPT::SysAllocWrapper::VisitSegments   heappt_root.cpp:247
namespace f4m_1422f46e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x148];
    Object2* m148; // +0x148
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
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};


void HeapPT_SysAllocWrapper_VisitSegments(Object* apArg1)
{
    apArg1->m148->vf14();
}
}   // namespace f4m_1422f46e0

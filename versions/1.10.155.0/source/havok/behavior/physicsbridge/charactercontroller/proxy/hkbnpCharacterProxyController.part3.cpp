#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419bf8b0
// hkbnpCharacterProxyController::hkbnpCharacterProxyController   hkbnpcharacterproxycontroller.cpp:22
namespace f4m_1419bf8c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x70];
    void* m70; // +0x70
    uint8_t pad78[0x29];
    unsigned char ma1; // +0xa1
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142de9bd8[];
void hknpWorld_commitAddBodies(void*);
void hkbnpCharacterController_ctor(void*, void*, void*);
void* hknpCharacterProxy_ctor(void*, void*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbnpCharacterProxyController_ctor(Object* apArg1, void* apArg2, Object2* apArg3)
{
    hkbnpCharacterController_ctor(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_142de9bd8;
    apArg1->m50 = 0;
    apArg3->ma1 = 1;
    Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->vf1(0x130);
    void* value5 = 0;
    if (result3 != 0)
    {
        void* result4 = hknpCharacterProxy_ctor(result3, apArg3);
        value5 = result4;
    }
    if (apArg1->m50 != 0 && (void*)apArg1->m50 != (void*)value5)
    {
        HkRemoveReference(apArg1->m50);
    }
    apArg1->m50 = value5;
    hknpWorld_commitAddBodies(apArg3->m70);
    return apArg1;
}
}   // namespace f4m_1419bf8c0

// @f4 0x1419bfcc0
// hkbnpCharacterProxyController::getPosition   hkbnpcharacterproxycontroller.cpp:85
namespace f4m_1419bfcd0 {
struct Holder_1419bfcd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t* unk50;      
};

struct Inner_1419bfcd0
{
    uint8_t unk00[0x70]; 
    __m128 value;        
};

void hkbnpCharacterProxyController_getPosition(Holder_1419bfcd0* holder, __m128* out)
{
    Inner_1419bfcd0* inner = (Inner_1419bfcd0*)holder->unk50;
    *out = inner->value;
}
}   // namespace f4m_1419bfcd0

// @f4 0x1419bfce0
// hkbnpCharacterProxyController::setPosition   hkbnpcharacterproxycontroller.cpp:90
namespace f4m_1419bfcf0 {
struct Target_1419bfcf0
{
    uint8_t unk00[0x70];   
    __m128 value;          
};

struct Owner_1419bfcf0
{
    uint8_t unk00[0x50];   
    Target_1419bfcf0* target; 
};

void hkbnpCharacterProxyController_setPosition(Owner_1419bfcf0* owner, const __m128* src)
{
    owner->target->value = *src;
}
}   // namespace f4m_1419bfcf0

// @f4 0x1419bfd00
// hkbnpCharacterProxyController::getLinearVelocity   hkbnpcharacterproxycontroller.cpp:96
namespace f4m_1419bfd10 {
struct Holder_1419bfd10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t* ptr;      
};

void hkbnpCharacterProxyController_getLinearVelocity(Holder_1419bfd10* holder, __m128* out)
{
    *out = *(__m128*)(holder->ptr + 0xa0);
}
}   // namespace f4m_1419bfd10

// @f4 0x1419bfd20
// hkbnpCharacterProxyController::checkSupport   hkbnpcharacterproxycontroller.cpp:102
namespace f4m_1419bfd30 {
// src: PC_PDB_2019 0x1419bfd30

extern void* DAT_142c4cec8;
extern const __declspec(align(16)) __m128 DAT_143828670;
extern "C" char hkContainerHeapAllocator_s_alloc[];

extern "C" void hknpCharacterProxy_checkSupportWithCollector(void* target, void* arg, void* source, void* collector);

struct Context_1419bfd30
{
    unsigned char unk00[0x20];
    unsigned char unk20;
    unsigned char flag21;
    unsigned char unk22[0x0e];
    __m128 vector30;
    unsigned char unk40[0x10];
    void* characterProxy;
};

struct Output_1419bfd30
{
    __m128 vector00;
};

struct Query_1419bfd30
{
    __m128 unk00;
    __m128 unk10;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned short unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned __int64 unk38;
    unsigned int unk40;
    unsigned short unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
};

struct HitBuffer_1419bfd30
{
    Query_1419bfd30 elements[10];
};

struct Collector_1419bfd30
{
    void* vtbl;
    int numHits;
    int pad0c;
    __m128 vec10;
    void* resultBuffer;
    unsigned int unk28;
    int status;
};

struct AllocatorVtbl
{
    void* dtor;
    void* blockAlloc;
    void* blockFree;
    void* bufAlloc;
    void* bufFree;
};

bool hkbnpCharacterProxyController_checkSupport(Context_1419bfd30* context, void* arg, float timestep, Output_1419bfd30* out)
{
    HitBuffer_1419bfd30 buffer;
    Collector_1419bfd30 collector;
    int zero = 0;

    collector.resultBuffer = &buffer;
    collector.numHits = zero;
    collector.vtbl = &DAT_142c4cec8;
    collector.status = 0x8000000a;

    __m128 zeroVector = _mm_setzero_ps();
    Query_1419bfd30* query = buffer.elements;
    unsigned int remaining = zero + 9;
    unsigned short mask = 0xffff;

    do
    {
        --remaining;
        query->unk58 = (unsigned __int64)zero;
        query->unk00 = zeroVector;
        query->unk10 = zeroVector;
        query->unk20 = 0x7f7fffee;
        query->unk28 = 0x7fffffff;
        query->unk30 = 0xffffffff;
        query->unk2c = mask;
        query->unk34 = (unsigned int)zero;
        query->unk38 = (unsigned __int64)zero;
        query->unk40 = 0x7fffffff;
        query->unk48 = 0xffffffff;
        query->unk44 = mask;
        query->unk4c = (unsigned int)zero;
        query->unk50 = (unsigned __int64)zero;
        ++query;
    } while ((int)remaining >= 0);

    collector.unk28 = (unsigned int)zero;
    collector.vec10 = DAT_143828670;
    hknpCharacterProxy_checkSupportWithCollector(context->characterProxy, arg, &context->unk20, &collector);

    int status = collector.status;
    collector.vtbl = &DAT_142c4cec8;
    collector.vec10 = DAT_143828670;
    collector.unk28 = (unsigned int)zero;

    if (status >= 0)
    {
        AllocatorVtbl* alloc = *(AllocatorVtbl**)hkContainerHeapAllocator_s_alloc;
        ((void(__fastcall*)(void*, void*, int))alloc->bufFree)(
            hkContainerHeapAllocator_s_alloc, collector.resultBuffer, (status & 0x3fffffff) * 0x60);
    }

    bool supported = context->flag21 != (unsigned char)zero;
    if (supported)
        out->vector00 = context->vector30;
    return supported;
}
}   // namespace f4m_1419bfd30

// @f4 0x1419bfe70
// hkbnpCharacterProxyController::getBodyId   hkbnpcharacterproxycontroller.cpp:117
namespace f4m_1419bfe80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object3
{
    int m0; // +0x0
};


void* hkbnpCharacterProxyController_getBodyId(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m50->m30;
    return apArg2;
}
}   // namespace f4m_1419bfe80

// @f4 0x1419bfe90
// hkStepInfo::hkStepInfo   hkstepinfo.h:18
namespace f4m_1419bfea0 {
// src: PC_PDB_2019 0x1419bfea0  hkStepInfo::hkStepInfo()
struct hkStepInfo_ctor
{
    hkStepInfo_ctor();
};

hkStepInfo_ctor::hkStepInfo_ctor()
{
}
}   // namespace f4m_1419bfea0

// @f4 0x1419c0000
// hknpCharacterProxy::checkSupport   hknpcharacterproxy.inl:57
namespace f4m_1419c0010 {
struct Hit_1419c0010
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint16_t unk2c;
    uint16_t unk2e;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint16_t unk44;
    uint16_t unk46;
    uint32_t unk48;
    uint32_t unk4c;
    uint64_t unk50;
    uint64_t unk58;
};

struct hknpAllHitsCollector_1419c0010
{
    void* vptr;
    uint32_t unk08;
    uint32_t unk0c;
    __m128 filter;
    Hit_1419c0010* hits;
    uint32_t size;
    uint32_t capacity;
};

struct Allocator_1419c0010
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t byteCount);
};

extern __m128 DAT_143828670;
extern uint8_t DAT_142c4cec8[];
extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hknpCharacterProxy_checkSupportWithCollector(void* arg1, void* arg2, void* arg3, hknpAllHitsCollector_1419c0010* collector);

static inline Allocator_1419c0010* GlobalAllocator_1419c0010()
{
    return reinterpret_cast<Allocator_1419c0010*>(hkContainerHeapAllocator_s_alloc);
}

void hknpCharacterProxy_checkSupport(void* arg1, void* arg2, void* arg3)
{
    hknpAllHitsCollector_1419c0010 collector;
    Hit_1419c0010 hits[10];
    void** vptrSlot = &collector.vptr;

    collector.hits = hits;
    collector.capacity = 0x8000000a;
    collector.unk08 = 0;
    *vptrSlot = DAT_142c4cec8;

    const __m128 zero = _mm_setzero_ps();
    Hit_1419c0010* current = hits;
    int count = 9;
    do {
        --count;
        current->unk58 = 0;
        current->unk00 = zero;
        current->unk10 = zero;
        current->unk20 = 0x7f7fffee;
        current->unk28 = 0x7fffffff;
        current->unk30 = 0xffffffff;
        current->unk2c = 0xffff;
        current->unk34 = 0;
        current->unk38 = 0;
        current->unk40 = 0x7fffffff;
        current->unk48 = 0xffffffff;
        current->unk44 = 0xffff;
        current->unk4c = 0;
        current->unk50 = 0;
        ++current;
    } while (count >= 0);

    collector.filter = DAT_143828670;
    collector.size = 0;
    hknpCharacterProxy_checkSupportWithCollector(arg1, arg2, arg3, &collector);

    uint32_t capacity = collector.capacity;
    *vptrSlot = DAT_142c4cec8;
    collector.size = 0;
    collector.filter = DAT_143828670;

    if ((int)capacity >= 0)
        GlobalAllocator_1419c0010()->Free(collector.hits, (capacity & 0x3fffffff) * 96);
}
}   // namespace f4m_1419c0010

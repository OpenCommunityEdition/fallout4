#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9500
// hkxAnimatedVector::staticClass   hkxanimatedvectorreflection.cpp:64
namespace f4m_141ab9510 {
extern unsigned char hkxAnimatedVectorClass_f[];

void* hkxAnimatedVector_staticClass()
{
    return hkxAnimatedVectorClass_f;
}
}   // namespace f4m_141ab9510

// @f4 0x141ab9510
// finishLoadedObjecthkxAnimatedVector   hkxanimatedvectorreflection.cpp:71
namespace f4m_141ab9520 {
extern uint8_t DAT_142e07550;

void finishLoadedObjecthkxAnimatedVector_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07550;
    }
}
}   // namespace f4m_141ab9520

// @f4 0x141ab9530
// cleanupLoadedObjecthkxAnimatedVector   hkxanimatedvectorreflection.cpp:77
namespace f4m_141ab9540 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxAnimatedVector_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9540

// @f4 0x141ab9540
// getVtablehkxAnimatedVector   hkxanimatedvectorreflection.cpp:81
namespace f4m_141ab9550 {
extern unsigned char DAT_142e07550[];

void* getVtablehkxAnimatedVector_f()
{
    return DAT_142e07550;
}
}   // namespace f4m_141ab9550

// @f4 0x141ab9550
// hkxAnimatedVector::hkxAnimatedVector   hkxanimatedvector.h:27
namespace f4m_141ab9560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e07550[];

Object* hkxAnimatedVector_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e07550;
    return apArg1;
}
}   // namespace f4m_141ab9560

// @f4 0x141ab9560
// hkxAnimatedVector::~hkxAnimatedVector
namespace f4m_141ab9570 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkxAnimatedVector_dtor(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141ab9570

// @f4 0x141ab95d0
// hkxAnimatedVector::operator delete   hkxanimatedvector.h:23
namespace f4m_141ab95e0 {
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

void hkxAnimatedVector_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab95e0

// @f4 0x141ab9620
// hkxAnimatedVector::`scalar deleting destructor'
namespace f4m_141ab9630 {
struct Object_141ab9630;
struct Object2_141ab9630;
struct Object3_141ab9630;
struct Object4_141ab9630;

struct Object_141ab9630
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2_141ab9630
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3_141ab9630
{
    uint8_t pad0[0x58];
    Object4_141ab9630* m58; // +0x58
};

struct Object4_141ab9630
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object_141ab9630*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

Object_141ab9630* hkxAnimatedVector_scalar_deleting_destructor(Object_141ab9630* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2_141ab9630*)hkContainerHeapAllocator_s_alloc)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3_141ab9630* result2 = (Object3_141ab9630*)((Object3_141ab9630*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace f4m_141ab9630

// @f4 0x142aeabc0
// `dynamic initializer for 'hkxAnimatedVectorClass''   hkxanimatedvectorreflection.cpp:61
namespace f4m_142aeabd0 {
extern unsigned char hkxAnimatedVectorClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAnimatedVectorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedVectorClass()
{
    hkClass_ctor(hkxAnimatedVectorClass_f, "hkxAnimatedVector", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkxAnimatedVectorClass_Members_f, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aeabd0

// @f4 0x142aeac30
// `dynamic initializer for 'hkxAnimatedVectorClass_Members''   hkxanimatedvectorreflection.cpp:44
namespace f4m_142aeac40 {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t DAT_143840fb8;

void init_hkxAnimatedVectorClass_Members()
{
    DAT_143840fb8 = hkxAttributeHintEnum;
}
}   // namespace f4m_142aeac40

// @f4 0x142aeac40
// `dynamic initializer for 'hkxAnimatedVectorTypeInfo''   hkxanimatedvectorreflection.cpp:103
namespace f4m_142aeac50 {

extern uint64_t DAT_145b0cd38;
extern const char* hkxAnimatedVectorTypeInfo_f;
extern void* DAT_145b0cd30;
extern const char* DAT_145b0cd18;
extern void (*DAT_145b0cd20)();
extern void (*DAT_145b0cd28)();

void* getVtablehkxAnimatedVector_f();
void finishLoadedObjecthkxAnimatedVector_f();
void cleanupLoadedObjecthkxAnimatedVector_f();

// Fills a global class descriptor record.
void init_hkxAnimatedVectorTypeInfo()
{
    void* parent = getVtablehkxAnimatedVector_f();
    DAT_145b0cd38 = 0x28;
    hkxAnimatedVectorTypeInfo_f = "hkxAnimatedVector";
    DAT_145b0cd18 = "!hkxAnimatedVector";
    DAT_145b0cd20 = finishLoadedObjecthkxAnimatedVector_f;
    DAT_145b0cd28 = cleanupLoadedObjecthkxAnimatedVector_f;
    DAT_145b0cd30 = parent;
}

}   // namespace f4m_142aeac50

#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9330
// finishLoadedObjecthkxAnimatedFloat   hkxanimatedfloatreflection.cpp:71
namespace f4m_141ab9340 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e07510;

void finishLoadedObjecthkxAnimatedFloat_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07510;
    }
}
}   // namespace f4m_141ab9340

// @f4 0x141ab9350
// cleanupLoadedObjecthkxAnimatedFloat   hkxanimatedfloatreflection.cpp:77
namespace f4m_141ab9360 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedFloat_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9360

// @f4 0x141ab9360
// getVtablehkxAnimatedFloat   hkxanimatedfloatreflection.cpp:81
namespace f4m_141ab9370 {
extern unsigned char DAT_142e07510[];

void* getVtablehkxAnimatedFloat_f()
{
    return DAT_142e07510;
}
}   // namespace f4m_141ab9370

// @f4 0x141ab9370
// hkEnum<enum hkxAttribute::Hint,unsigned char>::hkEnum<enum hkxAttribute::Hint,unsigned char>   hkbasetypes.h:749
namespace f4m_141ab9380 {
// src: PC_PDB_2019 0x141ab9380  hkEnum<hkxAttribute::Hint,unsigned char>::hkEnum<hkxAttribute::Hint,unsigned char>()
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141ab9380

// @f4 0x141ab9380
// hkxAnimatedFloat::hkxAnimatedFloat   hkxanimatedfloat.h:27
namespace f4m_141ab9390 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e07510[];

Object* hkxAnimatedFloat_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e07510;
    return apArg1;
}
}   // namespace f4m_141ab9390

// @f4 0x141ab9390
// hkxAnimatedFloat::~hkxAnimatedFloat
namespace f4m_141ab93a0 {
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

void hkxAnimatedFloat_dtor(IntBuffer1415d86a0* buffer)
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
}   // namespace f4m_141ab93a0

// @f4 0x141ab9400
// hkxAnimatedFloat::operator delete   hkxanimatedfloat.h:23
namespace f4m_141ab9410 {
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

void hkxAnimatedFloat_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab9410

// @f4 0x141ab9450
// hkxAnimatedFloat::`scalar deleting destructor'
namespace f4m_141ab9460 {
struct Object_141ab9460;
struct Object2_141ab9460;
struct Object3_141ab9460;
struct Object4_141ab9460;

struct Object_141ab9460
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2_141ab9460
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3_141ab9460
{
    uint8_t pad0[0x58];
    Object4_141ab9460* m58; // +0x58
};

struct Object4_141ab9460
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object_141ab9460*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

Object_141ab9460* hkxAnimatedFloat_scalar_deleting_destructor(Object_141ab9460* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2_141ab9460*)hkContainerHeapAllocator_s_alloc)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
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
        Object3_141ab9460* result2 = (Object3_141ab9460*)((Object3_141ab9460*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace f4m_141ab9460

// @f4 0x141ab94f0
// hkxAnimatedFloat::getClassType   hkxanimatedfloat.h:29
namespace f4m_141ab9500 {
extern unsigned char hkxAnimatedFloatClass_f[];

void* hkxAnimatedFloat_getClassType()
{
    return hkxAnimatedFloatClass_f;
}
}   // namespace f4m_141ab9500

// @f4 0x142aeaae0
// `dynamic initializer for 'hkxAnimatedFloatClass''   hkxanimatedfloatreflection.cpp:61
namespace f4m_142aeaaf0 {
extern unsigned char hkxAnimatedFloatClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAnimatedFloatClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedFloatClass()
{
    hkClass_ctor(hkxAnimatedFloatClass_f, "hkxAnimatedFloat", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkxAnimatedFloatClass_Members_f, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aeaaf0

// @f4 0x142aeab50
// `dynamic initializer for 'hkxAnimatedFloatClass_Members''   hkxanimatedfloatreflection.cpp:44
namespace f4m_142aeab60 {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t DAT_143840f38;

void init_hkxAnimatedFloatClass_Members()
{
    DAT_143840f38 = hkxAttributeHintEnum;
}
}   // namespace f4m_142aeab60

// @f4 0x142aeab60
// `dynamic initializer for 'hkxAnimatedFloatTypeInfo''   hkxanimatedfloatreflection.cpp:103
namespace f4m_142aeab70 {

extern uint64_t DAT_145b0ccb8;
extern const char* hkxAnimatedFloatTypeInfo_f;
extern void* DAT_145b0ccb0;
extern const char* DAT_145b0cc98;
extern void (*DAT_145b0cca0)();
extern void (*DAT_145b0cca8)();

void* getVtablehkxAnimatedFloat_f();
void finishLoadedObjecthkxAnimatedFloat_2();
void cleanupLoadedObjecthkxAnimatedFloat_2();

// Fills a global class descriptor record.
void init_hkxAnimatedFloatTypeInfo()
{
    void* parent = getVtablehkxAnimatedFloat_f();
    DAT_145b0ccb8 = 0x28;
    hkxAnimatedFloatTypeInfo_f = "hkxAnimatedFloat";
    DAT_145b0cc98 = "!hkxAnimatedFloat";
    DAT_145b0cca0 = finishLoadedObjecthkxAnimatedFloat_2;
    DAT_145b0cca8 = cleanupLoadedObjecthkxAnimatedFloat_2;
    DAT_145b0ccb0 = parent;
}

}   // namespace f4m_142aeab70

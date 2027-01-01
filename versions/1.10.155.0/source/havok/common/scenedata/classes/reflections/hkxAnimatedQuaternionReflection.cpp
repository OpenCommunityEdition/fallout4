#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab96d0
// finishLoadedObjecthkxAnimatedQuaternion   hkxanimatedquaternionreflection.cpp:67
namespace f4m_141ab96e0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e075b8;

void finishLoadedObjecthkxAnimatedQuaternion_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e075b8;
    }
}
}   // namespace f4m_141ab96e0

// @f4 0x141ab96f0
// cleanupLoadedObjecthkxAnimatedQuaternion   hkxanimatedquaternionreflection.cpp:73
namespace f4m_141ab9700 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedQuaternion_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9700

// @f4 0x141ab9700
// getVtablehkxAnimatedQuaternion   hkxanimatedquaternionreflection.cpp:77
namespace f4m_141ab9710 {
extern unsigned char DAT_142e075b8[];

void* getVtablehkxAnimatedQuaternion_f()
{
    return DAT_142e075b8;
}
}   // namespace f4m_141ab9710

// @f4 0x141ab9710
// hkxAnimatedQuaternion::hkxAnimatedQuaternion   hkxanimatedquaternion.h:25
namespace f4m_141ab9720 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e075b8[];

Object* hkxAnimatedQuaternion_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e075b8;
    return apArg1;
}
}   // namespace f4m_141ab9720

// @f4 0x141ab9720
// hkxAnimatedQuaternion::~hkxAnimatedQuaternion
namespace f4m_141ab9730 {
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

void hkxAnimatedQuaternion_dtor(IntBuffer1415d86a0* buffer)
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
}   // namespace f4m_141ab9730

// @f4 0x141ab9790
// hkxAnimatedQuaternion::operator delete   hkxanimatedquaternion.h:21
namespace f4m_141ab97a0 {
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

void hkxAnimatedQuaternion_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab97a0

// @f4 0x141ab97e0
// hkxAnimatedQuaternion::`scalar deleting destructor'
namespace f4m_141ab97f0 {
struct Object_141ab97f0;
struct Object2_141ab97f0;
struct Object3_141ab97f0;
struct Object4_141ab97f0;

struct Object_141ab97f0
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2_141ab97f0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3_141ab97f0
{
    uint8_t pad0[0x58];
    Object4_141ab97f0* m58; // +0x58
};

struct Object4_141ab97f0
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object_141ab97f0*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

Object_141ab97f0* hkxAnimatedQuaternion_scalar_deleting_destructor(Object_141ab97f0* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2_141ab97f0*)hkContainerHeapAllocator_s_alloc)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3_141ab97f0* result2 = (Object3_141ab97f0*)((Object3_141ab97f0*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace f4m_141ab97f0

// @f4 0x142aeaca0
// `dynamic initializer for 'hkxAnimatedQuaternionClass''   hkxanimatedquaternionreflection.cpp:57
namespace f4m_142aeacb0 {
extern unsigned char hkxAnimatedQuaternionClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAnimatedQuaternionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedQuaternionClass()
{
    hkClass_ctor(hkxAnimatedQuaternionClass_f, "hkxAnimatedQuaternion", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkxAnimatedQuaternionClass_Members, 1, 0, 0, 0, 2);
}
}   // namespace f4m_142aeacb0

// @f4 0x142aead10
// `dynamic initializer for 'hkxAnimatedQuaternionTypeInfo''   hkxanimatedquaternionreflection.cpp:99
namespace f4m_142aead20 {
// src: Havok 2014 SDK (class name hkxAnimatedQuaternion)
// Static records of the hkxAnimatedQuaternion class: name, memory-tracker name, value, and object size.
extern const char* hkxAnimatedQuaternionTypeInfo_f;
extern const char* DAT_145b0cd98;
extern void* DAT_145b0cda0;
extern void* DAT_145b0cda8;
extern void* DAT_145b0cdb0;
extern int64_t DAT_145b0cdb8;
extern char finishLoadedObjecthkxAnimatedQuaternion_2;
extern char cleanupLoadedObjecthkxAnimatedQuaternion_2;
void* getVtablehkxAnimatedQuaternion_f(void);

// Fills the static class record for hkxAnimatedQuaternion (32-byte object).
void init_hkxAnimatedQuaternionTypeInfo(void) {
  void* parent = getVtablehkxAnimatedQuaternion_f();
  DAT_145b0cdb8 = 0x20;
  hkxAnimatedQuaternionTypeInfo_f = "hkxAnimatedQuaternion";
  DAT_145b0cd98 = "!hkxAnimatedQuaternion";
  DAT_145b0cda0 = &finishLoadedObjecthkxAnimatedQuaternion_2;
  DAT_145b0cda8 = &cleanupLoadedObjecthkxAnimatedQuaternion_2;
  DAT_145b0cdb0 = parent;
}
}   // namespace f4m_142aead20

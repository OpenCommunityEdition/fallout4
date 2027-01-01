#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418b8c10
// finishLoadedObjecthkaAnimationBinding   hkaanimationbindingreflection.cpp:110
namespace f4m_1418b8c20 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142dce238[];

void finishLoadedObjecthkaAnimationBinding_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142dce238);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_1418b8c20

// @f4 0x1418b8c40
// cleanupLoadedObjecthkaAnimationBinding   hkaanimationbindingreflection.cpp:116
namespace f4m_1418b8c50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaAnimationBinding_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418b8c50

// @f4 0x1418b8c50
// getVtablehkaAnimationBinding   hkaanimationbindingreflection.cpp:120
namespace f4m_1418b8c60 {
// The vtable installed on an hkaAnimationBinding object. src: RTTI (??_7hkaAnimationBinding@@6B@)
extern void* DAT_142dce238;

// The reflection helper's wrapper: a vtable pointer, an unknown qword, then a string subobject at +0x10.
struct hkaAnimationBindingReflection
{
    void* m_vtable;  // 00
    void* m_unknown08;  // 08
    void* m_string;  // 10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* m_unknown50;  // 50
    void* m_unknown58;  // 58
};

// The string constructor, taking the address of the subobject at +0x10.
void hkStringPtr_ctor(void* object, int);

// Fills in a local reflection wrapper with the class's vtable and returns its vtable slot.
// src: PC_PDB_2019 0x1418b8c60
void* getVtablehkaAnimationBinding()
{
    hkaAnimationBindingReflection u;
    u.m_vtable = &DAT_142dce238;
    hkStringPtr_ctor(&u.m_string, 0);
    return u.m_vtable;
}
}   // namespace f4m_1418b8c60

// @f4 0x142ae2240
// `dynamic initializer for 'hkaAnimationBindingClass''   hkaanimationbindingreflection.cpp:100
namespace f4m_142ae2250 {
extern unsigned char hkaAnimationBindingEnums[];
extern unsigned char hkaAnimationBinding_Default[];
extern unsigned char hkaAnimationBindingClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaAnimationBindingClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkaAnimationBindingClass()
{
    hkClass_ctor(hkaAnimationBindingClass_f, "hkaAnimationBinding", hkReferencedObjectClass_f, 88, 0, 0, hkaAnimationBindingEnums, 1, hkaAnimationBindingClass_Members_f, 6, hkaAnimationBinding_Default, 0, 0, 3);
}
}   // namespace f4m_142ae2250

// @f4 0x142ae22c0
// `dynamic initializer for 'hkaAnimationBindingClass_Members''   hkaanimationbindingreflection.cpp:62
namespace f4m_142ae22d0 {
extern uint64_t hkaAnimationBindingBlendHintEnum;
extern uint64_t DAT_1438320b8;

void init_hkaAnimationBindingClass_Members()
{
    DAT_1438320b8 = hkaAnimationBindingBlendHintEnum;
}
}   // namespace f4m_142ae22d0

// @f4 0x142ae22d0
// `dynamic initializer for 'hkaAnimationBindingTypeInfo''   hkaanimationbindingreflection.cpp:142
namespace f4m_142ae22e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaAnimationBinding_f();
void finishLoadedObjecthkaAnimationBinding_f();
void cleanupLoadedObjecthkaAnimationBinding_f();

extern const char* hkaAnimationBindingTypeInfo_f;
extern const char* DAT_145b07348;
extern void (*DAT_145b07350)();
extern void (*DAT_145b07358)();
extern void* DAT_145b07360;
extern uint64_t DAT_145b07368;

void init_hkaAnimationBindingTypeInfo()
{
    void* parent = getVtablehkaAnimationBinding_f();
    DAT_145b07368 = 0x58;
    hkaAnimationBindingTypeInfo_f = "hkaAnimationBinding";
    DAT_145b07348 = "!hkaAnimationBinding";
    DAT_145b07350 = finishLoadedObjecthkaAnimationBinding_f;
    DAT_145b07358 = cleanupLoadedObjecthkaAnimationBinding_f;
    DAT_145b07360 = parent;
}
}   // namespace f4m_142ae22e0

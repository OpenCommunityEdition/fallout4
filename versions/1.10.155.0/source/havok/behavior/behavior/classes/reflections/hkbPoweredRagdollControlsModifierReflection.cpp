#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5cd0
// hkbPoweredRagdollControlsModifier::staticClass   hkbpoweredragdollcontrolsmodifierreflection.cpp:150
namespace f4m_141de5ce0 {
extern unsigned char hkbPoweredRagdollControlsModifierClass_f[];

void* hkbPoweredRagdollControlsModifier_staticClass()
{
    return hkbPoweredRagdollControlsModifierClass_f;
}
}   // namespace f4m_141de5ce0

// @f4 0x141de5ce0
// finishLoadedObjecthkbPoweredRagdollControlsModifier   hkbpoweredragdollcontrolsmodifierreflection.cpp:157
namespace f4m_141de5cf0 {
void hkbPoweredRagdollControlsModifier_ctor(void* object);

void finishLoadedObjecthkbPoweredRagdollControlsModifier_f(void* object)
{
    if (object != 0)
        hkbPoweredRagdollControlsModifier_ctor(object);
}
}   // namespace f4m_141de5cf0

// @f4 0x141de5d00
// cleanupLoadedObjecthkbPoweredRagdollControlsModifier   hkbpoweredragdollcontrolsmodifierreflection.cpp:163
namespace f4m_141de5d10 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbPoweredRagdollControlsModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5d10

// @f4 0x141de5d10
// getVtablehkbPoweredRagdollControlsModifier   hkbpoweredragdollcontrolsmodifierreflection.cpp:167
namespace f4m_141de5d20 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbPoweredRagdollControlsModifier
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;
    __int64 m_field17;
    __int64 m_field18;

    hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de5d20
void* getVtablehkbPoweredRagdollControlsModifier_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbPoweredRagdollControlsModifier u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de5d20

// @f4 0x142afe4a0
// `dynamic initializer for 'hkbPoweredRagdollControlsModifierClass''   hkbpoweredragdollcontrolsmodifierreflection.cpp:147
namespace f4m_142afe4b0 {
extern unsigned char hkbPoweredRagdollControlsModifier_Default[];
extern unsigned char hkbPoweredRagdollControlsModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbPoweredRagdollControlsModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbPoweredRagdollControlsModifierClass()
{
    hkClass_ctor(hkbPoweredRagdollControlsModifierClass_f, "hkbPoweredRagdollControlsModifier", hkbModifierClass, 160, 0, 0, 0, 0, hkbPoweredRagdollControlsModifierClass_Members, 5, hkbPoweredRagdollControlsModifier_Default, 0, 0, 6);
}
}   // namespace f4m_142afe4b0

// @f4 0x142afe510
// `dynamic initializer for 'hkbPoweredRagdollControlsModifierTypeInfo''   hkbpoweredragdollcontrolsmodifierreflection.cpp:189
namespace f4m_142afe520 {
extern const void* hkbPoweredRagdollControlsModifierTypeInfo_f;
extern const void* DAT_1465687f8;
extern void (*DAT_146568800)();
extern void (*DAT_146568808)();
extern void* DAT_146568810;
extern unsigned __int64 DAT_146568818;
extern char DAT_142ddba10[];
extern char DAT_142e59f20[];
void* getVtablehkbPoweredRagdollControlsModifier_f();
void finishLoadedObjecthkbPoweredRagdollControlsModifier_f();
void cleanupLoadedObjecthkbPoweredRagdollControlsModifier_f();

void init_hkbPoweredRagdollControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbPoweredRagdollControlsModifier_f();
	hkbPoweredRagdollControlsModifierTypeInfo_f = DAT_142ddba10;
	DAT_1465687f8 = DAT_142e59f20;
	DAT_146568800 = finishLoadedObjecthkbPoweredRagdollControlsModifier_f;
	DAT_146568808 = cleanupLoadedObjecthkbPoweredRagdollControlsModifier_f;
	DAT_146568810 = pResult;
	DAT_146568818 = 0xa0;
}
}   // namespace f4m_142afe520

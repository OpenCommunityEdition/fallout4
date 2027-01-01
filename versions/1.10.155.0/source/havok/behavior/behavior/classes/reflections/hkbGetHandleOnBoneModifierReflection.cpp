#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4190
// hkbGetHandleOnBoneModifier::staticClass   hkbgethandleonbonemodifierreflection.cpp:141
namespace f4m_141de41a0 {
extern unsigned char hkbGetHandleOnBoneModifierClass_f[];

void* hkbGetHandleOnBoneModifier_staticClass()
{
    return hkbGetHandleOnBoneModifierClass_f;
}
}   // namespace f4m_141de41a0

// @f4 0x141de41a0
// finishLoadedObjecthkbGetHandleOnBoneModifier   hkbgethandleonbonemodifierreflection.cpp:148
namespace f4m_141de41b0 {
void hkbGetHandleOnBoneModifier_ctor(void* object);

void finishLoadedObjecthkbGetHandleOnBoneModifier_f(void* object)
{
    if (object != 0)
        hkbGetHandleOnBoneModifier_ctor(object);
}
}   // namespace f4m_141de41b0

// @f4 0x141de41c0
// cleanupLoadedObjecthkbGetHandleOnBoneModifier   hkbgethandleonbonemodifierreflection.cpp:154
namespace f4m_141de41d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbGetHandleOnBoneModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de41d0

// @f4 0x142afc9f0
// `dynamic initializer for 'hkbGetHandleOnBoneModifierClass''   hkbgethandleonbonemodifierreflection.cpp:138
namespace f4m_142afca00 {
extern unsigned char hkbGetHandleOnBoneModifierClass_Members[];
extern unsigned char hkbGetHandleOnBoneModifier_Default[];
extern unsigned char hkbGetHandleOnBoneModifierClass_f[];
extern unsigned char hkbModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbGetHandleOnBoneModifierClass()
{
    hkClass_ctor(hkbGetHandleOnBoneModifierClass_f, "hkbGetHandleOnBoneModifier", hkbModifierClass, 112, 0, 0, 0, 0, hkbGetHandleOnBoneModifierClass_Members, 4, hkbGetHandleOnBoneModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afca00

// @f4 0x142afca60
// `dynamic initializer for 'hkbGetHandleOnBoneModifierTypeInfo''   hkbgethandleonbonemodifierreflection.cpp:180
namespace f4m_142afca70 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkbGetHandleOnBoneModifierTypeInfo_f;
const void* getVtablehkbGetHandleOnBoneModifier();
void finishLoadedObjecthkbGetHandleOnBoneModifier_f(void* object, int finishing);
void cleanupLoadedObjecthkbGetHandleOnBoneModifier_f(void* object);

// src: string ("hkbGetHandleOnBoneModifier" type info registration)
void InitTypeInfo_hkbGetHandleOnBoneModifier()
{
    const void* vtable = getVtablehkbGetHandleOnBoneModifier();
    hkbGetHandleOnBoneModifierTypeInfo_f.typeName = "hkbGetHandleOnBoneModifier";
    hkbGetHandleOnBoneModifierTypeInfo_f.scopedName = "!hkbGetHandleOnBoneModifier";
    hkbGetHandleOnBoneModifierTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbGetHandleOnBoneModifier_f;
    hkbGetHandleOnBoneModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbGetHandleOnBoneModifier_f;
    hkbGetHandleOnBoneModifierTypeInfo_f.vtable = vtable;
    hkbGetHandleOnBoneModifierTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142afca70

#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de26d0
// finishLoadedObjecthkbEventDrivenModifier   hkbeventdrivenmodifierreflection.cpp:128
namespace f4m_141de26e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbEventDrivenModifier_ctor(void* apThis);

void finishLoadedObjecthkbEventDrivenModifier_f(void* apThis)
{
	if (apThis)
		hkbEventDrivenModifier_ctor(apThis);
}
}   // namespace f4m_141de26e0

// @f4 0x141de26f0
// cleanupLoadedObjecthkbEventDrivenModifier   hkbeventdrivenmodifierreflection.cpp:134
namespace f4m_141de2700 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventDrivenModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2700

// @f4 0x141de2700
// getVtablehkbEventDrivenModifier   hkbeventdrivenmodifierreflection.cpp:138
namespace f4m_141de2710 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbEventDrivenModifier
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

    hkbEventDrivenModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de2710
void* getVtablehkbEventDrivenModifier_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbEventDrivenModifier u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de2710

// @f4 0x142afbac0
// `dynamic initializer for 'hkbEventDrivenModifierClass''   hkbeventdrivenmodifierreflection.cpp:118
namespace f4m_142afbad0 {
extern unsigned char hkbEventDrivenModifier_Members[];
extern unsigned char hkbEventDrivenModifier_Default[];
extern unsigned char hkbEventDrivenModifierClass_f[];
extern unsigned char hkbModifierWrapperClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventDrivenModifierClass()
{
    hkClass_ctor(hkbEventDrivenModifierClass_f, "hkbEventDrivenModifier", hkbModifierWrapperClass, 112, 0, 0, 0, 0, hkbEventDrivenModifier_Members, 4, hkbEventDrivenModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afbad0

// @f4 0x142afbb30
// `dynamic initializer for 'hkbEventDrivenModifierTypeInfo''   hkbeventdrivenmodifierreflection.cpp:160
namespace f4m_142afbb40 {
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

extern hkTypeInfo hkbEventDrivenModifierTypeInfo_f;
const void* getVtablehkbEventDrivenModifier_f();
void finishLoadedObjecthkbEventDrivenModifier_2(void* object, int finishing);
void cleanupLoadedObjecthkbEventDrivenModifier_2(void* object);

// src: string ("hkbEventDrivenModifier" type info registration)
void InitTypeInfo_hkbEventDrivenModifier()
{
    const void* vtable = getVtablehkbEventDrivenModifier_f();
    hkbEventDrivenModifierTypeInfo_f.typeName = "hkbEventDrivenModifier";
    hkbEventDrivenModifierTypeInfo_f.scopedName = "!hkbEventDrivenModifier";
    hkbEventDrivenModifierTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbEventDrivenModifier_2;
    hkbEventDrivenModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbEventDrivenModifier_2;
    hkbEventDrivenModifierTypeInfo_f.vtable = vtable;
    hkbEventDrivenModifierTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142afbb40

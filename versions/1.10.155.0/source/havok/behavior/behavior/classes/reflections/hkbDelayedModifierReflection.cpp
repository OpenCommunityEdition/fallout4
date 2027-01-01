#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1840
// finishLoadedObjecthkbDelayedModifier   hkbdelayedmodifierreflection.cpp:119
namespace f4m_141de1850 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDelayedModifier_ctor(void* apThis);

void finishLoadedObjecthkbDelayedModifier_f(void* apThis)
{
	if (apThis)
		hkbDelayedModifier_ctor(apThis);
}
}   // namespace f4m_141de1850

// @f4 0x141de1860
// cleanupLoadedObjecthkbDelayedModifier   hkbdelayedmodifierreflection.cpp:125
namespace f4m_141de1870 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDelayedModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1870

// @f4 0x141de1870
// getVtablehkbDelayedModifier   hkbdelayedmodifierreflection.cpp:129
namespace f4m_141de1880 {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph modifier: the first member is its table pointer.
class hkbDelayedModifier
{
public:
    hkbDelayedModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141de1880
void* getVtablehkbDelayedModifier_f()
{
    hkbDelayedModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace f4m_141de1880

// @f4 0x142afb170
// `dynamic initializer for 'hkbDelayedModifierClass''   hkbdelayedmodifierreflection.cpp:109
namespace f4m_142afb180 {
extern unsigned char hkbDelayedModifier_Members[];
extern unsigned char hkbDelayedModifier_Default[];
extern unsigned char hkbDelayedModifierClass_f[];
extern unsigned char hkbModifierWrapperClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbDelayedModifierClass()
{
    hkClass_ctor(hkbDelayedModifierClass_f, "hkbDelayedModifier", hkbModifierWrapperClass, 112, 0, 0, 0, 0, hkbDelayedModifier_Members, 4, hkbDelayedModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afb180

// @f4 0x142afb1e0
// `dynamic initializer for 'hkbDelayedModifierTypeInfo''   hkbdelayedmodifierreflection.cpp:151
namespace f4m_142afb1f0 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void*, int);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t size;
};

extern HavokTypeInfo hkbDelayedModifierTypeInfo_f;
const void* getVtablehkbDelayedModifier_f();
void finishLoadedObjecthkbDelayedModifier_f(void* object, int finishing);
void cleanupLoadedObjecthkbDelayedModifier_f(void* object);

void init_hkbDelayedModifierTypeInfo()
{
    const void* vtable = getVtablehkbDelayedModifier_f();
    hkbDelayedModifierTypeInfo_f.name = "hkbDelayedModifier";
    hkbDelayedModifierTypeInfo_f.scopedName = "!hkbDelayedModifier";
    hkbDelayedModifierTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbDelayedModifier_f;
    hkbDelayedModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbDelayedModifier_f;
    hkbDelayedModifierTypeInfo_f.vtable = vtable;
    hkbDelayedModifierTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142afb1f0

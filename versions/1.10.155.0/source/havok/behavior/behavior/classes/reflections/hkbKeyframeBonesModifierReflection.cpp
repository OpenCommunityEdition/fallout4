#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4c10
// finishLoadedObjecthkbKeyframeBonesModifierKeyframeInfo   hkbkeyframebonesmodifierreflection.cpp:141
namespace f4m_141de4c20 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbKeyframeBonesModifierKeyframeInfo_f() {
}
}   // namespace f4m_141de4c20

// @f4 0x141de4c20
// cleanupLoadedObjecthkbKeyframeBonesModifierKeyframeInfo   hkbkeyframebonesmodifierreflection.cpp:147
namespace f4m_141de4c30 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbKeyframeBonesModifierKeyframeInfo_f() {
}
}   // namespace f4m_141de4c30

// @f4 0x141de4c30
// finishLoadedObjecthkbKeyframeBonesModifier   hkbkeyframebonesmodifierreflection.cpp:222
namespace f4m_141de4c40 {
void hkbKeyframeBonesModifier_ctor(void* object);

void finishLoadedObjecthkbKeyframeBonesModifier_f(void* object)
{
    if (object != 0)
        hkbKeyframeBonesModifier_ctor(object);
}
}   // namespace f4m_141de4c40

// @f4 0x141de4c50
// cleanupLoadedObjecthkbKeyframeBonesModifier   hkbkeyframebonesmodifierreflection.cpp:228
namespace f4m_141de4c60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbKeyframeBonesModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4c60

// @f4 0x141de4c60
// getVtablehkbKeyframeBonesModifier   hkbkeyframebonesmodifierreflection.cpp:232
namespace f4m_141de4c70 {
// src: PC_PDB_2019 0x141de4c70

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbKeyframeBonesModifier
{
public:
    hkbKeyframeBonesModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkbKeyframeBonesModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbKeyframeBonesModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de4c70

// @f4 0x142afd3f0
// `dynamic initializer for 'hkbKeyframeBonesModifierClass''   hkbkeyframebonesmodifierreflection.cpp:212
namespace f4m_142afd400 {
extern unsigned char hkbKeyframeBonesModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbKeyframeBonesModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbKeyframeBonesModifierClass()
{
    hkClass_ctor(hkbKeyframeBonesModifierClass_f, "hkbKeyframeBonesModifier", hkbModifierClass, 112, 0, 0, 0, 0, hkbKeyframeBonesModifierClass_Members, 2, 0, 0, 0, 3);
}
}   // namespace f4m_142afd400

// @f4 0x142afd460
// `dynamic initializer for 'hkbKeyframeBonesModifierKeyframeInfoClass''   hkbkeyframebonesmodifierreflection.cpp:131
namespace f4m_142afd470 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbKeyframeBonesModifierKeyframeInfoClass_f;
extern hkClassMember const hkbKeyframeBonesModifier_KeyframeInfoClass_Members[];
extern unsigned char const hkbKeyframeBonesModifierKeyframeInfo_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbKeyframeBonesModifierKeyframeInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbKeyframeBonesModifierKeyframeInfo()
{
    hkClass_ctor(&hkbKeyframeBonesModifierKeyframeInfoClass_f, "hkbKeyframeBonesModifierKeyframeInfo", 0, 0x30, 0, 0,
                  0, 0, hkbKeyframeBonesModifier_KeyframeInfoClass_Members, 4, hkbKeyframeBonesModifierKeyframeInfo_Default, 0, 0, 0);
}
}   // namespace f4m_142afd470

// @f4 0x142afd4d0
// `dynamic initializer for 'hkbKeyframeBonesModifierTypeInfo''   hkbkeyframebonesmodifierreflection.cpp:254
namespace f4m_142afd4e0 {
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

extern hkTypeInfo hkbKeyframeBonesModifierTypeInfo_f;
const void* getVtablehkbKeyframeBonesModifier_f();
void finishLoadedObjecthkbKeyframeBonesModifier_f(void* object, int finishing);
void cleanupLoadedObjecthkbKeyframeBonesModifier_f(void* object);

// src: string ("hkbKeyframeBonesModifier" type info registration)
void InitTypeInfo_hkbKeyframeBonesModifier()
{
    const void* vtable = getVtablehkbKeyframeBonesModifier_f();
    hkbKeyframeBonesModifierTypeInfo_f.typeName = "hkbKeyframeBonesModifier";
    hkbKeyframeBonesModifierTypeInfo_f.scopedName = "!hkbKeyframeBonesModifier";
    hkbKeyframeBonesModifierTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbKeyframeBonesModifier_f;
    hkbKeyframeBonesModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbKeyframeBonesModifier_f;
    hkbKeyframeBonesModifierTypeInfo_f.vtable = vtable;
    hkbKeyframeBonesModifierTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142afd4e0

#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6120
// finishLoadedObjecthkbRigidBodyRagdollControlsModifier   hkbrigidbodyragdollcontrolsmodifierreflection.cpp:118
namespace f4m_141de6130 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbRigidBodyRagdollControlsModifier_ctor(void* apThis);

void finishLoadedObjecthkbRigidBodyRagdollControlsModifier_f(void* apThis)
{
	if (apThis)
		hkbRigidBodyRagdollControlsModifier_ctor(apThis);
}
}   // namespace f4m_141de6130

// @f4 0x141de6140
// cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier   hkbrigidbodyragdollcontrolsmodifierreflection.cpp:124
namespace f4m_141de6150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6150

// @f4 0x141de6150
// getVtablehkbRigidBodyRagdollControlsModifier   hkbrigidbodyragdollcontrolsmodifierreflection.cpp:128
namespace f4m_141de6160 {
// src: PC_PDB_2019 0x141de6160
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbRigidBodyRagdollControlsModifier
{
public:
    hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* getVtablehkbCharacterControllerModifier()
{
    hkbRigidBodyRagdollControlsModifier modifier(hkFinishLoadedObjectFlag(0));
    return modifier.m_pFirst;
}
}   // namespace f4m_141de6160

// @f4 0x142afea40
// `dynamic initializer for 'hkbRigidBodyRagdollControlsModifierClass''   hkbrigidbodyragdollcontrolsmodifierreflection.cpp:108
namespace f4m_142afea50 {
extern unsigned char hkbRigidBodyRagdollControlsModifierClass_Members[];
extern unsigned char hkbRigidBodyRagdollControlsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbRigidBodyRagdollControlsModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbRigidBodyRagdollControlsModifierClass()
{
    hkClass_ctor(hkbRigidBodyRagdollControlsModifierClass_f, "hkbRigidBodyRagdollControlsModifier", hkbModifierClass, 176, 0, 0, 0, 0, hkbRigidBodyRagdollControlsModifierClass_Members, 3, hkbRigidBodyRagdollControlsModifier_Default, 0, 0, 4);
}
}   // namespace f4m_142afea50

// @f4 0x142afeab0
// `dynamic initializer for 'hkbRigidBodyRagdollControlsModifierTypeInfo''   hkbrigidbodyragdollcontrolsmodifierreflection.cpp:150
namespace f4m_142afeac0 {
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

extern hkTypeInfo hkbRigidBodyRagdollControlsModifierTypeInfo_f;
const void* getVtablehkbRigidBodyRagdollControlsModifier_f();
void finishLoadedObjecthkbRigidBodyRagdollControlsModifier_2(void* object, int finishing);
void cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier_2(void* object);

// src: string ("hkbRigidBodyRagdollControlsModifier" type info registration)
void InitTypeInfo_hkbRigidBodyRagdollControlsModifier()
{
    const void* vtable = getVtablehkbRigidBodyRagdollControlsModifier_f();
    hkbRigidBodyRagdollControlsModifierTypeInfo_f.typeName = "hkbRigidBodyRagdollControlsModifier";
    hkbRigidBodyRagdollControlsModifierTypeInfo_f.scopedName = "!hkbRigidBodyRagdollControlsModifier";
    hkbRigidBodyRagdollControlsModifierTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbRigidBodyRagdollControlsModifier_2;
    hkbRigidBodyRagdollControlsModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier_2;
    hkbRigidBodyRagdollControlsModifierTypeInfo_f.vtable = vtable;
    hkbRigidBodyRagdollControlsModifierTypeInfo_f.size = 0xb0;
}
}   // namespace f4m_142afeac0

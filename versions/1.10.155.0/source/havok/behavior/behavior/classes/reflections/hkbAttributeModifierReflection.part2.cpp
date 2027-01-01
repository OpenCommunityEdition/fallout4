#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfce0
// cleanupLoadedObjecthkbAttributeModifierAssignment   hkbattributemodifierreflection.cpp:95
namespace f4m_141ddfcf0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAttributeModifierAssignment_f() {
}
}   // namespace f4m_141ddfcf0

// @f4 0x141ddfcf0
// finishLoadedObjecthkbAttributeModifier   hkbattributemodifierreflection.cpp:143
namespace f4m_141ddfd00 {
void hkbAttributeModifier_ctor(void* object);

void finishLoadedObjecthkbAttributeModifier_f(void* object)
{
    if (object != 0)
        hkbAttributeModifier_ctor(object);
}
}   // namespace f4m_141ddfd00

// @f4 0x141ddfd10
// cleanupLoadedObjecthkbAttributeModifier   hkbattributemodifierreflection.cpp:149
namespace f4m_141ddfd20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAttributeModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfd20

// @f4 0x141ddfd20
// getVtablehkbAttributeModifier   hkbattributemodifierreflection.cpp:153
namespace f4m_141ddfd30 {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph attribute modifier: the first member is its table pointer.
class hkbAttributeModifier
{
public:
    hkbAttributeModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141ddfd30
void* getVtablehkbAttributeModifier_f()
{
    hkbAttributeModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace f4m_141ddfd30

// @f4 0x142af9aa0
// `dynamic initializer for 'hkbAttributeModifierAssignmentClass''   hkbattributemodifierreflection.cpp:85
namespace f4m_142af9ab0 {
extern unsigned char hkbAttributeModifierAssignment_Default[];
extern unsigned char hkbAttributeModifier_AssignmentClass_Members[];
extern unsigned char hkbAttributeModifierAssignmentClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbAttributeModifierAssignmentClass()
{
    hkClass_ctor(hkbAttributeModifierAssignmentClass_f, "hkbAttributeModifierAssignment", 0, 8, 0, 0, 0, 0, hkbAttributeModifier_AssignmentClass_Members, 2, hkbAttributeModifierAssignment_Default, 0, 0, 0);
}
}   // namespace f4m_142af9ab0

// @f4 0x142af9b10
// `dynamic initializer for 'hkbAttributeModifierClass''   hkbattributemodifierreflection.cpp:133
namespace f4m_142af9b20 {
extern unsigned char hkbAttributeModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbAttributeModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAttributeModifierClass()
{
    hkClass_ctor(hkbAttributeModifierClass_f, "hkbAttributeModifier", hkbModifierClass, 104, 0, 0, 0, 0, hkbAttributeModifierClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142af9b20

// @f4 0x142af9b80
// `dynamic initializer for 'hkbAttributeModifierTypeInfo''   hkbattributemodifierreflection.cpp:175
namespace f4m_142af9b90 {
extern const char* hkbAttributeModifierTypeInfo_f;
extern const char* DAT_146565b38;
extern void* DAT_146565b40;
extern void* DAT_146565b48;
extern void* DAT_146565b50;
extern unsigned __int64 DAT_146565b58;
void* getVtablehkbAttributeModifier_f();
void finishLoadedObjecthkbAttributeModifier_f(void* apObject);
void cleanupLoadedObjecthkbAttributeModifier_f(void* apObject);

void init_hkbAttributeModifierTypeInfo()
{
	void* pType = getVtablehkbAttributeModifier_f();
	hkbAttributeModifierTypeInfo_f = "hkbAttributeModifier";
	DAT_146565b38 = "!hkbAttributeModifier";
	DAT_146565b40 = finishLoadedObjecthkbAttributeModifier_f;
	DAT_146565b48 = cleanupLoadedObjecthkbAttributeModifier_f;
	DAT_146565b50 = pType;
	DAT_146565b58 = 0x68;
}
}   // namespace f4m_142af9b90

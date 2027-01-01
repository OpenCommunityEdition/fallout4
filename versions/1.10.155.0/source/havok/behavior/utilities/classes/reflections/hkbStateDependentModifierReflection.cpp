#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def490
// finishLoadedObjecthkbStateDependentModifier   hkbstatedependentmodifierreflection.cpp:73
namespace f4m_141def4a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbStateDependentModifier_ctor(void* apThis);

void finishLoadedObjecthkbStateDependentModifier_f(void* apThis)
{
	if (apThis)
		hkbStateDependentModifier_ctor(apThis);
}
}   // namespace f4m_141def4a0

// @f4 0x141def4b0
// cleanupLoadedObjecthkbStateDependentModifier   hkbstatedependentmodifierreflection.cpp:79
namespace f4m_141def4c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateDependentModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141def4c0

// @f4 0x141def4c0
// getVtablehkbStateDependentModifier   hkbstatedependentmodifierreflection.cpp:83
namespace f4m_141def4d0 {
// src: PC_PDB_2019 0x141def4d0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbStateDependentModifier
{
public:
    hkbStateDependentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x90];
};

void* getVtablehkbStateDependentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbStateDependentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141def4d0

// @f4 0x142b052a0
// `dynamic initializer for 'hkbStateDependentModifierClass''   hkbstatedependentmodifierreflection.cpp:63
namespace f4m_142b052b0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbStateDependentModifierClass_f;
extern const hkClass hkbModifierClass;
extern const hkClassMember hkbStateDependentModifier_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkbStateDependentModifierClass()
{
    hkClass_ctor(&hkbStateDependentModifierClass_f, "hkbStateDependentModifier", &hkbModifierClass, 0x88,
        0, 0, 0, 0, hkbStateDependentModifier_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b052b0

// @f4 0x142b05310
// `dynamic initializer for 'hkbStateDependentModifierTypeInfo''   hkbstatedependentmodifierreflection.cpp:105
namespace f4m_142b05320 {
extern const void* hkbStateDependentModifierTypeInfo_f;
extern const void* DAT_14656d068;
extern void (*DAT_14656d070)();
extern void (*DAT_14656d078)();
extern void* DAT_14656d080;
extern unsigned __int64 DAT_14656d088;
extern char DAT_142e6fb98[];
extern char DAT_142e6fbb8[];
void* getVtablehkbStateDependentModifier_f();
void finishLoadedObjecthkbStateDependentModifier_f();
void cleanupLoadedObjecthkbStateDependentModifier_f();

void init_hkbStateDependentModifierTypeInfo()
{
	void* pResult = getVtablehkbStateDependentModifier_f();
	hkbStateDependentModifierTypeInfo_f = DAT_142e6fb98;
	DAT_14656d068 = DAT_142e6fbb8;
	DAT_14656d070 = finishLoadedObjecthkbStateDependentModifier_f;
	DAT_14656d078 = cleanupLoadedObjecthkbStateDependentModifier_f;
	DAT_14656d080 = pResult;
	DAT_14656d088 = 0x88;
}
}   // namespace f4m_142b05320

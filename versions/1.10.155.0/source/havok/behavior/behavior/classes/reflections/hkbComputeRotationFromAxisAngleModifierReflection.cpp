#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1360
// finishLoadedObjecthkbComputeRotationFromAxisAngleModifier   hkbcomputerotationfromaxisanglemodifierreflection.cpp:129
namespace f4m_141de1370 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbComputeRotationFromAxisAngleModifier_ctor(void* apThis);

void finishLoadedObjecthkbComputeRotationFromAxisAngleModifier_f(void* apThis)
{
	if (apThis)
		hkbComputeRotationFromAxisAngleModifier_ctor(apThis);
}
}   // namespace f4m_141de1370

// @f4 0x141de1380
// cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier   hkbcomputerotationfromaxisanglemodifierreflection.cpp:135
namespace f4m_141de1390 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1390

// @f4 0x141de1390
// getVtablehkbComputeRotationFromAxisAngleModifier   hkbcomputerotationfromaxisanglemodifierreflection.cpp:139
namespace f4m_141de13a0 {
// src: PC_PDB_2019 0x141de13a0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbComputeRotationFromAxisAngleModifier
{
public:
	hkbComputeRotationFromAxisAngleModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbComputeRotationFromAxisAngleModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbComputeRotationFromAxisAngleModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de13a0

// @f4 0x142afac90
// `dynamic initializer for 'hkbComputeRotationFromAxisAngleModifierClass''   hkbcomputerotationfromaxisanglemodifierreflection.cpp:119
namespace f4m_142afaca0 {
extern unsigned char hkbComputeRotationFromAxisAngleModifierClass_Members[];
extern unsigned char hkbComputeRotationFromAxisAngleModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeRotationFromAxisAngleModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbComputeRotationFromAxisAngleModifierClass()
{
    hkClass_ctor(hkbComputeRotationFromAxisAngleModifierClass_f, "hkbComputeRotationFromAxisAngleModifier", hkbModifierClass, 144, 0, 0, 0, 0, hkbComputeRotationFromAxisAngleModifierClass_Members, 3, hkbComputeRotationFromAxisAngleModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afaca0

// @f4 0x142afad00
// `dynamic initializer for 'hkbComputeRotationFromAxisAngleModifierTypeInfo''   hkbcomputerotationfromaxisanglemodifierreflection.cpp:161
namespace f4m_142afad10 {
extern const void* hkbComputeRotationFromAxisAngleModifierTypeInfo_f;
extern const void* DAT_1465665a8;
extern void (*DAT_1465665b0)();
extern void (*DAT_1465665b8)();
extern void* DAT_1465665c0;
extern unsigned __int64 DAT_1465665c8;
extern char DAT_142e4d280[];
extern char DAT_142e4d2a8[];
void* getVtablehkbComputeRotationFromAxisAngleModifier_f();
void finishLoadedObjecthkbComputeRotationFromAxisAngleModifier_f();
void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier_f();

void init_hkbComputeRotationFromAxisAngleModifierTypeInfo()
{
	void* pResult = getVtablehkbComputeRotationFromAxisAngleModifier_f();
	hkbComputeRotationFromAxisAngleModifierTypeInfo_f = DAT_142e4d280;
	DAT_1465665a8 = DAT_142e4d2a8;
	DAT_1465665b0 = finishLoadedObjecthkbComputeRotationFromAxisAngleModifier_f;
	DAT_1465665b8 = cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier_f;
	DAT_1465665c0 = pResult;
	DAT_1465665c8 = 0x90;
}
}   // namespace f4m_142afad10

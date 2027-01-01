#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4210
// finishLoadedObjecthkbGetUpModifier   hkbgetupmodifierreflection.cpp:185
namespace f4m_141de4220 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGetUpModifier_ctor(void* apThis);

void finishLoadedObjecthkbGetUpModifier_f(void* apThis)
{
	if (apThis)
		hkbGetUpModifier_ctor(apThis);
}
}   // namespace f4m_141de4220

// @f4 0x141de4230
// cleanupLoadedObjecthkbGetUpModifier   hkbgetupmodifierreflection.cpp:191
namespace f4m_141de4240 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetUpModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4240

// @f4 0x141de4240
// getVtablehkbGetUpModifier   hkbgetupmodifierreflection.cpp:195
namespace f4m_141de4250 {
// src: PC_PDB_2019 0x141de4250
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbGetUpModifier
{
public:
	hkbGetUpModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbGetUpModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbGetUpModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de4250

// @f4 0x142afcac0
// `dynamic initializer for 'hkbGetUpModifierClass''   hkbgetupmodifierreflection.cpp:175
namespace f4m_142afcad0 {
extern unsigned char hkbGetUpModifier_Members[];
extern const char hkbGetUpModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbGetUpModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbGetUpModifierClass()
{
    hkClass_ctor(hkbGetUpModifierClass_f, "hkbGetUpModifier", hkbModifierClass, 144, 0, 0, 0, 0, hkbGetUpModifier_Members, 9, hkbGetUpModifier_Default, 0, 0, 2);
}
}   // namespace f4m_142afcad0

// @f4 0x142afcb30
// `dynamic initializer for 'hkbGetUpModifierTypeInfo''   hkbgetupmodifierreflection.cpp:217
namespace f4m_142afcb40 {
extern const void* hkbGetUpModifierTypeInfo_f;
extern const void* DAT_146567828;
extern void (*DAT_146567830)();
extern void (*DAT_146567838)();
extern void* DAT_146567840;
extern unsigned __int64 DAT_146567848;
extern char DAT_142ddebf8[];
extern char DAT_142e54668[];
void* getVtablehkbGetUpModifier_f();
void finishLoadedObjecthkbGetUpModifier_f();
void cleanupLoadedObjecthkbGetUpModifier_f();

void init_hkbGetUpModifierTypeInfo()
{
	void* pResult = getVtablehkbGetUpModifier_f();
	hkbGetUpModifierTypeInfo_f = DAT_142ddebf8;
	DAT_146567828 = DAT_142e54668;
	DAT_146567830 = finishLoadedObjecthkbGetUpModifier_f;
	DAT_146567838 = cleanupLoadedObjecthkbGetUpModifier_f;
	DAT_146567840 = pResult;
	DAT_146567848 = 0x90;
}
}   // namespace f4m_142afcb40

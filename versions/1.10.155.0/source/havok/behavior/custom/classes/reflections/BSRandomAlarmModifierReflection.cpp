#include "f4_common.h"


// @f4 0x141df2120
// finishLoadedObjectBSRandomAlarmModifier   bsrandomalarmmodifierreflection.cpp:146
namespace f4m_141df2130 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRandomAlarmModifier_ctor(void* apThis);

void finishLoadedObjectBSRandomAlarmModifier_f(void* apThis)
{
	if (apThis)
		BSRandomAlarmModifier_ctor(apThis);
}
}   // namespace f4m_141df2130

// @f4 0x141df2140
// cleanupLoadedObjectBSRandomAlarmModifier   bsrandomalarmmodifierreflection.cpp:152
namespace f4m_141df2150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRandomAlarmModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2150

// @f4 0x141df2150
// getVtableBSRandomAlarmModifier   bsrandomalarmmodifierreflection.cpp:156
namespace f4m_141df2160 {
// src: REASONED 0x141df2160
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSRandomAlarmModifier
{
public:
	BSRandomAlarmModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtableBSRandomAlarmModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSRandomAlarmModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141df2160

// @f4 0x142b083f0
// `dynamic initializer for 'BSRandomAlarmModifierClass''   bsrandomalarmmodifierreflection.cpp:136
namespace f4m_142b08400 {
extern unsigned char BSRandomAlarmModifier_Members[];
extern unsigned char BSRandomAlarmModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSRandomAlarmModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSRandomAlarmModifierClass()
{
    hkClass_ctor(BSRandomAlarmModifierClass_f, "BSRandomAlarmModifier", hkbModifierClass, 120, 0, 0, 0, 0, BSRandomAlarmModifier_Members, 5, BSRandomAlarmModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142b08400

// @f4 0x142b08460
// `dynamic initializer for 'BSRandomAlarmModifierTypeInfo''   bsrandomalarmmodifierreflection.cpp:178
namespace f4m_142b08470 {
extern const void* BSRandomAlarmModifierTypeInfo_f;
extern const void* DAT_14656f028;
extern void (*DAT_14656f030)();
extern void (*DAT_14656f038)();
extern void* DAT_14656f040;
extern unsigned __int64 DAT_14656f048;
extern char DAT_142e7c548[];
extern char DAT_142e7c560[];
void* getVtableBSRandomAlarmModifier_f();
void finishLoadedObjectBSRandomAlarmModifier_f();
void cleanupLoadedObjectBSRandomAlarmModifier_f();

void init_BSRandomAlarmModifierTypeInfo()
{
	void* pResult = getVtableBSRandomAlarmModifier_f();
	BSRandomAlarmModifierTypeInfo_f = DAT_142e7c548;
	DAT_14656f028 = DAT_142e7c560;
	DAT_14656f030 = finishLoadedObjectBSRandomAlarmModifier_f;
	DAT_14656f038 = cleanupLoadedObjectBSRandomAlarmModifier_f;
	DAT_14656f040 = pResult;
	DAT_14656f048 = 0x78;
}
}   // namespace f4m_142b08470

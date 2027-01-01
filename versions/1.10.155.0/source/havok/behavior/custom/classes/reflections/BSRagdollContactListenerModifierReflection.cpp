#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1f90
// finishLoadedObjectBSRagdollContactListenerModifier   bsragdollcontactlistenermodifierreflection.cpp:96
namespace f4m_141df1fa0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRagdollContactListenerModifier_ctor(void* apThis);

void finishLoadedObjectBSRagdollContactListenerModifier_f(void* apThis)
{
	if (apThis)
		BSRagdollContactListenerModifier_ctor(apThis);
}
}   // namespace f4m_141df1fa0

// @f4 0x141df1fb0
// cleanupLoadedObjectBSRagdollContactListenerModifier   bsragdollcontactlistenermodifierreflection.cpp:102
namespace f4m_141df1fc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRagdollContactListenerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1fc0

// @f4 0x141df1fc0
// getVtableBSRagdollContactListenerModifier   bsragdollcontactlistenermodifierreflection.cpp:106
namespace f4m_141df1fd0 {
// src: PC_PDB_2019 0x141df1fd0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSRagdollContactListenerModifier
{
public:
	BSRagdollContactListenerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtableBSRagdollContactListenerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSRagdollContactListenerModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141df1fd0

// @f4 0x142b081f0
// `dynamic initializer for 'BSRagdollContactListenerModifierClass''   bsragdollcontactlistenermodifierreflection.cpp:86
namespace f4m_142b08200 {
extern unsigned char BSRagdollContactListenerModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSRagdollContactListenerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_BSRagdollContactListenerModifierClass()
{
    hkClass_ctor(BSRagdollContactListenerModifierClass_f, "BSRagdollContactListenerModifier", hkbModifierClass, 120, 0, 0, 0, 0, BSRagdollContactListenerModifierClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b08200

// @f4 0x142b08260
// `dynamic initializer for 'BSRagdollContactListenerModifierTypeInfo''   bsragdollcontactlistenermodifierreflection.cpp:128
namespace f4m_142b08270 {
extern const void* BSRagdollContactListenerModifierTypeInfo_f;
extern const void* DAT_14656eed8;
extern void (*DAT_14656eee0)();
extern void (*DAT_14656eee8)();
extern void* DAT_14656eef0;
extern unsigned __int64 DAT_14656eef8;
extern char DAT_142e7bf70[];
extern char DAT_142e7bf98[];
void* getVtableBSRagdollContactListenerModifier_f();
void finishLoadedObjectBSRagdollContactListenerModifier_f();
void cleanupLoadedObjectBSRagdollContactListenerModifier_f();

void init_BSRagdollContactListenerModifierTypeInfo()
{
	void* pResult = getVtableBSRagdollContactListenerModifier_f();
	BSRagdollContactListenerModifierTypeInfo_f = DAT_142e7bf70;
	DAT_14656eed8 = DAT_142e7bf98;
	DAT_14656eee0 = finishLoadedObjectBSRagdollContactListenerModifier_f;
	DAT_14656eee8 = cleanupLoadedObjectBSRagdollContactListenerModifier_f;
	DAT_14656eef0 = pResult;
	DAT_14656eef8 = 0x78;
}
}   // namespace f4m_142b08270

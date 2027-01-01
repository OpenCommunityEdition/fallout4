#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee580
// finishLoadedObjecthkbGravityModifier   hkbgravitymodifierreflection.cpp:115
namespace f4m_141dee590 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGravityModifier_ctor(void* apThis);

void finishLoadedObjecthkbGravityModifier_f(void* apThis)
{
	if (apThis)
		hkbGravityModifier_ctor(apThis);
}
}   // namespace f4m_141dee590

// @f4 0x141dee5a0
// cleanupLoadedObjecthkbGravityModifier   hkbgravitymodifierreflection.cpp:121
namespace f4m_141dee5b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGravityModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee5b0

// @f4 0x141dee5b0
// getVtablehkbGravityModifier   hkbgravitymodifierreflection.cpp:125
namespace f4m_141dee5c0 {
// src: PC_PDB_2019 0x141dee5c0

class hkFinishLoadedObjectFlag
{
public:
	int m_i;
};

class hkbGravityModifier
{
public:
	hkbGravityModifier(hkFinishLoadedObjectFlag flag);

private:
	unsigned char m_state[0xA0];
};

void* getVtablehkbGravityModifier()
{
	hkFinishLoadedObjectFlag flag = { 0 };
	hkbGravityModifier shape(flag);
	return *(void**)&shape;
}
}   // namespace f4m_141dee5c0

// @f4 0x142b04a70
// `dynamic initializer for 'hkbGravityModifierClass''   hkbgravitymodifierreflection.cpp:105
namespace f4m_142b04a80 {
// hkClass constructor used by the Havok reflection registration.
extern void* hkClass_ctor(void* self, const char* className, const void* parentClass, int objectSize,
                           const void* arg5, int arg6, const void* arg7, int arg8,
                           const void* arg9, int arg10, const void* arg11, const void* arg12, int arg13,
                           int arg14);

extern const unsigned char hkbGravityModifier_Members[];
extern const unsigned char hkbGravityModifier_Default[];
extern const char DAT_142e6e598[];  // "hkbGravityModifier"
extern unsigned char hkbModifierClass_f[];
extern unsigned char hkbGravityModifierClass_f[];

// Dynamic initializer for 'hkbGravityModifierClass'  // src: PDB 1.10.155
// Constructs the hkClass reflection descriptor for the hkbGravityModifier
// behavior node: class name, base class (hkbModifierClass), object size (160),
// member table with 4 members, and the default instance.
void init_hkbGravityModifierClass()
{
	hkClass_ctor(hkbGravityModifierClass_f, DAT_142e6e598, hkbModifierClass_f, 160, nullptr, 0, nullptr, 0, hkbGravityModifier_Members, 4,
	              hkbGravityModifier_Default, nullptr, 0, 0);
}
}   // namespace f4m_142b04a80

// @f4 0x142b04ae0
// `dynamic initializer for 'hkbGravityModifierTypeInfo''   hkbgravitymodifierreflection.cpp:147
namespace f4m_142b04af0 {
extern const void* hkbGravityModifierTypeInfo_f;
extern const void* DAT_14656cb18;
extern void (*DAT_14656cb20)();
extern void (*DAT_14656cb28)();
extern void* DAT_14656cb30;
extern unsigned __int64 DAT_14656cb38;
extern char DAT_142e6e598[];
extern char DAT_142e6e5b0[];
void* getVtablehkbGravityModifier_f();
void finishLoadedObjecthkbGravityModifier_f();
void cleanupLoadedObjecthkbGravityModifier_f();

void init_hkbGravityModifierTypeInfo()
{
	void* pResult = getVtablehkbGravityModifier_f();
	hkbGravityModifierTypeInfo_f = DAT_142e6e598;
	DAT_14656cb18 = DAT_142e6e5b0;
	DAT_14656cb20 = finishLoadedObjecthkbGravityModifier_f;
	DAT_14656cb28 = cleanupLoadedObjecthkbGravityModifier_f;
	DAT_14656cb30 = pResult;
	DAT_14656cb38 = 0xa0;
}
}   // namespace f4m_142b04af0

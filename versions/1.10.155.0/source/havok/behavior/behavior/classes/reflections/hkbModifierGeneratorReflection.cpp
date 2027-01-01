#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5730
// finishLoadedObjecthkbModifierGenerator   hkbmodifiergeneratorreflection.cpp:70
namespace f4m_141de5740 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbModifierGenerator_ctor(void* apThis);

void finishLoadedObjecthkbModifierGenerator_f(void* apThis)
{
	if (apThis)
		hkbModifierGenerator_ctor(apThis);
}
}   // namespace f4m_141de5740

// @f4 0x141de5750
// cleanupLoadedObjecthkbModifierGenerator   hkbmodifiergeneratorreflection.cpp:76
namespace f4m_141de5760 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5760

// @f4 0x141de5760
// getVtablehkbModifierGenerator   hkbmodifiergeneratorreflection.cpp:80
namespace f4m_141de5770 {
// src: PC_PDB_2019 0x141de5770
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbModifierGenerator
{
public:
	hkbModifierGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x98];
};

void* getVtablehkbModifierGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbModifierGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5770

// @f4 0x142afde00
// `dynamic initializer for 'hkbModifierGeneratorClass''   hkbmodifiergeneratorreflection.cpp:60
namespace f4m_142afde10 {
extern unsigned char hkbModifierGeneratorClass_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbModifierGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierGeneratorClass()
{
    hkClass_ctor(hkbModifierGeneratorClass_f, "hkbModifierGenerator", hkbGeneratorClass, 152, 0, 0, 0, 0, hkbModifierGeneratorClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afde10

// @f4 0x142afde70
// `dynamic initializer for 'hkbModifierGeneratorTypeInfo''   hkbmodifiergeneratorreflection.cpp:102
namespace f4m_142afde80 {
extern const void* hkbModifierGeneratorTypeInfo_f;
extern const void* DAT_1465683f8;
extern void (*DAT_146568400)();
extern void (*DAT_146568408)();
extern void* DAT_146568410;
extern unsigned __int64 DAT_146568418;
extern char DAT_142ddddc0[];
extern char DAT_142e590b0[];
void* getVtablehkbModifierGenerator_f();
void finishLoadedObjecthkbModifierGenerator_f();
void cleanupLoadedObjecthkbModifierGenerator_f();

void init_hkbModifierGeneratorTypeInfo()
{
	void* pResult = getVtablehkbModifierGenerator_f();
	hkbModifierGeneratorTypeInfo_f = DAT_142ddddc0;
	DAT_1465683f8 = DAT_142e590b0;
	DAT_146568400 = finishLoadedObjecthkbModifierGenerator_f;
	DAT_146568408 = cleanupLoadedObjecthkbModifierGenerator_f;
	DAT_146568410 = pResult;
	DAT_146568418 = 0x98;
}
}   // namespace f4m_142afde80

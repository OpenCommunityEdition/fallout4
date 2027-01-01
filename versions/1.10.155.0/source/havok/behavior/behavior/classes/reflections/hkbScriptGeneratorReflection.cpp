#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6d90
// finishLoadedObjecthkbScriptGenerator   hkbscriptgeneratorreflection.cpp:155
namespace f4m_141de6da0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbScriptGenerator_ctor(void* apThis);

void finishLoadedObjecthkbScriptGenerator_f(void* apThis)
{
	if (apThis)
		hkbScriptGenerator_ctor(apThis);
}
}   // namespace f4m_141de6da0

// @f4 0x141de6db0
// cleanupLoadedObjecthkbScriptGenerator   hkbscriptgeneratorreflection.cpp:161
namespace f4m_141de6dc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbScriptGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6dc0

// @f4 0x141de6dc0
// getVtablehkbScriptGenerator   hkbscriptgeneratorreflection.cpp:165
namespace f4m_141de6dd0 {
// src: REASONED 0x141de6dd0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbScriptGenerator
{
public:
	hkbScriptGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbScriptGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbScriptGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de6dd0

// @f4 0x142afefc0
// `dynamic initializer for 'hkbScriptGeneratorClass''   hkbscriptgeneratorreflection.cpp:145
namespace f4m_142afefd0 {
extern unsigned char hkbScriptGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbScriptGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbScriptGeneratorClass()
{
    hkClass_ctor(hkbScriptGeneratorClass_f, "hkbScriptGenerator", hkbGeneratorClass, 208, 0, 0, 0, 0, hkbScriptGenerator_Members, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142afefd0

// @f4 0x142aff030
// `dynamic initializer for 'hkbScriptGeneratorTypeInfo''   hkbscriptgeneratorreflection.cpp:187
namespace f4m_142aff040 {
extern const void* hkbScriptGeneratorTypeInfo_f;
extern const void* DAT_146568f98;
extern void (*DAT_146568fa0)();
extern void (*DAT_146568fa8)();
extern void* DAT_146568fb0;
extern unsigned __int64 DAT_146568fb8;
extern char DAT_142e5b430[];
extern char DAT_142e5b448[];
void* getVtablehkbScriptGenerator_f();
void finishLoadedObjecthkbScriptGenerator_f();
void cleanupLoadedObjecthkbScriptGenerator_f();

void init_hkbScriptGeneratorTypeInfo()
{
	void* pResult = getVtablehkbScriptGenerator_f();
	hkbScriptGeneratorTypeInfo_f = DAT_142e5b430;
	DAT_146568f98 = DAT_142e5b448;
	DAT_146568fa0 = finishLoadedObjecthkbScriptGenerator_f;
	DAT_146568fa8 = cleanupLoadedObjecthkbScriptGenerator_f;
	DAT_146568fb0 = pResult;
	DAT_146568fb8 = 0xd0;
}
}   // namespace f4m_142aff040

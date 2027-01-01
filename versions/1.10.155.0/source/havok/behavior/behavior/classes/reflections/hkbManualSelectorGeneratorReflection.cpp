#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de52e0
// finishLoadedObjecthkbManualSelectorGenerator   hkbmanualselectorgeneratorreflection.cpp:154
namespace f4m_141de52f0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbManualSelectorGenerator_ctor(void* apThis);

void finishLoadedObjecthkbManualSelectorGenerator_f(void* apThis)
{
	if (apThis)
		hkbManualSelectorGenerator_ctor(apThis);
}
}   // namespace f4m_141de52f0

// @f4 0x141de5300
// cleanupLoadedObjecthkbManualSelectorGenerator   hkbmanualselectorgeneratorreflection.cpp:160
namespace f4m_141de5310 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5310

// @f4 0x141de5310
// getVtablehkbManualSelectorGenerator   hkbmanualselectorgeneratorreflection.cpp:164
namespace f4m_141de5320 {
// src: REASONED 0x141de5320
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbManualSelectorGenerator
{
public:
	hkbManualSelectorGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbManualSelectorGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbManualSelectorGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5320

// @f4 0x142afd9e0
// `dynamic initializer for 'hkbManualSelectorGeneratorClass''   hkbmanualselectorgeneratorreflection.cpp:144
namespace f4m_142afd9f0 {
extern unsigned char hkbManualSelectorGenerator_Members[];
extern unsigned char hkbManualSelectorGenerator_Default[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbManualSelectorGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbManualSelectorGeneratorClass()
{
    hkClass_ctor(hkbManualSelectorGeneratorClass_f, "hkbManualSelectorGenerator", hkbGeneratorClass, 208, 0, 0, 0, 0, hkbManualSelectorGenerator_Members, 8, hkbManualSelectorGenerator_Default, 0, 0, 3);
}
}   // namespace f4m_142afd9f0

// @f4 0x142afda50
// `dynamic initializer for 'hkbManualSelectorGeneratorTypeInfo''   hkbmanualselectorgeneratorreflection.cpp:186
namespace f4m_142afda60 {
extern const void* hkbManualSelectorGeneratorTypeInfo_f;
extern const void* DAT_146568178;
extern void (*DAT_146568180)();
extern void (*DAT_146568188)();
extern void* DAT_146568190;
extern unsigned __int64 DAT_146568198;
extern char DAT_142e58a08[];
extern char DAT_142e58a28[];
void* getVtablehkbManualSelectorGenerator_f();
void finishLoadedObjecthkbManualSelectorGenerator_f();
void cleanupLoadedObjecthkbManualSelectorGenerator_f();

void init_hkbManualSelectorGeneratorTypeInfo()
{
	void* pResult = getVtablehkbManualSelectorGenerator_f();
	hkbManualSelectorGeneratorTypeInfo_f = DAT_142e58a08;
	DAT_146568178 = DAT_142e58a28;
	DAT_146568180 = finishLoadedObjecthkbManualSelectorGenerator_f;
	DAT_146568188 = cleanupLoadedObjecthkbManualSelectorGenerator_f;
	DAT_146568190 = pResult;
	DAT_146568198 = 0xd0;
}
}   // namespace f4m_142afda60

#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def400
// cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo   hkbradialselectorgeneratorreflection.cpp:104
namespace f4m_141def410 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo_f() {
}
}   // namespace f4m_141def410

// @f4 0x141def410
// cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair   hkbradialselectorgeneratorreflection.cpp:185
namespace f4m_141def420 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair_f() {
}
}   // namespace f4m_141def420

// @f4 0x141def420
// finishLoadedObjecthkbRadialSelectorGenerator   hkbradialselectorgeneratorreflection.cpp:275
namespace f4m_141def430 {
void hkbRadialSelectorGenerator_ctor(void* object);

void finishLoadedObjecthkbRadialSelectorGenerator_f(void* object)
{
    if (object != 0)
        hkbRadialSelectorGenerator_ctor(object);
}
}   // namespace f4m_141def430

// @f4 0x141def440
// cleanupLoadedObjecthkbRadialSelectorGenerator   hkbradialselectorgeneratorreflection.cpp:281
namespace f4m_141def450 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbRadialSelectorGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141def450

// @f4 0x141def450
// getVtablehkbRadialSelectorGenerator   hkbradialselectorgeneratorreflection.cpp:285
namespace f4m_141def460 {
// src: REASONED 0x141def460
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbRadialSelectorGenerator
{
public:
	hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbRadialSelectorGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbRadialSelectorGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141def460

// @f4 0x142b050f0
// `dynamic initializer for 'hkbRadialSelectorGeneratorClass''   hkbradialselectorgeneratorreflection.cpp:265
namespace f4m_142b05100 {
extern unsigned char hkbRadialSelectorGenerator_Default[];
extern unsigned char hkbRadialSelectorGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbRadialSelectorGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorClass_f, "hkbRadialSelectorGenerator", hkbGeneratorClass, 184, 0, 0, 0, 0, hkbRadialSelectorGenerator_Members, 8, hkbRadialSelectorGenerator_Default, 0, 0, 0);
}
}   // namespace f4m_142b05100

// @f4 0x142b05160
// `dynamic initializer for 'hkbRadialSelectorGeneratorGeneratorInfoClass''   hkbradialselectorgeneratorreflection.cpp:94
namespace f4m_142b05170 {
extern unsigned char hkbRadialSelectorGenerator_GeneratorInfoClass_Members[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorInfo_Default[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorGeneratorInfoClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorGeneratorInfoClass_f, "hkbRadialSelectorGeneratorGeneratorInfo", 0, 16, 0, 0, 0, 0, hkbRadialSelectorGenerator_GeneratorInfoClass_Members, 3, hkbRadialSelectorGeneratorGeneratorInfo_Default, 0, 0, 0);
}
}   // namespace f4m_142b05170

// @f4 0x142b051d0
// `dynamic initializer for 'hkbRadialSelectorGeneratorGeneratorPairClass''   hkbradialselectorgeneratorreflection.cpp:175
namespace f4m_142b051e0 {
extern unsigned char hkbRadialSelectorGenerator_GeneratorPairClass_Members[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorPair_Default[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorPairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorGeneratorPairClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorGeneratorPairClass_f, "hkbRadialSelectorGeneratorGeneratorPair", 0, 40, 0, 0, 0, 0, hkbRadialSelectorGenerator_GeneratorPairClass_Members, 3, hkbRadialSelectorGeneratorGeneratorPair_Default, 0, 0, 0);
}
}   // namespace f4m_142b051e0

// @f4 0x142b05240
// `dynamic initializer for 'hkbRadialSelectorGeneratorTypeInfo''   hkbradialselectorgeneratorreflection.cpp:307
namespace f4m_142b05250 {
extern const void* hkbRadialSelectorGeneratorTypeInfo_f;
extern const void* DAT_14656cfe8;
extern void (*DAT_14656cff0)();
extern void (*DAT_14656cff8)();
extern void* DAT_14656d000;
extern unsigned __int64 DAT_14656d008;
extern char DAT_142e6fa48[];
extern char DAT_142e6fa68[];
void* getVtablehkbRadialSelectorGenerator_f();
void finishLoadedObjecthkbRadialSelectorGenerator_f();
void cleanupLoadedObjecthkbRadialSelectorGenerator_f();

void init_hkbRadialSelectorGeneratorTypeInfo()
{
	void* pResult = getVtablehkbRadialSelectorGenerator_f();
	hkbRadialSelectorGeneratorTypeInfo_f = DAT_142e6fa48;
	DAT_14656cfe8 = DAT_142e6fa68;
	DAT_14656cff0 = finishLoadedObjecthkbRadialSelectorGenerator_f;
	DAT_14656cff8 = cleanupLoadedObjecthkbRadialSelectorGenerator_f;
	DAT_14656d000 = pResult;
	DAT_14656d008 = 0xb8;
}
}   // namespace f4m_142b05250

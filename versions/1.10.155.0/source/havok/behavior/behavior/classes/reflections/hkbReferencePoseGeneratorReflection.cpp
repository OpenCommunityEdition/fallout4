#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5de0
// finishLoadedObjecthkbReferencePoseGenerator   hkbreferenceposegeneratorreflection.cpp:69
namespace f4m_141de5df0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbReferencePoseGenerator_ctor(void* apThis);

void finishLoadedObjecthkbReferencePoseGenerator_f(void* apThis)
{
	if (apThis)
		hkbReferencePoseGenerator_ctor(apThis);
}
}   // namespace f4m_141de5df0

// @f4 0x141de5e00
// cleanupLoadedObjecthkbReferencePoseGenerator   hkbreferenceposegeneratorreflection.cpp:75
namespace f4m_141de5e10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbReferencePoseGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5e10

// @f4 0x141de5e10
// getVtablehkbReferencePoseGenerator   hkbreferenceposegeneratorreflection.cpp:79
namespace f4m_141de5e20 {
// src: PC_PDB_2019 0x141de5e20
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbReferencePoseGenerator
{
public:
	hkbReferencePoseGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbReferencePoseGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbReferencePoseGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5e20

// @f4 0x142afe6a0
// `dynamic initializer for 'hkbReferencePoseGeneratorClass''   hkbreferenceposegeneratorreflection.cpp:59
namespace f4m_142afe6b0 {
extern unsigned char hkbReferencePoseGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbReferencePoseGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbReferencePoseGeneratorClass()
{
    hkClass_ctor(hkbReferencePoseGeneratorClass_f, "hkbReferencePoseGenerator", hkbGeneratorClass, 144, 0, 0, 0, 0, hkbReferencePoseGenerator_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe6b0

// @f4 0x142afe710
// `dynamic initializer for 'hkbReferencePoseGeneratorTypeInfo''   hkbreferenceposegeneratorreflection.cpp:101
namespace f4m_142afe720 {
extern const void* hkbReferencePoseGeneratorTypeInfo_f;
extern const void* DAT_146568948;
extern void (*DAT_146568950)();
extern void (*DAT_146568958)();
extern void* DAT_146568960;
extern unsigned __int64 DAT_146568968;
extern char DAT_142ddc7d0[];
extern char DAT_142e5a148[];
void* getVtablehkbReferencePoseGenerator_f();
void finishLoadedObjecthkbReferencePoseGenerator_f();
void cleanupLoadedObjecthkbReferencePoseGenerator_f();

void init_hkbReferencePoseGeneratorTypeInfo()
{
	void* pResult = getVtablehkbReferencePoseGenerator_f();
	hkbReferencePoseGeneratorTypeInfo_f = DAT_142ddc7d0;
	DAT_146568948 = DAT_142e5a148;
	DAT_146568950 = finishLoadedObjecthkbReferencePoseGenerator_f;
	DAT_146568958 = cleanupLoadedObjecthkbReferencePoseGenerator_f;
	DAT_146568960 = pResult;
	DAT_146568968 = 0x90;
}
}   // namespace f4m_142afe720

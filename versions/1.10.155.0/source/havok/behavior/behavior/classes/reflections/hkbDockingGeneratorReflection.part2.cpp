#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1b80
// finishLoadedObjecthkbDockingGenerator   hkbdockinggeneratorreflection.cpp:226
namespace f4m_141de1b90 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDockingGenerator_ctor(void* apThis);

void finishLoadedObjecthkbDockingGenerator_f(void* apThis)
{
	if (apThis)
		hkbDockingGenerator_ctor(apThis);
}
}   // namespace f4m_141de1b90

// @f4 0x141de1ba0
// cleanupLoadedObjecthkbDockingGenerator   hkbdockinggeneratorreflection.cpp:232
namespace f4m_141de1bb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDockingGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1bb0

// @f4 0x141de1bb0
// getVtablehkbDockingGenerator   hkbdockinggeneratorreflection.cpp:236
namespace f4m_141de1bc0 {
// src: PC_PDB_2019 0x141de1bc0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbDockingGenerator
{
public:
    hkbDockingGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbDockingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbDockingGenerator shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de1bc0

// @f4 0x142afb4b0
// `dynamic initializer for 'hkbDockingGenerator::Members''   hkbdockinggeneratorreflection.cpp:167
namespace f4m_142afb4c0 {
extern uint64_t hkbDockingGeneratorBlendTypeEnum;
extern uint64_t DAT_143857048;
extern uint64_t hkbDockingGeneratorDockingFlagBitsEnum;
extern uint64_t DAT_143857070;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_143857048 = hkbDockingGeneratorBlendTypeEnum;
    DAT_143857070 = hkbDockingGeneratorDockingFlagBitsEnum;
}
}   // namespace f4m_142afb4c0

// @f4 0x142afb4d0
// `dynamic initializer for 'hkbDockingGeneratorClass''   hkbdockinggeneratorreflection.cpp:216
namespace f4m_142afb4e0 {
extern unsigned char hkbDockingGeneratorEnums[];
extern const char hkbDockingGenerator_Default[];
extern unsigned char hkbDockingGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbDockingGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbDockingGeneratorClass()
{
    hkClass_ctor(hkbDockingGeneratorClass_f, "hkbDockingGenerator", hkbGeneratorClass, 224, 0, 0, hkbDockingGeneratorEnums, 2, hkbDockingGenerator_Members, 12, hkbDockingGenerator_Default, 0, 0, 1);
}
}   // namespace f4m_142afb4e0

// @f4 0x142afb550
// `dynamic initializer for 'hkbDockingGeneratorTypeInfo''   hkbdockinggeneratorreflection.cpp:258
namespace f4m_142afb560 {
extern const void* hkbDockingGeneratorTypeInfo_f;
extern const void* DAT_146566aa8;
extern void (*DAT_146566ab0)();
extern void (*DAT_146566ab8)();
extern void* DAT_146566ac0;
extern unsigned __int64 DAT_146566ac8;
extern char DAT_142e4f440[];
extern char DAT_142e4f458[];
void* getVtablehkbDockingGenerator_f();
void finishLoadedObjecthkbDockingGenerator_f();
void cleanupLoadedObjecthkbDockingGenerator_f();

void init_hkbDockingGeneratorTypeInfo()
{
	void* pResult = getVtablehkbDockingGenerator_f();
	hkbDockingGeneratorTypeInfo_f = DAT_142e4f440;
	DAT_146566aa8 = DAT_142e4f458;
	DAT_146566ab0 = finishLoadedObjecthkbDockingGenerator_f;
	DAT_146566ab8 = cleanupLoadedObjecthkbDockingGenerator_f;
	DAT_146566ac0 = pResult;
	DAT_146566ac8 = 0xe0;
}
}   // namespace f4m_142afb560

#include "f4_common.h"


// @f4 0x141df30c0
// finishLoadedObjectDynamicAnimationTaggingGenerator   dynamicanimationtagginggeneratorreflection.cpp:99
namespace f4m_141df30d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void DynamicAnimationTaggingGenerator_ctor(void* apThis);

void finishLoadedObjectDynamicAnimationTaggingGenerator_f(void* apThis)
{
	if (apThis)
		DynamicAnimationTaggingGenerator_ctor(apThis);
}
}   // namespace f4m_141df30d0

// @f4 0x141df30e0
// cleanupLoadedObjectDynamicAnimationTaggingGenerator   dynamicanimationtagginggeneratorreflection.cpp:105
namespace f4m_141df30f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectDynamicAnimationTaggingGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df30f0

// @f4 0x141df30f0
// getVtableDynamicAnimationTaggingGenerator   dynamicanimationtagginggeneratorreflection.cpp:109
namespace f4m_141df3100 {
// src: PC_PDB_2019 0x141df3100

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class DynamicAnimationTaggingGenerator
{
public:
    DynamicAnimationTaggingGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xa0];
};

void* getVtableDynamicAnimationTaggingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    DynamicAnimationTaggingGenerator shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df3100

// @f4 0x142b09390
// `dynamic initializer for 'DynamicAnimationTaggingGeneratorClass''   dynamicanimationtagginggeneratorreflection.cpp:89
namespace f4m_142b093a0 {
extern char DynamicAnimationTaggingGeneratorClass_f[];
extern char DAT_142e7fc90[];
extern char hkbGeneratorClass[];
extern char DynamicAnimationTaggingGeneratorClass_Members[];
extern char DynamicAnimationTaggingGenerator_Default[];
void hkClass_ctor(void*, void*, void*, unsigned int, unsigned __int64, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, void*, unsigned __int64, unsigned int, unsigned int);

void init_DynamicAnimationTaggingGeneratorClass()
{
	hkClass_ctor(DynamicAnimationTaggingGeneratorClass_f, DAT_142e7fc90, hkbGeneratorClass, 0xa0, 0, 0, 0, 0, DynamicAnimationTaggingGeneratorClass_Members, 1, DynamicAnimationTaggingGenerator_Default, 0, 0, 1);
}
}   // namespace f4m_142b093a0

// @f4 0x142b09400
// `dynamic initializer for 'DynamicAnimationTaggingGeneratorTypeInfo''   dynamicanimationtagginggeneratorreflection.cpp:131
namespace f4m_142b09410 {
extern const void* DynamicAnimationTaggingGeneratorTypeInfo_f;
extern const void* DAT_14656fa48;
extern void (*DAT_14656fa50)();
extern void (*DAT_14656fa58)();
extern void* DAT_14656fa60;
extern unsigned __int64 DAT_14656fa68;
extern char DAT_142e7fc90[];
extern char DAT_142e7fcb8[];
void* getVtableDynamicAnimationTaggingGenerator_f();
void finishLoadedObjectDynamicAnimationTaggingGenerator_f();
void cleanupLoadedObjectDynamicAnimationTaggingGenerator_f();

void init_DynamicAnimationTaggingGeneratorTypeInfo()
{
	void* pResult = getVtableDynamicAnimationTaggingGenerator_f();
	DynamicAnimationTaggingGeneratorTypeInfo_f = DAT_142e7fc90;
	DAT_14656fa48 = DAT_142e7fcb8;
	DAT_14656fa50 = finishLoadedObjectDynamicAnimationTaggingGenerator_f;
	DAT_14656fa58 = cleanupLoadedObjectDynamicAnimationTaggingGenerator_f;
	DAT_14656fa60 = pResult;
	DAT_14656fa68 = 0xa0;
}
}   // namespace f4m_142b09410

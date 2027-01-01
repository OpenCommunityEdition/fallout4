#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1ba0
// finishLoadedObjectBSOffsetAnimationGenerator   bsoffsetanimationgeneratorreflection.cpp:159
namespace f4m_141df1bb0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSOffsetAnimationGenerator_ctor(void* apThis);

void finishLoadedObjectBSOffsetAnimationGenerator_f(void* apThis)
{
	if (apThis)
		BSOffsetAnimationGenerator_ctor(apThis);
}
}   // namespace f4m_141df1bb0

// @f4 0x141df1bc0
// cleanupLoadedObjectBSOffsetAnimationGenerator   bsoffsetanimationgeneratorreflection.cpp:165
namespace f4m_141df1bd0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSOffsetAnimationGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1bd0

// @f4 0x141df1bd0
// getVtableBSOffsetAnimationGenerator   bsoffsetanimationgeneratorreflection.cpp:169
namespace f4m_141df1be0 {
void BSOffsetAnimationGenerator_ctor(void* buffer, uint32_t flags);

void* getVtableBSOffsetAnimationGenerator_f()
{
    uint8_t buffer[0xF0];
    BSOffsetAnimationGenerator_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141df1be0

// @f4 0x142b07df0
// `dynamic initializer for 'BSOffsetAnimationGeneratorClass''   bsoffsetanimationgeneratorreflection.cpp:149
namespace f4m_142b07e00 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass BSOffsetAnimationGeneratorClass_f;
extern const hkClass hkbGeneratorClass;
extern const hkClassMember BSOffsetAnimationGenerator_Members; extern const char BSOffsetAnimationGenerator_Default;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_BSOffsetAnimationGeneratorClass()
{
    hkClass_ctor(&BSOffsetAnimationGeneratorClass_f, "BSOffsetAnimationGenerator", &hkbGeneratorClass,
                  0xf0, 0, 0, 0, 0, &BSOffsetAnimationGenerator_Members, 11, &BSOffsetAnimationGenerator_Default, 0, 0, 1);
}
}   // namespace f4m_142b07e00

// @f4 0x142b07e60
// `dynamic initializer for 'BSOffsetAnimationGeneratorTypeInfo''   bsoffsetanimationgeneratorreflection.cpp:191
namespace f4m_142b07e70 {
extern const void* BSOffsetAnimationGeneratorTypeInfo_f;
extern const void* DAT_14656ec38;
extern void (*DAT_14656ec40)();
extern void (*DAT_14656ec48)();
extern void* DAT_14656ec50;
extern unsigned __int64 DAT_14656ec58;
extern char DAT_142e7b4f8[];
extern char DAT_142e7b518[];
void* getVtableBSOffsetAnimationGenerator_f();
void finishLoadedObjectBSOffsetAnimationGenerator_f();
void cleanupLoadedObjectBSOffsetAnimationGenerator_f();

void init_BSOffsetAnimationGeneratorTypeInfo()
{
	void* pResult = getVtableBSOffsetAnimationGenerator_f();
	BSOffsetAnimationGeneratorTypeInfo_f = DAT_142e7b4f8;
	DAT_14656ec38 = DAT_142e7b518;
	DAT_14656ec40 = finishLoadedObjectBSOffsetAnimationGenerator_f;
	DAT_14656ec48 = cleanupLoadedObjectBSOffsetAnimationGenerator_f;
	DAT_14656ec50 = pResult;
	DAT_14656ec58 = 0xf0;
}
}   // namespace f4m_142b07e70

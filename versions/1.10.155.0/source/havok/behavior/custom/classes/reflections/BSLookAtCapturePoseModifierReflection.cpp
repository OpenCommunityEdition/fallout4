#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df17f0
// finishLoadedObjectBSLookAtCapturePoseModifier   bslookatcaptureposemodifierreflection.cpp:113
namespace f4m_141df1800 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLookAtCapturePoseModifier_ctor(void* apThis);

void finishLoadedObjectBSLookAtCapturePoseModifier_f(void* apThis)
{
	if (apThis)
		BSLookAtCapturePoseModifier_ctor(apThis);
}
}   // namespace f4m_141df1800

// @f4 0x141df1810
// cleanupLoadedObjectBSLookAtCapturePoseModifier   bslookatcaptureposemodifierreflection.cpp:119
namespace f4m_141df1820 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLookAtCapturePoseModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1820

// @f4 0x141df1820
// getVtableBSLookAtCapturePoseModifier   bslookatcaptureposemodifierreflection.cpp:123
namespace f4m_141df1830 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void BSLookAtCapturePoseModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLookAtCapturePoseModifier_f()
{
    Result result;
    BSLookAtCapturePoseModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1830

// @f4 0x142b078b0
// `dynamic initializer for 'BSLookAtCapturePoseModifierClass''   bslookatcaptureposemodifierreflection.cpp:103
namespace f4m_142b078c0 {
class hkClass;
class hkClassMember;

extern hkClass BSLookAtCapturePoseModifierClass_f;                 // BSLookAtCapturePoseModifier's class
extern hkClass hkbModifierClass;                 // its parent class
extern const hkClassMember BSLookAtCapturePoseModifier_Members[];   // its declared members
extern const uint8_t BSLookAtCapturePoseModifier_Default[];         // its default values
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "BSLookAtCapturePoseModifier" (dynamic initializer of the class's reflection data)
void InitBSLookAtCapturePoseModifierClass()
{
    hkClass_ctor(&BSLookAtCapturePoseModifierClass_f, "BSLookAtCapturePoseModifier", &hkbModifierClass, 0x60, nullptr, 0, nullptr, 0,
                  BSLookAtCapturePoseModifier_Members, 3, BSLookAtCapturePoseModifier_Default, nullptr, 0, 0);
}
}   // namespace f4m_142b078c0

// @f4 0x142b07920
// `dynamic initializer for 'BSLookAtCapturePoseModifierTypeInfo''   bslookatcaptureposemodifierreflection.cpp:145
namespace f4m_142b07930 {
extern const char* BSLookAtCapturePoseModifierTypeInfo_f;
extern const char* DAT_14656e918;
extern void* DAT_14656e920;
extern void* DAT_14656e928;
extern void* DAT_14656e930;
extern unsigned __int64 DAT_14656e938;
void* getVtableBSLookAtCapturePoseModifier_f();
void finishLoadedObjectBSLookAtCapturePoseModifier_f(void* apObject);
void cleanupLoadedObjectBSLookAtCapturePoseModifier_f(void* apObject);

void init_BSLookAtCapturePoseModifierTypeInfo()
{
	void* pType = getVtableBSLookAtCapturePoseModifier_f();
	BSLookAtCapturePoseModifierTypeInfo_f = "BSLookAtCapturePoseModifier";
	DAT_14656e918 = "!BSLookAtCapturePoseModifier";
	DAT_14656e920 = finishLoadedObjectBSLookAtCapturePoseModifier_f;
	DAT_14656e928 = cleanupLoadedObjectBSLookAtCapturePoseModifier_f;
	DAT_14656e930 = pType;
	DAT_14656e938 = 0x60;
}
}   // namespace f4m_142b07930

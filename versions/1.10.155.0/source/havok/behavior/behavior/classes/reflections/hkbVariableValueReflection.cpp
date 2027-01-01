#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a4b0
// cleanupLoadedObjecthkbVariableBounds   hkbvariablevaluereflection.cpp:68
namespace f4m_141a6a4c0 {
void cleanupLoadedObjecthkbVariableBounds_f()
{
}
}   // namespace f4m_141a6a4c0

// @f4 0x141a6a4c0
// cleanupLoadedObjecthkbVariableValue   hkbvariablevaluereflection.cpp:113
namespace f4m_141a6a4d0 {
void cleanupLoadedObjecthkbVariableValue_f()
{
}
}   // namespace f4m_141a6a4d0

// @f4 0x142ae80f0
// `dynamic initializer for 'hkbVariableBoundsClass''   hkbvariablevaluereflection.cpp:58
namespace f4m_142ae8100 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbVariableBoundsClass_f;
extern hkClassMember const hkbVariableBoundsClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbVariableBounds"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbVariableBounds()
{
    hkClass_ctor(&hkbVariableBoundsClass_f, "hkbVariableBounds", 0, 8, 0, 0, 0, 0, hkbVariableBoundsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8100

// @f4 0x142ae8150
// `dynamic initializer for 'hkbVariableValueClass''   hkbvariablevaluereflection.cpp:103
namespace f4m_142ae8160 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbVariableValueClass_f;
extern hkClassMember const hkbVariableValue_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbVariableValue"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbVariableValue()
{
    hkClass_ctor(&hkbVariableValueClass_f, "hkbVariableValue", 0, 4, 0, 0, 0, 0, hkbVariableValue_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8160

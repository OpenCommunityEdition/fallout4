#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae7d60
// `dynamic initializer for 'hkbConditionClass''   hkbconditionreflection.cpp:52
namespace f4m_142ae7d70 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbConditionClass_f;
extern const hkClass hkReferencedObjectClass_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbCondition"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbCondition()
{
    hkClass_ctor(&hkbConditionClass_f, "hkbCondition", &hkReferencedObjectClass_f, 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7d70

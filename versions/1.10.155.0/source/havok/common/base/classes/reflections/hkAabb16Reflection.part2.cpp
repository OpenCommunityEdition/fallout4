#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89500
// hkAabb16::staticClass   hkaabb16reflection.cpp:61
namespace f4m_141a89510 {
extern unsigned char hkAabb16Class_f[];

void* hkAabb16_staticClass()
{
    return hkAabb16Class_f;
}
}   // namespace f4m_141a89510

// @f4 0x141a89510
// cleanupLoadedObjecthkAabb16   hkaabb16reflection.cpp:68
namespace f4m_141a89520 {
void cleanupLoadedObjecthkAabb16_f()
{
}
}   // namespace f4m_141a89520

// @f4 0x142ae9120
// `dynamic initializer for 'hkAabb16Class''   hkaabb16reflection.cpp:58
namespace f4m_142ae9130 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkAabb16Class_f;
extern hkClassMember const hkAabb16Class_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkAabb16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkAabb16()
{
    hkClass_ctor(&hkAabb16Class_f, "hkAabb16", 0, 0x10, 0, 0, 0, 0, hkAabb16Class_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9130

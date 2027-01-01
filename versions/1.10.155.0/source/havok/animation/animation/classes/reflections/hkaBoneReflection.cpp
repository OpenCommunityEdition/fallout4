#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a430
// finishLoadedObjecthkaBone   hkabonereflection.cpp:65
namespace f4m_141a6a440 {
void hkStringPtr_ctor(void* object);

void finishLoadedObjecthkaBone_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor(object);
}
}   // namespace f4m_141a6a440

// @f4 0x141a6a450
// cleanupLoadedObjecthkaBone   hkabonereflection.cpp:71
namespace f4m_141a6a460 {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkaBone_f(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace f4m_141a6a460

// @f4 0x141a6a460
// hkaBone::hkaBone   hkabone.h:38
namespace f4m_141a6a470 {
void hkStringPtr_ctor(void*);

void* hkaBone_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141a6a470

// @f4 0x142ae8090
// `dynamic initializer for 'hkaBoneClass''   hkabonereflection.cpp:55
namespace f4m_142ae80a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaBoneClass_f;
extern hkClassMember const hkaBoneClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaBone"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaBone()
{
    hkClass_ctor(&hkaBoneClass_f, "hkaBone", 0, 0x10, 0, 0, 0, 0, hkaBoneClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae80a0

#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea440
// hkbPhysicsInterface::staticClass   hkbphysicsinterfacereflection.cpp:55
namespace f4m_141dea450 {
extern unsigned char hkbPhysicsInterfaceClass_f[];

void* hkbPhysicsInterface_staticClass()
{
    return hkbPhysicsInterfaceClass_f;
}
}   // namespace f4m_141dea450

// @f4 0x142b023e0
// `dynamic initializer for 'hkbPhysicsInterfaceClass''   hkbphysicsinterfacereflection.cpp:52
namespace f4m_142b023f0 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbPhysicsInterfaceClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, uint32_t, int64_t, int, int64_t, int, int64_t, int64_t, uint32_t, int);

void init_hkbPhysicsInterfaceClass()
{
    hkClass_ctor(hkbPhysicsInterfaceClass_f, "hkbPhysicsInterface", hkReferencedObjectClass_f, 24, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0);
}
}   // namespace f4m_142b023f0

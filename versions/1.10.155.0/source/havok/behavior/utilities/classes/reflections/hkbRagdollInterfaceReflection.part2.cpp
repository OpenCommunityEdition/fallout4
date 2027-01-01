#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea450
// hkbRagdollInterface::staticClass   hkbragdollinterfacereflection.cpp:55
namespace f4m_141dea460 {
extern unsigned char hkbRagdollInterfaceClass_f[];

void* hkbRagdollInterface_staticClass()
{
    return hkbRagdollInterfaceClass_f;
}
}   // namespace f4m_141dea460

// @f4 0x142b02440
// `dynamic initializer for 'hkbRagdollInterfaceClass''   hkbragdollinterfacereflection.cpp:52
namespace f4m_142b02450 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbRagdollInterfaceClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbRagdollInterfaceClass()
{
    hkClass_ctor(hkbRagdollInterfaceClass_f, "hkbRagdollInterface", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b02450

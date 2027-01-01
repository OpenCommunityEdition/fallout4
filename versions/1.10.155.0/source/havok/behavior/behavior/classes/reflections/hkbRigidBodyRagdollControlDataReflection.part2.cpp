#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x142b01610
// `dynamic initializer for 'hkbRigidBodyRagdollControlDataClass''   hkbrigidbodyragdollcontroldatareflection.cpp:353
namespace f4m_142b01620 {
extern unsigned char hkbRigidBodyRagdollControlData_Default[];
extern unsigned char hkbRigidBodyRagdollControlDataClass_Members[];
extern unsigned char hkbRigidBodyRagdollControlDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbRigidBodyRagdollControlDataClass()
{
    hkClass_ctor(hkbRigidBodyRagdollControlDataClass_f, "hkbRigidBodyRagdollControlData", 0, 64, 0, 0, 0, 0, hkbRigidBodyRagdollControlDataClass_Members, 2, hkbRigidBodyRagdollControlData_Default, 0, 0, 2);
}
}   // namespace f4m_142b01620

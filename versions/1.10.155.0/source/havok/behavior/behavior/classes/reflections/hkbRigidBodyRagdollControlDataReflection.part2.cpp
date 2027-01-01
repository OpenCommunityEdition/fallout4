#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9670
// hkbKeyFrameControlData::staticClass   hkbrigidbodyragdollcontroldatareflection.cpp:257
namespace f4m_141de9680 {
extern unsigned char hkbKeyFrameControlDataClass_f[];

void* hkbKeyFrameControlData_staticClass()
{
    return hkbKeyFrameControlDataClass_f;
}
}   // namespace f4m_141de9680

// @f4 0x141de9680
// hkbRigidBodyRagdollControlData::staticClass   hkbrigidbodyragdollcontroldatareflection.cpp:356
namespace f4m_141de9690 {
extern unsigned char hkbRigidBodyRagdollControlDataClass_f[];

void* hkbRigidBodyRagdollControlData_staticClass()
{
    return hkbRigidBodyRagdollControlDataClass_f;
}
}   // namespace f4m_141de9690

// @f4 0x141de9690
// finishLoadedObjecthkbKeyFrameControlData   hkbrigidbodyragdollcontroldatareflection.cpp:264
namespace f4m_141de96a0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbKeyFrameControlData_f() {
}
}   // namespace f4m_141de96a0

// @f4 0x141de96a0
// cleanupLoadedObjecthkbKeyFrameControlData   hkbrigidbodyragdollcontroldatareflection.cpp:270
namespace f4m_141de96b0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbKeyFrameControlData_f() {
}
}   // namespace f4m_141de96b0

// @f4 0x141de96b0
// finishLoadedObjecthkbRigidBodyRagdollControlData   hkbrigidbodyragdollcontroldatareflection.cpp:363
namespace f4m_141de96c0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbRigidBodyRagdollControlData_f() {
}
}   // namespace f4m_141de96c0

// @f4 0x141de96c0
// cleanupLoadedObjecthkbRigidBodyRagdollControlData   hkbrigidbodyragdollcontroldatareflection.cpp:369
namespace f4m_141de96d0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRigidBodyRagdollControlData_f() {
}
}   // namespace f4m_141de96d0

// @f4 0x142b015a0
// `dynamic initializer for 'hkbKeyFrameControlDataClass''   hkbrigidbodyragdollcontroldatareflection.cpp:254
namespace f4m_142b015b0 {
extern unsigned char hkbKeyFrameControlDataClass_Members[];
extern const char hkbKeyFrameControlData_Default[];
extern unsigned char hkbKeyFrameControlDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hkbKeyFrameControlDataClass()
{
    hkClass_ctor(hkbKeyFrameControlDataClass_f, "hkbKeyFrameControlData", 0, 48, 0, 0, 0, 0, hkbKeyFrameControlDataClass_Members, 12, hkbKeyFrameControlData_Default, 0, 0, 0);
}
}   // namespace f4m_142b015b0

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

#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab96d0
// finishLoadedObjecthkxAnimatedQuaternion   hkxanimatedquaternionreflection.cpp:67
namespace f4m_141ab96e0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e075b8;

void finishLoadedObjecthkxAnimatedQuaternion_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e075b8;
    }
}
}   // namespace f4m_141ab96e0

// @f4 0x141ab96f0
// cleanupLoadedObjecthkxAnimatedQuaternion   hkxanimatedquaternionreflection.cpp:73
namespace f4m_141ab9700 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedQuaternion_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9700

// @f4 0x141ab9700
// getVtablehkxAnimatedQuaternion   hkxanimatedquaternionreflection.cpp:77
namespace f4m_141ab9710 {
extern unsigned char DAT_142e075b8[];

void* getVtablehkxAnimatedQuaternion_f()
{
    return DAT_142e075b8;
}
}   // namespace f4m_141ab9710

// @f4 0x142aeaca0
// `dynamic initializer for 'hkxAnimatedQuaternionClass''   hkxanimatedquaternionreflection.cpp:57
namespace f4m_142aeacb0 {
extern unsigned char hkxAnimatedQuaternionClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAnimatedQuaternionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedQuaternionClass()
{
    hkClass_ctor(hkxAnimatedQuaternionClass_f, "hkxAnimatedQuaternion", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkxAnimatedQuaternionClass_Members, 1, 0, 0, 0, 2);
}
}   // namespace f4m_142aeacb0

// @f4 0x142aead10
// `dynamic initializer for 'hkxAnimatedQuaternionTypeInfo''   hkxanimatedquaternionreflection.cpp:99
namespace f4m_142aead20 {
// src: Havok 2014 SDK (class name hkxAnimatedQuaternion)
// Static records of the hkxAnimatedQuaternion class: name, memory-tracker name, value, and object size.
extern const char* hkxAnimatedQuaternionTypeInfo_f;
extern const char* DAT_145b0cd98;
extern void* DAT_145b0cda0;
extern void* DAT_145b0cda8;
extern void* DAT_145b0cdb0;
extern int64_t DAT_145b0cdb8;
extern char finishLoadedObjecthkxAnimatedQuaternion_2;
extern char cleanupLoadedObjecthkxAnimatedQuaternion_2;
void* getVtablehkxAnimatedQuaternion_f(void);

// Fills the static class record for hkxAnimatedQuaternion (32-byte object).
void init_hkxAnimatedQuaternionTypeInfo(void) {
  void* parent = getVtablehkxAnimatedQuaternion_f();
  DAT_145b0cdb8 = 0x20;
  hkxAnimatedQuaternionTypeInfo_f = "hkxAnimatedQuaternion";
  DAT_145b0cd98 = "!hkxAnimatedQuaternion";
  DAT_145b0cda0 = &finishLoadedObjecthkxAnimatedQuaternion_2;
  DAT_145b0cda8 = &cleanupLoadedObjecthkxAnimatedQuaternion_2;
  DAT_145b0cdb0 = parent;
}
}   // namespace f4m_142aead20

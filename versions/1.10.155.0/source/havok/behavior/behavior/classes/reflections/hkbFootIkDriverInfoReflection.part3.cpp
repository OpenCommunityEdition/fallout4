#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b4060
// hkbFootIkDriverInfo::staticClass   hkbfootikdriverinforeflection.cpp:529
namespace f4m_1419b4070 {
extern unsigned char hkbFootIkDriverInfoClass_f[];

void* hkbFootIkDriverInfo_staticClass()
{
    return hkbFootIkDriverInfoClass_f;
}
}   // namespace f4m_1419b4070

// @f4 0x1419b4070
// hkbFootIkDriverInfo::Leg::staticClass   hkbfootikdriverinforeflection.cpp:286
namespace f4m_1419b4080 {
extern unsigned char hkbFootIkDriverInfoLegClass_f[];

void* hkbFootIkDriverInfo_Leg_staticClass()
{
    return hkbFootIkDriverInfoLegClass_f;
}
}   // namespace f4m_1419b4080

// @f4 0x1419b4080
// finishLoadedObjecthkbFootIkDriverInfoLeg   hkbfootikdriverinforeflection.cpp:293
namespace f4m_1419b4090 {
// Nothing to unload for a foot-IK driver info leg.  The generated cleanup name
// is shared with 0x1419b40a0, so both copies keep their own placeholder names.
// src: PC_PDB_2019 0x1419b4090
extern "C" void finishLoadedObjecthkbFootIkDriverInfoLeg_f()
{
}
}   // namespace f4m_1419b4090

// @f4 0x1419b4090
// cleanupLoadedObjecthkbFootIkDriverInfoLeg   hkbfootikdriverinforeflection.cpp:299
namespace f4m_1419b40a0 {
// Nothing to unload for a foot-IK driver info leg (duplicate generated name; own
// placeholder so the two copies never collide).
// src: PC_PDB_2019 0x1419b40a0
extern "C" void cleanupLoadedObjecthkbFootIkDriverInfoLeg_f()
{
}
}   // namespace f4m_1419b40a0

// @f4 0x1419b40a0
// finishLoadedObjecthkbFootIkDriverInfo   hkbfootikdriverinforeflection.cpp:536
namespace f4m_1419b40b0 {
extern uint8_t DAT_142de6f28;

void finishLoadedObjecthkbFootIkDriverInfo_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de6f28;
    }
}
}   // namespace f4m_1419b40b0

// @f4 0x1419b40c0
// cleanupLoadedObjecthkbFootIkDriverInfo   hkbfootikdriverinforeflection.cpp:542
namespace f4m_1419b40d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbFootIkDriverInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b40d0

// @f4 0x1419b40d0
// getVtablehkbFootIkDriverInfo   hkbfootikdriverinforeflection.cpp:546
namespace f4m_1419b40e0 {
extern unsigned char DAT_142de6f28[];

void* getVtablehkbFootIkDriverInfo_f()
{
    return DAT_142de6f28;
}
}   // namespace f4m_1419b40e0

// @f4 0x1419b4110
// hkbFootIkDriverInfo::Leg::Leg   hkbfootikdriverinfo.h:135
namespace f4m_1419b4120 {
// src: PC_PDB_2019 0x1419b4120  hkbFootIkDriverInfo::Leg::Leg(hkFinishLoadedObjectFlag flag)
struct hkbFootIkDriverInfo_Leg_ctor
{
    hkbFootIkDriverInfo_Leg_ctor();
};

hkbFootIkDriverInfo_Leg_ctor::hkbFootIkDriverInfo_Leg_ctor()
{
}
}   // namespace f4m_1419b4120

// @f4 0x1419b4120
// hkbFootIkDriverInfo::hkbFootIkDriverInfo   hkbfootikdriverinfo.h:211
namespace f4m_1419b4130 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de6f28[];

Object* hkbFootIkDriverInfo_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142de6f28;
    return apArg1;
}
}   // namespace f4m_1419b4130

// @f4 0x142ae5070
// `dynamic initializer for 'hkbFootIkDriverInfoClass''   hkbfootikdriverinforeflection.cpp:526
namespace f4m_142ae5080 {
extern const unsigned char hkbFootIkDriverInfoClass_Members[];
extern const unsigned char hkbFootIkDriverInfo_Default[];
extern const char DAT_142de6fa8[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbFootIkDriverInfoClass_f[];

void hkClass_ctor(
    void *result,
    const char *className,
    const void *parentClass,
    int objectSizeInBytes,
    const void *implementedInterfaces,
    int numImplementedInterfaces,
    const void *declaredEnums,
    int numDeclaredEnums,
    const void *declaredMembers,
    int numDeclaredMembers,
    const void *defaults,
    const void *attributes,
    uint32_t flags,
    uint32_t version);

void init_hkbFootIkDriverInfoClass(void)
{
    hkClass_ctor(
        hkbFootIkDriverInfoClass_f,
        DAT_142de6fa8,
        hkReferencedObjectClass_f,
        72,
        nullptr,
        0,
        nullptr,
        0,
        hkbFootIkDriverInfoClass_Members,
        13,
        hkbFootIkDriverInfo_Default,
        nullptr,
        0,
        1u);
}
}   // namespace f4m_142ae5080

// @f4 0x142ae50e0
// `dynamic initializer for 'hkbFootIkDriverInfoLegClass''   hkbfootikdriverinforeflection.cpp:283
namespace f4m_142ae50f0 {
extern unsigned char hkbFootIkDriverInfo_LegClass_Members[];
extern const char hkbFootIkDriverInfoLeg_Default[];
extern unsigned char hkbFootIkDriverInfoLegClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkDriverInfoLegClass()
{
    hkClass_ctor(hkbFootIkDriverInfoLegClass_f, "hkbFootIkDriverInfoLeg", 0, 80, 0, 0, 0, 0, hkbFootIkDriverInfo_LegClass_Members, 14, hkbFootIkDriverInfoLeg_Default, 0, 0, 1);
}
}   // namespace f4m_142ae50f0

// @f4 0x142ae5150
// `dynamic initializer for 'hkbFootIkDriverInfoTypeInfo''   hkbfootikdriverinforeflection.cpp:568
namespace f4m_142ae5160 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbFootIkDriverInfo_f();
void finishLoadedObjecthkbFootIkDriverInfo_f();
void cleanupLoadedObjecthkbFootIkDriverInfo_f();

extern const char* hkbFootIkDriverInfoTypeInfo_f;
extern const char* DAT_145b09268;
extern void (*DAT_145b09270)();
extern void (*DAT_145b09278)();
extern void* DAT_145b09280;
extern uint64_t DAT_145b09288;

void init_hkbFootIkDriverInfoTypeInfo()
{
    void* parent = getVtablehkbFootIkDriverInfo_f();
    DAT_145b09288 = 0x48;
    hkbFootIkDriverInfoTypeInfo_f = "hkbFootIkDriverInfo";
    DAT_145b09268 = "!hkbFootIkDriverInfo";
    DAT_145b09270 = finishLoadedObjecthkbFootIkDriverInfo_f;
    DAT_145b09278 = cleanupLoadedObjecthkbFootIkDriverInfo_f;
    DAT_145b09280 = parent;
}
}   // namespace f4m_142ae5160

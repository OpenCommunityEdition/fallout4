#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e082e0
// cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties   hknpvehicledefaultbrakereflection.cpp:69
namespace f4m_141e082f0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties_f() {
}
}   // namespace f4m_141e082f0

// @f4 0x141e082f0
// finishLoadedObjecthknpVehicleDefaultBrake   hknpvehicledefaultbrakereflection.cpp:118
namespace f4m_141e08300 {
extern uint8_t DAT_142e934a0;

void finishLoadedObjecthknpVehicleDefaultBrake_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e934a0;
    }
}
}   // namespace f4m_141e08300

// @f4 0x141e08310
// cleanupLoadedObjecthknpVehicleDefaultBrake   hknpvehicledefaultbrakereflection.cpp:124
namespace f4m_141e08320 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDefaultBrake_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08320

// @f4 0x141e08320
// getVtablehknpVehicleDefaultBrake   hknpvehicledefaultbrakereflection.cpp:128
namespace f4m_141e08330 {
extern unsigned char DAT_142e934a0[];

void* getVtablehknpVehicleDefaultBrake_f()
{
    return DAT_142e934a0;
}
}   // namespace f4m_141e08330

// @f4 0x141e08360
// hknpVehicleBrake::hknpVehicleBrake   hknpvehiclebrake.h:48
namespace f4m_141e08370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93470[];

Object* hknpVehicleBrake_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93470;
    return apArg1;
}
}   // namespace f4m_141e08370

// @f4 0x141e08370
// hknpVehicleDefaultBrake::hknpVehicleDefaultBrake   hknpvehicledefaultbrake.h:53
namespace f4m_141e08380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e934a0[];

Object* hknpVehicleDefaultBrake_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e934a0;
    return apArg1;
}
}   // namespace f4m_141e08380

// @f4 0x142b120f0
// `dynamic initializer for 'hknpVehicleDefaultBrakeClass''   hknpvehicledefaultbrakereflection.cpp:108
namespace f4m_142b12100 {
extern unsigned char hknpVehicleDefaultBrakeClass_Members[];
extern unsigned char hknpVehicleBrakeClass[];
extern unsigned char hknpVehicleDefaultBrakeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultBrakeClass()
{
    hkClass_ctor(hknpVehicleDefaultBrakeClass_f, "hknpVehicleDefaultBrake", hknpVehicleBrakeClass, 40, 0, 0, 0, 0, hknpVehicleDefaultBrakeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b12100

// @f4 0x142b12160
// `dynamic initializer for 'hknpVehicleDefaultBrakeTypeInfo''   hknpvehicledefaultbrakereflection.cpp:150
namespace f4m_142b12170 {
// Reflection type info record of the Havok brake class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo hknpVehicleDefaultBrakeTypeInfo_f;
extern const char DAT_142e93530[];  // "hknpVehicleDefaultBrake"
extern const char DAT_142e93548[];  // "!hknpVehicleDefaultBrake"

void** getVtablehknpVehicleDefaultBrake_f();          // getVtablehknpVehicleDefaultBrake
void finishLoadedObjecthknpVehicleDefaultBrake_f(void*, int);  // finishLoadedObjecthknpVehicleDefaultBrake
void cleanupLoadedObjecthknpVehicleDefaultBrake_f(void*);       // cleanupLoadedObjecthknpVehicleDefaultBrake

// dynamic initializer for 'hknpVehicleDefaultBrakeTypeInfo'  // src: PDB 1.10.155
void init_hknpVehicleDefaultBrakeTypeInfo()
{
    void** vtable = getVtablehknpVehicleDefaultBrake_f();
    hknpVehicleDefaultBrakeTypeInfo_f.m_typeName = DAT_142e93530;
    hknpVehicleDefaultBrakeTypeInfo_f.m_size = 40;  // sizeof(hknpVehicleDefaultBrake)
    hknpVehicleDefaultBrakeTypeInfo_f.m_scopedName = DAT_142e93548;
    hknpVehicleDefaultBrakeTypeInfo_f.m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultBrake_f;
    hknpVehicleDefaultBrakeTypeInfo_f.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultBrake_f;
    hknpVehicleDefaultBrakeTypeInfo_f.m_vtable = vtable;
}
}   // namespace f4m_142b12170

// @f4 0x142b121c0
// `dynamic initializer for 'hknpVehicleDefaultBrakeWheelBrakingPropertiesClass''   hknpvehicledefaultbrakereflection.cpp:59
namespace f4m_142b121d0 {
extern unsigned char hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members[];
extern unsigned char hknpVehicleDefaultBrakeWheelBrakingPropertiesClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultBrakeWheelBrakingPropertiesClass()
{
    hkClass_ctor(hknpVehicleDefaultBrakeWheelBrakingPropertiesClass_f, "hknpVehicleDefaultBrakeWheelBrakingProperties", 0, 12, 0, 0, 0, 0, hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b121d0

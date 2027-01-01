#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e088f0
// finishLoadedObjecthknpVehicleDefaultSteering   hknpvehicledefaultsteeringreflection.cpp:72
namespace f4m_141e08900 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e93968;

void finishLoadedObjecthknpVehicleDefaultSteering_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93968;
    }
}
}   // namespace f4m_141e08900

// @f4 0x141e08910
// cleanupLoadedObjecthknpVehicleDefaultSteering   hknpvehicledefaultsteeringreflection.cpp:78
namespace f4m_141e08920 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultSteering_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08920

// @f4 0x141e08920
// getVtablehknpVehicleDefaultSteering   hknpvehicledefaultsteeringreflection.cpp:82
namespace f4m_141e08930 {
extern unsigned char DAT_142e93968[];

void* getVtablehknpVehicleDefaultSteering_f()
{
    return DAT_142e93968;
}
}   // namespace f4m_141e08930

// @f4 0x141e08930
// hknpVehicleDefaultSteering::hknpVehicleDefaultSteering   hknpvehicledefaultsteering.h:38
namespace f4m_141e08940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93968[];

Object* hknpVehicleDefaultSteering_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93968;
    return apArg1;
}
}   // namespace f4m_141e08940

// @f4 0x141e08940
// hknpVehicleSteering::hknpVehicleSteering   hknpvehiclesteering.h:45
namespace f4m_141e08950 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93938[];

Object* hknpVehicleSteering_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93938;
    return apArg1;
}
}   // namespace f4m_141e08950

// @f4 0x142b122f0
// `dynamic initializer for 'hknpVehicleDefaultSteeringClass''   hknpvehicledefaultsteeringreflection.cpp:62
namespace f4m_142b12300 {
extern unsigned char hknpVehicleDefaultSteeringClass_Members[];
extern unsigned char hknpVehicleDefaultSteeringClass_f[];
extern unsigned char hknpVehicleSteeringClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSteeringClass()
{
    hkClass_ctor(hknpVehicleDefaultSteeringClass_f, "hknpVehicleDefaultSteering", hknpVehicleSteeringClass, 40, 0, 0, 0, 0, hknpVehicleDefaultSteeringClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12300

// @f4 0x142b12360
// `dynamic initializer for 'hknpVehicleDefaultSteeringTypeInfo''   hknpvehicledefaultsteeringreflection.cpp:104
namespace f4m_142b12370 {
extern uint64_t DAT_146575a28;
extern const char* hknpVehicleDefaultSteeringTypeInfo_f;
extern void* DAT_146575a20;
extern const char* DAT_146575a08;
extern void (*DAT_146575a10)();
extern void (*DAT_146575a18)();

void* getVtablehknpVehicleDefaultSteering_f();
void finishLoadedObjecthknpVehicleDefaultSteering_2();
void cleanupLoadedObjecthknpVehicleDefaultSteering_2();

// Fills a global class descriptor record.
void init_hknpVehicleDefaultSteeringTypeInfo()
{
    void* parent = getVtablehknpVehicleDefaultSteering_f();
    DAT_146575a28 = 0x28;
    hknpVehicleDefaultSteeringTypeInfo_f = "hknpVehicleDefaultSteering";
    DAT_146575a08 = "!hknpVehicleDefaultSteering";
    DAT_146575a10 = finishLoadedObjecthknpVehicleDefaultSteering_2;
    DAT_146575a18 = cleanupLoadedObjecthknpVehicleDefaultSteering_2;
    DAT_146575a20 = parent;
}
}   // namespace f4m_142b12370

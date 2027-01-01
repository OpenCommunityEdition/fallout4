#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07cd0
// finishLoadedObjecthknpVehicleDefaultAerodynamics   hknpvehicledefaultaerodynamicsreflection.cpp:71
namespace f4m_141e07ce0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e92f48;

void finishLoadedObjecthknpVehicleDefaultAerodynamics_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92f48;
    }
}
}   // namespace f4m_141e07ce0

// @f4 0x141e07cf0
// cleanupLoadedObjecthknpVehicleDefaultAerodynamics   hknpvehicledefaultaerodynamicsreflection.cpp:77
namespace f4m_141e07d00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultAerodynamics_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07d00

// @f4 0x141e07d00
// getVtablehknpVehicleDefaultAerodynamics   hknpvehicledefaultaerodynamicsreflection.cpp:81
namespace f4m_141e07d10 {
extern unsigned char DAT_142e92f48[];

void* getVtablehknpVehicleDefaultAerodynamics_f()
{
    return DAT_142e92f48;
}
}   // namespace f4m_141e07d10

// @f4 0x141e07d10
// hknpVehicleAerodynamics::hknpVehicleAerodynamics   hknpvehicleaerodynamics.h:41
namespace f4m_141e07d20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92f10[];

Object* hknpVehicleAerodynamics_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92f10;
    return apArg1;
}
}   // namespace f4m_141e07d20

// @f4 0x141e07d20
// hknpVehicleDefaultAerodynamics::hknpVehicleDefaultAerodynamics   hknpvehicledefaultaerodynamics.h:31
namespace f4m_141e07d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92f48[];

Object* hknpVehicleDefaultAerodynamics_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92f48;
    return apArg1;
}
}   // namespace f4m_141e07d30

// @f4 0x142b11e80
// `dynamic initializer for 'hknpVehicleDefaultAerodynamicsClass''   hknpvehicledefaultaerodynamicsreflection.cpp:61
namespace f4m_142b11e90 {
extern unsigned char hknpVehicleDefaultAerodynamicsClass_Members[];
extern unsigned char hknpVehicleAerodynamicsClass[];
extern unsigned char hknpVehicleDefaultAerodynamicsClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultAerodynamicsClass()
{
    hkClass_ctor(hknpVehicleDefaultAerodynamicsClass_f, "hknpVehicleDefaultAerodynamics", hknpVehicleAerodynamicsClass, 48, 0, 0, 0, 0, hknpVehicleDefaultAerodynamicsClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b11e90

// @f4 0x142b11ef0
// `dynamic initializer for 'hknpVehicleDefaultAerodynamicsTypeInfo''   hknpvehicledefaultaerodynamicsreflection.cpp:103
namespace f4m_142b11f00 {
extern const char DAT_142e92f80[];  // "hknpVehicleDefaultAerodynamics"
extern const char DAT_142e92fa0[];  // "!hknpVehicleDefaultAerodynamics"
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_f;
extern unsigned __int64 DAT_146575738;
extern unsigned __int64 DAT_146575740;
extern unsigned __int64 DAT_146575748;
extern unsigned __int64 DAT_146575750;
extern unsigned __int64 DAT_146575758;

extern void *getVtablehknpVehicleDefaultAerodynamics_f(void);
extern void finishLoadedObjecthknpVehicleDefaultAerodynamics_f(void *obj, int size);
extern void cleanupLoadedObjecthknpVehicleDefaultAerodynamics_f(void *obj);

void *init_hknpVehicleDefaultAerodynamicsTypeInfo(void)
{
  void *vtable = getVtablehknpVehicleDefaultAerodynamics_f();
  DAT_146575758 = 0x30;
  hknpVehicleDefaultAerodynamicsTypeInfo_f = (unsigned __int64)DAT_142e92f80;
  DAT_146575750 = (unsigned __int64)vtable;
  DAT_146575738 = (unsigned __int64)DAT_142e92fa0;
  DAT_146575740 = (unsigned __int64)finishLoadedObjecthknpVehicleDefaultAerodynamics_f;
  DAT_146575748 = (unsigned __int64)cleanupLoadedObjecthknpVehicleDefaultAerodynamics_f;
  return vtable;
}
}   // namespace f4m_142b11f00

#include "f4_common.h"
#include <cstdint>

// @f4 0x141e09680
// finishLoadedObjecthknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamperreflection.cpp:69
namespace f4m_141e09690 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e94aa8;

void finishLoadedObjecthknpVehicleDefaultVelocityDamper_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e94aa8;
    }
}
}   // namespace f4m_141e09690

// @f4 0x141e096a0
// cleanupLoadedObjecthknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamperreflection.cpp:75
namespace f4m_141e096b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultVelocityDamper_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e096b0

// @f4 0x141e096b0
// getVtablehknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamperreflection.cpp:79
namespace f4m_141e096c0 {
extern unsigned char DAT_142e94aa8[];

void* getVtablehknpVehicleDefaultVelocityDamper_f()
{
    return DAT_142e94aa8;
}
}   // namespace f4m_141e096c0

// @f4 0x141e096c0
// hknpVehicleDefaultVelocityDamper::hknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamper.h:29
namespace f4m_141e096d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94aa8[];

Object* hknpVehicleDefaultVelocityDamper_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e94aa8;
    return apArg1;
}
}   // namespace f4m_141e096d0

// @f4 0x141e096d0
// hknpVehicleVelocityDamper::hknpVehicleVelocityDamper   hknpvehiclevelocitydamper.h:25
namespace f4m_141e096e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94a78[];

Object* hknpVehicleVelocityDamper_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e94a78;
    return apArg1;
}
}   // namespace f4m_141e096e0

// @f4 0x142b12ab0
// `dynamic initializer for 'hknpVehicleDefaultVelocityDamperClass''   hknpvehicledefaultvelocitydamperreflection.cpp:59
namespace f4m_142b12ac0 {
extern unsigned char hknpVehicleDefaultVelocityDamperClass_Members[];
extern unsigned char hknpVehicleVelocityDamperClass[];
extern unsigned char hknpVehicleDefaultVelocityDamperClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultVelocityDamperClass()
{
    hkClass_ctor(hknpVehicleDefaultVelocityDamperClass_f, "hknpVehicleDefaultVelocityDamper", hknpVehicleVelocityDamperClass, 32, 0, 0, 0, 0, hknpVehicleDefaultVelocityDamperClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12ac0

// @f4 0x142b12b20
// `dynamic initializer for 'hknpVehicleDefaultVelocityDamperTypeInfo''   hknpvehicledefaultvelocitydamperreflection.cpp:101
namespace f4m_142b12b30 {
extern const char* hknpVehicleDefaultVelocityDamperTypeInfo_f;
extern const char* DAT_146575fe8;
extern void* DAT_146575ff0;
extern void* DAT_146575ff8;
extern void* DAT_146576000;
extern unsigned __int64 DAT_146576008;
void* getVtablehknpVehicleDefaultVelocityDamper_f();
void finishLoadedObjecthknpVehicleDefaultVelocityDamper_f(void* apObject);
void cleanupLoadedObjecthknpVehicleDefaultVelocityDamper_f(void* apObject);

void init_hknpVehicleDefaultVelocityDamperTypeInfo()
{
	void* pType = getVtablehknpVehicleDefaultVelocityDamper_f();
	hknpVehicleDefaultVelocityDamperTypeInfo_f = "hknpVehicleDefaultVelocityDamper";
	DAT_146575fe8 = "!hknpVehicleDefaultVelocityDamper";
	DAT_146575ff0 = finishLoadedObjecthknpVehicleDefaultVelocityDamper_f;
	DAT_146575ff8 = cleanupLoadedObjecthknpVehicleDefaultVelocityDamper_f;
	DAT_146576000 = pType;
	DAT_146576008 = 0x20;
}
}   // namespace f4m_142b12b30

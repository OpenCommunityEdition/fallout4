#include "f4_common.h"


// @f4 0x142b0ed30
// `dynamic initializer for 'hknpVehicleVelocityDamperClass''   hknpvehiclevelocitydamperreflection.cpp:53
namespace f4m_142b0ed40 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleVelocityDamperClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleVelocityDamperClass()
{
    hkClass_ctor(hknpVehicleVelocityDamperClass_f, "hknpVehicleVelocityDamper", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ed40

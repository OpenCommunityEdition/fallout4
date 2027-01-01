#include "f4_common.h"


// @f4 0x142b0e5b0
// `dynamic initializer for 'hknpVehicleAerodynamicsClass''   hknpvehicleaerodynamicsreflection.cpp:53
namespace f4m_142b0e5c0 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleAerodynamicsClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleAerodynamicsClass()
{
    hkClass_ctor(hknpVehicleAerodynamicsClass_f, "hknpVehicleAerodynamics", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e5c0

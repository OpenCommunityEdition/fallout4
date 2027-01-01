#include "f4_common.h"


// @f4 0x142b0e6e0
// `dynamic initializer for 'hknpVehicleBrakeClass''   hknpvehiclebrakereflection.cpp:53
namespace f4m_142b0e6f0 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleBrakeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleBrakeClass()
{
    hkClass_ctor(hknpVehicleBrakeClass_f, "hknpVehicleBrake", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e6f0

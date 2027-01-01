#include "f4_common.h"


// @f4 0x142b0ea70
// `dynamic initializer for 'hknpVehicleSteeringClass''   hknpvehiclesteeringreflection.cpp:53
namespace f4m_142b0ea80 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleSteeringClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleSteeringClass()
{
    hkClass_ctor(hknpVehicleSteeringClass_f, "hknpVehicleSteering", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ea80

#include "f4_common.h"


// @f4 0x142b0ef20
// `dynamic initializer for 'hknpVehicleWheelCollideClass''   hknpvehiclewheelcollidereflection.cpp:83
namespace f4m_142b0ef30 {
extern unsigned char hknpVehicleWheelCollideEnums[];
extern unsigned char hknpVehicleWheelCollideClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleWheelCollideClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleWheelCollideClass()
{
    hkClass_ctor(hknpVehicleWheelCollideClass_f, "hknpVehicleWheelCollide", hkReferencedObjectClass_f, 24, 0, 0, hknpVehicleWheelCollideEnums, 1, hknpVehicleWheelCollideClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ef30

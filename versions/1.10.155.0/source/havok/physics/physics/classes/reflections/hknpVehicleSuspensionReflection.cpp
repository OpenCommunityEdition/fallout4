#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02130
// cleanupLoadedObjecthknpVehicleSuspensionSuspensionWheelParameters   hknpvehiclesuspensionreflection.cpp:69
namespace f4m_141e02140 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthknpVehicleSuspensionSuspensionWheelParameters_f()
{
}
}   // namespace f4m_141e02140

// @f4 0x142b0ead0
// `dynamic initializer for 'hknpVehicleSuspensionClass''   hknpvehiclesuspensionreflection.cpp:107
namespace f4m_142b0eae0 {
extern unsigned char hknpVehicleSuspensionClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleSuspensionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleSuspensionClass()
{
    hkClass_ctor(hknpVehicleSuspensionClass_f, "hknpVehicleSuspension", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hknpVehicleSuspensionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0eae0

// @f4 0x142b0eb40
// `dynamic initializer for 'hknpVehicleSuspensionSuspensionWheelParametersClass''   hknpvehiclesuspensionreflection.cpp:59
namespace f4m_142b0eb50 {
extern unsigned char hknpVehicleSuspension_SuspensionWheelParametersClass_Members[];
extern unsigned char hknpVehicleSuspensionSuspensionWheelParametersClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleSuspensionSuspensionWheelParametersClass()
{
    hkClass_ctor(hknpVehicleSuspensionSuspensionWheelParametersClass_f, "hknpVehicleSuspensionSuspensionWheelParameters", 0, 48, 0, 0, 0, 0, hknpVehicleSuspension_SuspensionWheelParametersClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0eb50

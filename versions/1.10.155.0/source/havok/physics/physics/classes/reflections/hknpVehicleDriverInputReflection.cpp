#include "f4_common.h"


// @f4 0x142b0e740
// `dynamic initializer for 'hknpVehicleDriverInputClass''   hknpvehicledriverinputreflection.cpp:53
namespace f4m_142b0e750 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleDriverInputClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleDriverInputClass()
{
    hkClass_ctor(hknpVehicleDriverInputClass_f, "hknpVehicleDriverInput", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e750

// @f4 0x142b0e7a0
// `dynamic initializer for 'hknpVehicleDriverInputStatusClass''   hknpvehicledriverinputreflection.cpp:80
namespace f4m_142b0e7b0 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleDriverInputStatusClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleDriverInputStatusClass()
{
    hkClass_ctor(hknpVehicleDriverInputStatusClass_f, "hknpVehicleDriverInputStatus", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e7b0

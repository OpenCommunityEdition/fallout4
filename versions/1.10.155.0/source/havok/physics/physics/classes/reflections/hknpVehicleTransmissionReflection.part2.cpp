#include "f4_common.h"


// @f4 0x142b0ecd0
// `dynamic initializer for 'hknpVehicleTransmissionClass''   hknpvehicletransmissionreflection.cpp:53
namespace f4m_142b0ece0 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleTransmissionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleTransmissionClass()
{
    hkClass_ctor(hknpVehicleTransmissionClass_f, "hknpVehicleTransmission", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ece0

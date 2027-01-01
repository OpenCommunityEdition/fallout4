#include "f4_common.h"


// @f4 0x142b0e940
// `dynamic initializer for 'hknpVehicleEngineClass''   hknpvehicleenginereflection.cpp:53
namespace f4m_142b0e950 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleEngineClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleEngineClass()
{
    hkClass_ctor(hknpVehicleEngineClass_f, "hknpVehicleEngine", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e950

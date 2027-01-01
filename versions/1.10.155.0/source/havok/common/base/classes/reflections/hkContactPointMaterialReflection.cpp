#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7170
// hkContactPointMaterial::staticClass   hkcontactpointmaterialreflection.cpp:100
namespace f4m_141de7180 {
extern unsigned char hkContactPointMaterialClass_f[];

void* hkContactPointMaterial_staticClass()
{
    return hkContactPointMaterialClass_f;
}
}   // namespace f4m_141de7180

// @f4 0x141de7180
// cleanupLoadedObjecthkContactPointMaterial   hkcontactpointmaterialreflection.cpp:107
namespace f4m_141de7190 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkContactPointMaterial_f() {
}
}   // namespace f4m_141de7190

// @f4 0x142aff450
// `dynamic initializer for 'hkContactPointMaterialClass''   hkcontactpointmaterialreflection.cpp:97
namespace f4m_142aff460 {
extern unsigned char hkContactPointMaterial_Members[];
extern unsigned char hkContactPointMaterialEnums[];
extern unsigned char hkContactPointMaterial_Default[];
extern unsigned char hkContactPointMaterialClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkContactPointMaterialClass()
{
    hkClass_ctor(hkContactPointMaterialClass_f, "hkContactPointMaterial", 0, 16, 0, 0, hkContactPointMaterialEnums, 1, hkContactPointMaterial_Members, 5, hkContactPointMaterial_Default, 0, 0, 1);
}
}   // namespace f4m_142aff460

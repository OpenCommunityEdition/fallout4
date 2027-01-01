#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a82ad0
// hknpSurfaceVelocity::staticClass   hknpsurfacevelocityreflection.cpp:69
namespace f4m_141a82ae0 {
extern unsigned char hknpSurfaceVelocityClass_f[];

void* hknpSurfaceVelocity_staticClass()
{
    return hknpSurfaceVelocityClass_f;
}
}   // namespace f4m_141a82ae0

// @f4 0x142ae8760
// `dynamic initializer for 'hknpSurfaceVelocityClass''   hknpsurfacevelocityreflection.cpp:66
namespace f4m_142ae8770 {
extern char hknpSurfaceVelocityEnums[];
extern char hkReferencedObjectClass_f[];
extern char hknpSurfaceVelocityClass_f[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hknpSurfaceVelocity (hkClass_ctor).
void init_hknpSurfaceVelocityClass()
{
    hkClass_ctor(hknpSurfaceVelocityClass_f, "hknpSurfaceVelocity", hkReferencedObjectClass_f, 0x10, 0, 0, hknpSurfaceVelocityEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8770

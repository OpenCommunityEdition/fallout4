#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1417b9d10
// cleanupLoadedObjecthkCompressedMassProperties   hkcompressedinertiatensorreflection.cpp:74
namespace f4m_1417b9d20 {
// src: PC_PDB_2019 0x1417b9d20
// Havok/Common/GeometryUtilities/Classes/Reflections/hkCompressedInertiaTensorReflection.cpp
void cleanupLoadedObjecthkCompressedMassProperties(void* p) {}
}   // namespace f4m_1417b9d20

// @f4 0x142ae1a70
// `dynamic initializer for 'hkCompressedMassPropertiesClass''   hkcompressedinertiatensorreflection.cpp:64
namespace f4m_142ae1a80 {
extern unsigned char hkCompressedMassPropertiesClass_Members[];
extern unsigned char hkCompressedMassPropertiesClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkCompressedMassPropertiesClass()
{
    hkClass_ctor(hkCompressedMassPropertiesClass_f, "hkCompressedMassProperties", 0, 32, 0, 0, 0, 0, hkCompressedMassPropertiesClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1a80

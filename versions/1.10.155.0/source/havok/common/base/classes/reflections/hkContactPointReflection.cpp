#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7160
// cleanupLoadedObjecthkContactPoint   hkcontactpointreflection.cpp:66
namespace f4m_141de7170 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkContactPoint_f() {
}
}   // namespace f4m_141de7170

// @f4 0x142aff3f0
// `dynamic initializer for 'hkContactPointClass''   hkcontactpointreflection.cpp:56
namespace f4m_142aff400 {
extern unsigned char hkContactPoint_Members[];
extern unsigned char hkContactPointClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkContactPointClass()
{
    hkClass_ctor(hkContactPointClass_f, "hkContactPoint", 0, 32, 0, 0, 0, 0, hkContactPoint_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aff400

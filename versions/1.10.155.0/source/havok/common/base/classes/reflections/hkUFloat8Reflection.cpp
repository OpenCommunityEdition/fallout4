#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a82ac0
// cleanupLoadedObjecthkUFloat8   hkufloat8reflection.cpp:66
namespace f4m_141a82ad0 {
void cleanupLoadedObjecthkUFloat8_f()
{
}
}   // namespace f4m_141a82ad0

// @f4 0x142ae8700
// `dynamic initializer for 'hkUFloat8Class''   hkufloat8reflection.cpp:56
namespace f4m_142ae8710 {
extern unsigned char hkUFloat8Class_Members[];
extern unsigned char hkUFloat8Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkUFloat8Class()
{
    hkClass_ctor(hkUFloat8Class_f, "hkUFloat8", 0, 1, 0, 0, 0, 0, hkUFloat8Class_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8710

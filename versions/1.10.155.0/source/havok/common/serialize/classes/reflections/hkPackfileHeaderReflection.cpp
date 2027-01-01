#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1419410c0
// cleanupLoadedObjecthkPackfileHeader   hkpackfileheaderreflection.cpp:77
namespace f4m_1419410d0 {
void cleanupLoadedObjecthkPackfileHeader_f()
{
}
}   // namespace f4m_1419410d0

// @f4 0x142ae3390
// `dynamic initializer for 'hkPackfileHeaderClass''   hkpackfileheaderreflection.cpp:67
namespace f4m_142ae33a0 {
extern unsigned char hkPackfileHeaderClass_Members[];
extern unsigned char hkPackfileHeaderClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkPackfileHeaderClass()
{
    hkClass_ctor(hkPackfileHeaderClass_f, "hkPackfileHeader", 0, 64, 0, 0, 0, 0, hkPackfileHeaderClass_Members, 13, 0, 0, 0, 2);
}
}   // namespace f4m_142ae33a0

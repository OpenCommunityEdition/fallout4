#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1419410d0
// hkPackfileSectionHeader::staticClass   hkpackfilesectionheaderreflection.cpp:67
namespace f4m_1419410e0 {
extern unsigned char hkPackfileSectionHeaderClass_f[];

void* hkPackfileSectionHeader_staticClass()
{
    return hkPackfileSectionHeaderClass_f;
}
}   // namespace f4m_1419410e0

// @f4 0x1419410e0
// cleanupLoadedObjecthkPackfileSectionHeader   hkpackfilesectionheaderreflection.cpp:74
namespace f4m_1419410f0 {
void cleanupLoadedObjecthkPackfileSectionHeader_f()
{
}
}   // namespace f4m_1419410f0

// @f4 0x142ae3400
// `dynamic initializer for 'hkPackfileSectionHeaderClass''   hkpackfilesectionheaderreflection.cpp:64
namespace f4m_142ae3410 {
extern unsigned char hkPackfileSectionHeaderClass_Members[];
extern unsigned char hkPackfileSectionHeaderClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkPackfileSectionHeaderClass()
{
    hkClass_ctor(hkPackfileSectionHeaderClass_f, "hkPackfileSectionHeader", 0, 64, 0, 0, 0, 0, hkPackfileSectionHeaderClass_Members, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142ae3410

#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1419357b0
// hkClass::staticClass   hkclassreflection.cpp:95
namespace f4m_1419357c0 {
extern unsigned char hkClassClass_f[];

void* hkClass_staticClass()
{
    return hkClassClass_f;
}
}   // namespace f4m_1419357c0

// @f4 0x1419357c0
// cleanupLoadedObjecthkClass   hkclassreflection.cpp:102
namespace f4m_1419357d0 {
void cleanupLoadedObjecthkClass_f()
{
}
}   // namespace f4m_1419357d0

// @f4 0x142ae3310
// `dynamic initializer for 'hkClass::Members''   hkclassreflection.cpp:75
namespace f4m_142ae3320 {
extern uint64_t hkClassFlagValuesEnum;
extern uint64_t DAT_143834940;

void init_Members()
{
    DAT_143834940 = hkClassFlagValuesEnum;
}
}   // namespace f4m_142ae3320

// @f4 0x142ae3320
// `dynamic initializer for 'hkClassClass''   hkclassreflection.cpp:92
namespace f4m_142ae3330 {
extern unsigned char hkClassEnums[];
extern unsigned char hkClass_Members[];
extern unsigned char hkClassClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkClassClass()
{
    hkClass_ctor(hkClassClass_f, "hkClass", 0, 80, 0, 0, hkClassEnums, 2, hkClass_Members, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142ae3330

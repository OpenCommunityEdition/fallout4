#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a4d0
// hkbEventInfo::staticClass   hkbeventinforeflection.cpp:73
namespace f4m_141a6a4e0 {
extern unsigned char hkbEventInfoClass_f[];

void* hkbEventInfo_staticClass()
{
    return hkbEventInfoClass_f;
}
}   // namespace f4m_141a6a4e0

// @f4 0x141a6a4e0
// cleanupLoadedObjecthkbEventInfo   hkbeventinforeflection.cpp:80
namespace f4m_141a6a4f0 {
void cleanupLoadedObjecthkbEventInfo_f()
{
}
}   // namespace f4m_141a6a4f0

// @f4 0x142ae81b0
// `dynamic initializer for 'hkbEventInfoClass''   hkbeventinforeflection.cpp:70
namespace f4m_142ae81c0 {
extern unsigned char hkbEventInfoEnums[];
extern unsigned char hkbEventInfoClass_Members_f[];
extern unsigned char hkbEventInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventInfoClass()
{
    hkClass_ctor(hkbEventInfoClass_f, "hkbEventInfo", 0, 4, 0, 0, hkbEventInfoEnums, 1, hkbEventInfoClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae81c0

// @f4 0x142ae8220
// `dynamic initializer for 'hkbEventInfoClass_Members''   hkbeventinforeflection.cpp:53
namespace f4m_142ae8230 {
extern uint64_t hkbEventInfoFlagsEnum;
extern uint64_t DAT_14383e5c0;

void init_hkbEventInfoClass_Members()
{
    DAT_14383e5c0 = hkbEventInfoFlagsEnum;
}
}   // namespace f4m_142ae8230

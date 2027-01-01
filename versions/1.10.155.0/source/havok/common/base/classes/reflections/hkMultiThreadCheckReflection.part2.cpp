#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8a30
// hkMultiThreadCheck::staticClass   hkmultithreadcheckreflection.cpp:86
namespace f4m_141de8a40 {
extern unsigned char hkMultiThreadCheckClass_f[];

void* hkMultiThreadCheck_staticClass()
{
    return hkMultiThreadCheckClass_f;
}
}   // namespace f4m_141de8a40

// @f4 0x141de8a40
// cleanupLoadedObjecthkMultiThreadCheck   hkmultithreadcheckreflection.cpp:93
namespace f4m_141de8a50 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkMultiThreadCheck_f() {
}
}   // namespace f4m_141de8a50

// @f4 0x142b006f0
// `dynamic initializer for 'hkMultiThreadCheckClass''   hkmultithreadcheckreflection.cpp:83
namespace f4m_142b00700 {
extern unsigned char hkMultiThreadCheckEnums[];
extern unsigned char hkMultiThreadCheck_Members[];
extern unsigned char hkMultiThreadCheckClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultiThreadCheckClass()
{
    hkClass_ctor(hkMultiThreadCheckClass_f, "hkMultiThreadCheck", 0, 12, 0, 0, hkMultiThreadCheckEnums, 2, hkMultiThreadCheck_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b00700

#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7680
// hkFloat16::staticClass   hkbasetypesreflection.cpp:88
namespace f4m_141de7690 {
extern unsigned char hkFloat16Class_f[];

void* hkFloat16_staticClass()
{
    return hkFloat16Class_f;
}
}   // namespace f4m_141de7690

// @f4 0x141de7690
// cleanupLoadedObjecthkFloat16   hkbasetypesreflection.cpp:95
namespace f4m_141de76a0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkFloat16_f() {
}
}   // namespace f4m_141de76a0

// @f4 0x142affc70
// `dynamic initializer for 'hkFloat16Class''   hkbasetypesreflection.cpp:85
namespace f4m_142affc80 {
extern unsigned char hkFloat16_Members[];
extern unsigned char hkFloat16Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkFloat16Class()
{
    hkClass_ctor(hkFloat16Class_f, "hkFloat16", 0, 2, 0, 0, 0, 0, hkFloat16_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142affc80

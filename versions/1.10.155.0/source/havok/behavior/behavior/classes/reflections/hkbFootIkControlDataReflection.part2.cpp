#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8d70
// hkbFootIkControlData::staticClass   hkbfootikcontroldatareflection.cpp:85
namespace f4m_141de8d80 {
extern unsigned char hkbFootIkControlDataClass_f[];

void* hkbFootIkControlData_staticClass()
{
    return hkbFootIkControlDataClass_f;
}
}   // namespace f4m_141de8d80

// @f4 0x141de8d80
// finishLoadedObjecthkbFootIkControlData   hkbfootikcontroldatareflection.cpp:92
namespace f4m_141de8d90 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkControlData_f() {
}
}   // namespace f4m_141de8d90

// @f4 0x141de8d90
// cleanupLoadedObjecthkbFootIkControlData   hkbfootikcontroldatareflection.cpp:98
namespace f4m_141de8da0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbFootIkControlData_f() {
}
}   // namespace f4m_141de8da0

// @f4 0x142b00d00
// `dynamic initializer for 'hkbFootIkControlDataClass''   hkbfootikcontroldatareflection.cpp:82
namespace f4m_142b00d10 {
extern unsigned char hkbFootIkControlData_Members[];
extern unsigned char hkbFootIkControlDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbFootIkControlDataClass()
{
    hkClass_ctor(hkbFootIkControlDataClass_f, "hkbFootIkControlData", 0, 80, 0, 0, 0, 0, hkbFootIkControlData_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b00d10

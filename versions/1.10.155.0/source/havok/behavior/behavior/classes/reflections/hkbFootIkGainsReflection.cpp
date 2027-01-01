#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8f50
// hkbFootIkGains::staticClass   hkbfootikgainsreflection.cpp:252
namespace f4m_141de8f60 {
extern unsigned char hkbFootIkGainsClass_f[];

void* hkbFootIkGains_staticClass()
{
    return hkbFootIkGainsClass_f;
}
}   // namespace f4m_141de8f60

// @f4 0x141de8f60
// finishLoadedObjecthkbFootIkGains   hkbfootikgainsreflection.cpp:259
namespace f4m_141de8f70 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkGains_f() {
}
}   // namespace f4m_141de8f70

// @f4 0x141de8f70
// cleanupLoadedObjecthkbFootIkGains   hkbfootikgainsreflection.cpp:265
namespace f4m_141de8f80 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbFootIkGains_f() {
}
}   // namespace f4m_141de8f80

// @f4 0x141de8f80
// hkbFootIkGains::operator new   hkbfootikgains.h:21
namespace f4m_141de8f90 {
class hkbFootIkGains {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbFootIkGains::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8f90

// @f4 0x142b00eb0
// `dynamic initializer for 'hkbFootIkGainsClass''   hkbfootikgainsreflection.cpp:249
namespace f4m_142b00ec0 {
extern unsigned char hkbFootIkGainsClass_Members[];
extern const char hkbFootIkGains_Default[];
extern unsigned char hkbFootIkGainsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkGainsClass()
{
    hkClass_ctor(hkbFootIkGainsClass_f, "hkbFootIkGains", 0, 48, 0, 0, 0, 0, hkbFootIkGainsClass_Members, 12, hkbFootIkGains_Default, 0, 0, 1);
}
}   // namespace f4m_142b00ec0

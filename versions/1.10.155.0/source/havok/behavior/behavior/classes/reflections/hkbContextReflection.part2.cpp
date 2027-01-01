#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8c20
// hkbContext::staticClass   hkbcontextreflection.cpp:82
namespace f4m_141de8c30 {
extern unsigned char hkbContextClass_f[];

void* hkbContext_staticClass()
{
    return hkbContextClass_f;
}
}   // namespace f4m_141de8c30

// @f4 0x141de8c30
// cleanupLoadedObjecthkbContext   hkbcontextreflection.cpp:89
namespace f4m_141de8c40 {
void hkbContext_dtor();

void cleanupLoadedObjecthkbContext_f(void)
{
    hkbContext_dtor();
    return;
}
}   // namespace f4m_141de8c40

// @f4 0x142b00a20
// `dynamic initializer for 'hkbContextClass''   hkbcontextreflection.cpp:79
namespace f4m_142b00a30 {
extern const char hkbContext_Members[];
extern unsigned char hkbContextClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbContextClass()
{
    hkClass_ctor(hkbContextClass_f, "hkbContext", 0, 96, 0, 0, 0, 0, hkbContext_Members, 12, 0, 0, 0, 2);
}
}   // namespace f4m_142b00a30
